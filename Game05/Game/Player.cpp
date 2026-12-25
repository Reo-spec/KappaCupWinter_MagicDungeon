#include "stdafx.h"
#include "Player.h"
#include "Magic.h"
#include "MagicManager.h"
#include "Map.h"
#include "Torch.h"
#include "PlayRecord.h"
#include "SoundManager.h"

namespace
{
	/**普段のプレイヤーの移動速度*/
	static constexpr float PLAYER_MOVE_SPEED = 240.0f;//TODO(仕様未定)
	static constexpr float PLAYER_ATTACK_MOVE_SPEED = 220.0f;//TODO(仕様未定)
	/**撃つという状態の時間を書いているTIME*/
	static constexpr float PLAYER_ATTACK_STATE_TIME = 0.73f;//TODO(仕様未定)

	/**魔法を撃つ時、正面に向く時の回転のイージング*/
	static constexpr float PLAYER_ATTACK_TURN_RATE = 0.2f;//TODO(仕様未定)

	/**playerが1回目に凍る時間の長さ*/
	static constexpr float PLAYER_BASE_FROZEN_TIME = 1.0f;//TODO(仕様未定)

	/**スタート画面で魔法を撃ってから、手を照らしておく時間*/
	static constexpr float START_HAND_LIGHT_TIME = 1.0f;//TODO(仕様未定)

	/**スタート画面で魔法がねらう所（足もとから、この長さだけ前で、この高さ。目の高さにして、通路の奥の真ん中へ飛ばす）*/
	static constexpr float START_MAGIC_AIM_LENGTH = 500.0f;//TODO(仕様未定)
	static constexpr float START_MAGIC_AIM_HEIGHT = 116.0f;//TODO(仕様未定)

	/**魔法のエフェクトは、渡した位置よりこの高さだけ上に出る（Magic.cpp の MAGIC_COLLISION_OFFSET と同じ値）。杖の先に出すため、その分下げて渡す*/
	static constexpr float MAGIC_EFFECT_HEIGHT = 25.0f;

	/**スタート画面のたいまつの光の位置（左手から、この高さだけ上。炎のあたり）*/
	static constexpr float START_TORCH_LIGHT_HEIGHT = 30.0f;//TODO(仕様未定)

	/**プレイヤーが撃つ魔法のレベル（β版は Lv1 だけ）*/
	static constexpr int PLAYER_MAGIC_LEVEL = 1;

	/**残りの HP がこの割合以下になったら、知らせる音を鳴らす（2 割）*/
	static constexpr float LOW_HP_RATE = 0.2f;

	/**ダッシュ回避の時間と速さ（0.3 秒で 225 進む）*/
	static constexpr float DASH_TIME = 0.3f;//TODO(仕様未定)
	static constexpr float DASH_SPEED = 750.0f;//TODO(仕様未定)

	/**ダッシュ回避のクールダウン（X を押した瞬間から数える）*/
	static constexpr float DASH_COOL_DOWN_TIME = 1.0f;//TODO(仕様未定)

	static constexpr int PLAYER_FIRST_MAX_HP = 500;
}

Player::Player() {
	
	//アニメーションクリップをロードする。
	animationClips[enAnimationClip_Idle].Load("Assets/animData/wizard_idle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/wizard_walk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Run].Load("Assets/animData/wizard_run.tka");
	animationClips[enAnimationClip_Run].SetLoopFlag(true);
	animationClips[enAnimationClip_Attack].Load("Assets/animData/wizard_attack.tka");
	animationClips[enAnimationClip_Attack].SetLoopFlag(false);
	animationClips[enAnimationClip_Damage].Load("Assets/animData/wizard_damage.tka");
	animationClips[enAnimationClip_Damage].SetLoopFlag(false);
	animationClips[enAnimationClip_Die].Load("Assets/animData/wizard_die.tka");
	animationClips[enAnimationClip_Die].SetLoopFlag(false);
	animationClips[enAnimationClip_MoveAttack].Load("Assets/animData/wizard_walk_attack.tka");
	animationClips[enAnimationClip_MoveAttack].SetLoopFlag(true);
	animationClips[enAnimationClip_Dash].Load("Assets/animData/wizard_dash.tka");
	animationClips[enAnimationClip_Dash].SetLoopFlag(false);

	//ユニティちゃんのモデルを読み込む。
	m_modelRender.Init("Assets/modelData/wizard.tkm", animationClips, enAnimationClip_Num, enModelUpAxisZ);

	/**たいまつを持つ左手の骨を探しておく*/
	m_handBoneId = m_modelRender.FindBoneID(L"hand_L");

	//キャラコンを初期化する。
	m_characterController.Init(25.0f, 75.0f, m_position);

	/**スタート地点を覚えている*/
	m_startPosition = m_position;

	m_baseStatus.maxHp = 500;
	m_baseStatus.hp = m_baseStatus.maxHp;
	/**凍る時間を、魔法の効果の係に教えている*/
	m_magicInfluence.SetBaseFrozenTime(PLAYER_BASE_FROZEN_TIME);

	/**状態リストを初期化している*/
	for (int i = 0;i < static_cast<int>(EnPlayerState::Max);i++) 
	{
		m_stateList[i] = nullptr;
	}

	/**リストに中身を持たせる*/
	m_stateList[static_cast<int>(EnPlayerState::Idle)] = new IdleState();
	m_stateList[static_cast<int>(EnPlayerState::Walk)] = new WalkState();
	m_stateList[static_cast<int>(EnPlayerState::Attack)] = new AttackState();
	m_stateList[static_cast<int>(EnPlayerState::Dash)] = new DashState();
	m_stateList[static_cast<int>(EnPlayerState::Dodge)] = new DodgeState();

	IState*firstState=m_stateList[static_cast<int>(EnPlayerState::Idle)];
	if(firstState!=nullptr)
	{
		firstState->Enter(this);
	}

}

Player::~Player()
{
	/**足音はくり返しなので、Player が消えるとき（もう一度遊ぶとき）に止める*/
	if (m_footstepSound != nullptr)
	{
		DeleteGO(m_footstepSound);
		m_footstepSound = nullptr;
	}

	/**リストの中身を削除する*/
	for(int i=0;i<static_cast<int>(EnPlayerState::Max);i++)
	{
		if (m_stateList[i] != nullptr)
		{
			delete m_stateList[i];
			m_stateList[i] = nullptr;
		}
	}
}

void Player::UpdateFootstepSound()
{
	/**ゲームの場面で、凍っていないときだけ、歩き（1）と走り（3）の足音を鳴らす*/
	EnPlayerState nextState = EnPlayerState::Idle;
	if (m_scene == EnScene::Play && m_magicInfluence.IsFrozen() == false)
	{
		if (m_playerState == EnPlayerState::Walk || m_playerState == EnPlayerState::Dash)
		{
			nextState = m_playerState;
		}
	}

	/**ステートが変わっていなければ、今の足音のまま*/
	if (static_cast<int>(nextState) == m_footstepState)
	{
		return;
	}
	m_footstepState = static_cast<int>(nextState);

	if (m_footstepSound != nullptr)
	{
		DeleteGO(m_footstepSound);
		m_footstepSound = nullptr;
	}

	if (nextState == EnPlayerState::Walk)
	{
		m_footstepSound = m_soundManager->PlayLoopSE(EnSound::Walk);
	}
	if (nextState == EnPlayerState::Dash)
	{
		m_footstepSound = m_soundManager->PlayLoopSE(EnSound::Run);
	}
}

void Player::UpdateLowHpSound()
{
	bool isLowHp = false;
	if (m_baseStatus.hp <= m_baseStatus.maxHp * LOW_HP_RATE)
	{
		isLowHp = true;
	}

	/**2 割より上から 2 割以下になった瞬間だけ鳴らす（回復して上にもどれば、また鳴る）*/
	if (isLowHp && m_isLowHp == false)
	{
		m_soundManager->PlaySE(EnSound::PlayerLowHp);
	}
	m_isLowHp = isLowHp;
}

void Player::Render(RenderContext& rc)
{
	/**スタート画面は、一人称の腕と、手に持つたいまつだけ。光がないときは描かない*/
	if (m_scene == EnScene::Start) {
		if (IsHandLit()) {
			m_firstPersonArms.Draw(rc);
			if (m_torch != nullptr) {
				m_torch->Draw(rc);
			}
		}
		return;
	}

	/**カメラが引いている途中までは、体もたいまつも描かない*/
	if (m_isHideBody) {
		return;
	}

	/**親（Character）の Render で、モデルを描く*/
	Character::Render(rc);

	/**点滅しているときは、体といっしょに消える*/
	if (m_torch != nullptr && m_isActiveRender) {
		m_torch->Draw(rc);
	}
}

void Player::UpdateAfterModel()
{
	/**スタート画面は、一人称の腕を体と同じ場所に置き、たいまつはその左手に持たせる*/
	if (m_scene == EnScene::Start) {
		m_firstPersonArms.Update(m_position, m_rotation);

		if (m_torch != nullptr) {
			m_torch->UpdateHand(m_firstPersonArms.GetTorchHandBone(), false);

			Vector3 lightPosition = m_firstPersonArms.GetTorchHandPosition();
			lightPosition.y += START_TORCH_LIGHT_HEIGHT;
			m_torch->Update(lightPosition);
		}
		return;
	}

	/**手の骨は m_modelRender.Update() で動くので、たいまつはそのあとで手に合わせる*/
	if (m_torch != nullptr) {
		/**走り（ステート 3）のときは、手首の回りを和らげる*/
		bool isRun = false;
		if (m_playerState == EnPlayerState::Dash) {
			isRun = true;
		}
		m_torch->UpdateHand(m_modelRender.GetBone(m_handBoneId), isRun);
	}
}

void Player::UpdateAction() {

	// シーンの更新
	{
		if (m_requestScene != EnScene::Invalid)
		{
			// 切り換え
			m_scene = m_requestScene;
			m_requestScene = EnScene::Invalid;

			/**スタート画面で付けたたいまつは、カメラが引き始めたら消す*/
			if (m_scene == EnScene::CameraChange)
			{
				m_torch = nullptr;
			}

			/**ポーズ中は止める。くり返しの音（足音・たいまつの燃える音）も止め、閉じたら続きから鳴らす*/
			SetPause(m_scene == EnScene::Pause);
			if (m_scene == EnScene::Pause)
			{
				if (m_footstepSound != nullptr)
				{
					m_footstepSound->Pause();
				}
				if (m_torch != nullptr)
				{
					m_torch->PauseSound();
				}
			}
			if (m_scene == EnScene::Play)
			{
				if (m_footstepSound != nullptr)
				{
					m_footstepSound->Play(true);
				}
				if (m_torch != nullptr)
				{
					m_torch->ResumeSound();
				}
			}
		}
	}

	/**足音と HP の音は、場面の切り上げより先に見る（クリア画面などで足音が鳴り続けないように）*/
	UpdateFootstepSound();
	UpdateLowHpSound();

	if (m_scene == EnScene::Start)
	{
		UpdateStartScene();
		return;
	}

	/**カメラが引いている間と、クリア画面の間は動けない*/
	if (m_scene == EnScene::CameraChange || m_scene == EnScene::Clear)
	{
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		return;
	}

	/**ダッシュのクールダウンは、凍っている間も進める*/
	if (m_dashCoolDownTimer > 0.0f)
	{
		m_dashCoolDownTimer -= g_gameTime->GetFrameDeltaTime();
	}

	if (m_magicInfluence.IsFrozen())
	{
		/**ダッシュの途中で凍ったら、そこでやめる*/
		m_dashTimer = 0.0f;

		m_modelRender.SetAnimationSpeed(0.0f);
		CheckHitMagic("enemyMagic");
		return;
	}
	else
	{
		m_modelRender.SetAnimationSpeed(1.0f);
	}
	
	m_isMagicListOpen = m_magicManager->IsMagicListOpen();

	/**ダッシュ回避。魔法の一覧を開いている間もできる*/
	Dash();

	/**ダッシュ中は、普段の移動と回転をしない*/
	if (m_dashTimer <= 0.0f)
	{
		//移動処理。
		Move();

		//回転処理。
		Rotation();
	}

	// たいまつの更新
	UpdateTorch();

	/**ダッシュ中は魔法を撃てない*/
	if (m_isMagicListOpen == false && m_dashTimer <= 0.0f)
	{
		//魔法を打つために使用
		ShotMagic();
	}

	//ステート管理。
	ManageState();

	//アニメーションの再生。
	PlayAnimation();

	/**敵の魔法に当たっているかの確認*/
	CheckHitMagic("enemyMagic");

	/**とりあえずログを出している*/
	K2_LOG("プレイヤーの残りHP:%d\n",m_baseStatus.hp);

}

void Player::Move() 
{
	float moveSpeed = PLAYER_MOVE_SPEED;

	if (g_pad[0]->IsTrigger(enButtonLB3)) 
	{
		m_isRun = true;
	}

	if (fabsf(g_pad[0]->GetLStickXF()) < 0.001f&& fabsf(g_pad[0]->GetLStickYF()) < 0.001f)
	{
		m_isRun = false;
	}

	if (m_playerState == EnPlayerState::Attack)
	{
		moveSpeed = PLAYER_ATTACK_MOVE_SPEED;
	}
	else if (m_isRun)
	{
		moveSpeed *= 2.0f;
	}

	//xzの移動速度を0.0fにする。
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	//左スティックの入力量を取得。
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	//移動速度にスティックの入力量を加算する。
	m_moveSpeed += GetCameraDirection(g_pad[0]->GetLStickXF(), g_pad[0]->GetLStickYF()) * moveSpeed;

	MoveAction();

}

void Player::ManageState()
{
	/**ダッシュ中は、ステート4（ダッシュ回避）のまま*/
	if (m_dashTimer > 0.0f)
	{
		ChangeState(EnPlayerState::Dodge);
		return;
	}

	/**今の状態のクラスにいくのかを決めている*/
	IState*currentState=m_stateList[static_cast<int>(m_playerState)];

	if(currentState!=nullptr)
	{
		currentState->Update(this);
	}

	////xかzの移動速度があったら(スティックの入力があったら)。
	//if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	//{
	//	//ステートを1(歩き)にする。
	//	m_playerState = EnPlayerState::Walk;

	//	//ダッシュをする(ステート3)
	//	if (m_isRun)
	//	{
	//		m_playerState = EnPlayerState::Dash;
	//	}
	//}
	////xとzの移動速度が無かったら(スティックの入力が無かったら)。
	//else
	//{
	//	//ステートを0(待機)にする。
	//	m_playerState = EnPlayerState::Idle;
	//}

}

void Player::ChangeState(const EnPlayerState newState) 
{
	if(m_playerState==newState)
	{
		return;
	}

	IState*currentState=m_stateList[static_cast<int>(m_playerState)];

	if (currentState != nullptr) 
	{
		currentState->Exit(this);
	}
	
	K2_LOG("状態が変わった:%d -> %d\n", static_cast<int>(m_playerState), static_cast<int>(newState));

	m_playerState = newState;

	/**ここでこれを置く理由はnext Stateを記憶するため*/
	IState*nextState=m_stateList[static_cast<int>(m_playerState)];
	if (nextState != nullptr) 
	{
		nextState->Enter(this);
	}
}

void Player::UpdateAttackTimer()
{
	if (m_attackStateTimer > 0.0f)
	{
		m_attackStateTimer -= g_gameTime->GetFrameDeltaTime();
	}
}

bool Player::IsFinishedAttack() const
{
	return m_attackStateTimer <= 0.0f;
}

bool Player::IsFinishedDash() const
{
	return m_dashTimer <= 0.0f;
}

void Player::PlayAnimation()
{
	//switch文。
	switch (m_playerState) {
		//プレイヤーステートが0(待機)だったら。
	case EnPlayerState::Idle:
		//待機アニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが1(歩き)だったら。
	case EnPlayerState::Walk:
		//歩きアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
		//プレイヤーステートが2(魔法を打つ)だったら。
	case EnPlayerState::Attack:
		if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
		{
			m_modelRender.PlayAnimation(enAnimationClip_MoveAttack);
		}
		else
		{
			m_modelRender.PlayAnimation(enAnimationClip_Attack);
		}
		break;
	case EnPlayerState::Dash:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
		/**プレイヤーステートが4(ダッシュ回避)だったら*/
	case EnPlayerState::Dodge:
		m_modelRender.PlayAnimation(enAnimationClip_Dash);
		break;
	}
}

/**ダッシュ回避をさせる*/
void Player::Dash()
{
	/**残り時間を先に減らす。0 になったフレームは、普段の移動（Move）にまかせる*/
	if (m_dashTimer > 0.0f)
	{
		m_dashTimer -= g_gameTime->GetFrameDeltaTime();
	}

	/**ダッシュしていない・クールダウンが終わっている・撃っていないときに X を押したら、ダッシュを始める*/
	if (m_dashTimer <= 0.0f && m_dashCoolDownTimer <= 0.0f && m_attackStateTimer <= 0.0f && g_pad[0]->IsTrigger(enButtonX))
	{
		/**カメラからのベクトルを取り、スティックの方向を探っている*/
		Vector3 dir = GetCameraDirection(g_pad[0]->GetLStickXF(), g_pad[0]->GetLStickYF());

		/**スティックを倒していないときは、何も起きない*/
		if (dir.Length() > 0.001f)
		{
			dir.Normalize();
			m_dashDirection = dir;

			m_dashTimer = DASH_TIME;
			m_dashCoolDownTimer = DASH_COOL_DOWN_TIME;

			/**体をダッシュする向きへ向ける。ダッシュの途中では向きを変えない*/
			m_rotation.SetRotationYFromDirectionXZ(m_dashDirection);
			m_modelRender.SetRotation(m_rotation);
		}
	}

	if (m_dashTimer <= 0.0f)
	{
		return;
	}

	/**決めた向きへ進む。キャラコンを通すので、壁で止まる*/
	m_moveSpeed.x = m_dashDirection.x * DASH_SPEED;
	m_moveSpeed.z = m_dashDirection.z * DASH_SPEED;

	MoveAction();
}


void Player::UpdateTorch()
{
	// たいまつの処理
	{
		if (g_pad[0]->IsTrigger(enButtonB) && m_isMagicListOpen == false && m_magicManager->GetTorchCount() > 0) {
			if (m_torch == nullptr) {
				m_torch = std::make_unique<Torch>(m_soundManager);
			}
			else
			{
				m_torch = nullptr;
			}
		}

		/**たいまつが 1 本もないときに B を押したら、できない音を鳴らす*/
		if (g_pad[0]->IsTrigger(enButtonB) && m_isMagicListOpen == false && m_magicManager->GetTorchCount() == 0) {
			m_soundManager->PlaySE(EnSound::CantAction);
		}


		if (g_pad[0]->IsTrigger(enButtonRB3) && m_isMagicListOpen == false && m_torch != nullptr) 
		{
			m_map->PlaceFloorTorch(m_position);
			m_soundManager->PlaySE(EnSound::SetTorch);

			m_magicManager->UseTorch();

			if (m_magicManager->GetTorchCount() == 0)
			{
				m_torch = nullptr;
			}
		}

		if (m_torch) {
			const Vector3 torchPosition = Vector3(m_position.x, m_position.y + 30.0f, m_position.z);
			m_torch->Update(torchPosition);
		}
	}
}

Vector3 Player::GetCameraDirection(float stickX,float stickY) const
{
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();
	forward.y = 0.0f;
	right.y = 0.0f;
	forward.Normalize();
	right.Normalize();

	return right * stickX + forward * stickY;
}

void Player::Rotation() 
{
	//撃っている最中はカメラの向きを向く
	if (m_playerState == EnPlayerState::Attack)
	{
		/**Rotationを新しく作って、ラープを使って滑らかにした*/
		Quaternion targetRotation;
		targetRotation.SetRotationYFromDirectionXZ(CalcMagicDirection());
		m_rotation.Slerp(PLAYER_ATTACK_TURN_RATE, m_rotation, targetRotation);
		m_modelRender.SetRotation(m_rotation);
		return;
	}
	//xかzの移動速度があったら(スティックの入力があったら)。
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		//キャラクターの方向を変える。
		m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
		//回転を伝える。
		m_modelRender.SetRotation(m_rotation);
	}
}

void Player::ShotMagic()
{
	if (g_pad[0]->IsTrigger(enButtonRB2))
	{
		//MagicManagerが渡されていないときは撃たない
		if (m_magicManager == nullptr) {
			return;
		}
		
		//向いてる方向をとる
		Vector3 magicDir = CalcMagicDirection();

		Vector3 magicPos = m_position + magicDir * 50.0f;
		magicPos.y += 80.0f;
		
		/**MagicManagerに魔法を聞く*/
		EnMagicType currentMagic = m_magicManager->GetMagicType();


		if (currentMagic==EnMagicType::None) {
			return;
		}


		if (!m_magicManager->IsReady(currentMagic)) {
			return;
		}

		/**ここが構造的に変
		魔法で管理しなければいけないエフェクトもここで出しているから*/
		if (currentMagic == EnMagicType::Heal)
		{
			int healHP = static_cast<int>(m_baseStatus.maxHp * m_magicManager->GetHealStatus().healRate);

			/**最大HPを回復させる
			これを前に置くかあとに置くかで回復量が変わる*/
			int MaxHPHeal = rand() % 100;
			int MaxHPTenPer = PLAYER_FIRST_MAX_HP * 0.1f;

			if (MaxHPHeal < 20) 
			{
				m_baseStatus.maxHp += MaxHPTenPer;
			}

			if (m_baseStatus.maxHp > PLAYER_FIRST_MAX_HP) 
			{
				m_baseStatus.maxHp = PLAYER_FIRST_MAX_HP;
			}

			Heal(healHP);
			m_magicManager->UseMagic(currentMagic);
			m_soundManager->PlayMagicSE(currentMagic, PLAYER_MAGIC_LEVEL, m_position);

			ChangeState(EnPlayerState::Attack);
			m_attackStateTimer = PLAYER_ATTACK_STATE_TIME;

			EffectEmitter* effect = NewGO<EffectEmitter>(0, "effect");
			effect->Init(GetMagicEffectNumber(EnMagicType::Heal, PLAYER_MAGIC_LEVEL));
			effect->SetScale(50.0f);
			effect->SetPosition(m_position);
			effect->Play();

			return;
		}

		//魔法の種類ごとにモデルとステータスを決める
		const char* modelPath = m_magicManager->GetModelPath(currentMagic);
		AttackMagicStatus status = m_magicManager->GetBaseStatus(currentMagic, PLAYER_MAGIC_LEVEL);

		AttackMagic* magic = NewGO<AttackMagic>(0, "magic");

		if (magic == nullptr) {
			return;
		}

		magic->SetMap(m_map);
		magic->SetSoundManager(m_soundManager);
		magic->Init(modelPath, status);
		m_magicManager->UseMagic(currentMagic);
		magic->SetPositionAndDirection(magicPos, magicDir);
		m_soundManager->PlayMagicSE(currentMagic, PLAYER_MAGIC_LEVEL, m_position);

		ChangeState(EnPlayerState::Attack);
		m_attackStateTimer = PLAYER_ATTACK_STATE_TIME;
	}
}

Vector3 Player::CalcMagicDirection() const
{
	/**プレイヤーの向き：前（Z）の向きを、今の回転で回す*/
	if (m_isShotToPlayerForward)
	{
		Vector3 playerDir = Vector3::Front;
		m_rotation.Apply(playerDir);
		playerDir.y = 0.0f;
		playerDir.Normalize();
		return playerDir;
	}

	Vector3 dir = g_camera3D->GetForward();
	dir.y = 0.0f;
	dir.Normalize();   
	return dir;
}

void Player::Die()
{
	m_position = m_startPosition;
	m_characterController.SetPosition(m_position);
	m_modelRender.SetPosition(m_position);

	m_baseStatus.maxHp /= 2;

	/**最大HPの下限を最大HPの半分とした*/
	if (m_baseStatus.maxHp <= 250) {

		m_baseStatus.maxHp = PLAYER_FIRST_MAX_HP/2;

	}

	m_baseStatus.hp = m_baseStatus.maxHp;

	m_soundManager->PlaySE(EnSound::PlayerDie);

	/**クリア画面に出す、死んだ回数を足す*/
	if (m_playRecord != nullptr)
	{
		m_playRecord->AddDeathCount();
	}

	/**燃えたまま復活しないように戻している
	関数にする理由は、Playerが直接触れないようにするため*/
	m_magicInfluence.ClearInfluence();
}


bool Player::IsHandLit()const
{
	if (m_torch != nullptr)
	{
		return true;
	}
	if (m_handLightTimer > 0.0f)
	{
		return true;
	}
	return false;
}

/**動いているかの状態を判断している*/
bool Player::GetIsMove()const 
{
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f) 
	{
		return true;
	}
	return false;
}

void Player::UpdateStartScene()
{
	/**体は隠しているが、カメラが引いたときに見えるので、正面を向いて待つ*/
	m_rotation.SetRotationYFromDirectionXZ(START_SCENE_FORWARD);
	m_modelRender.SetRotation(m_rotation);
	m_modelRender.PlayAnimation(enAnimationClip_Idle);

	/**メニューを開いている間は、たいまつ（B）と炎の魔法（ZR）を止める。B はメニューを閉じるボタンなので*/
	if (m_isMenuOpen == false)
	{
		/**B でたいまつを付ける・消す。スタート画面では、残りの本数を見ない・減らさない*/
		if (g_pad[0]->IsTrigger(enButtonB))
		{
			if (m_torch == nullptr)
			{
				m_torch = std::make_unique<Torch>(m_soundManager);
			}
			else
			{
				m_torch = nullptr;
			}
		}

		ShotStartMagic();
	}

	if (m_handLightTimer > 0.0f)
	{
		m_handLightTimer -= g_gameTime->GetFrameDeltaTime();
	}

	if (m_startCoolDownTimer > 0.0f)
	{
		m_startCoolDownTimer -= g_gameTime->GetFrameDeltaTime();
	}
}

void Player::ShotStartMagic()
{
	if (g_pad[0]->IsTrigger(enButtonRB2) == false)
	{
		return;
	}

	/**クールダウン中は撃てない。MagicManager のクールダウンを使うと、
	スタート画面で撃った分がゲームが始まってからも残るので、プレイヤーが別に数える*/
	if (m_startCoolDownTimer > 0.0f)
	{
		return;
	}

	/**一人称の腕の杖の先から、通路の奥の真ん中（目の高さ）へ向けて撃つ*/
	const Vector3 staffTipPos = m_firstPersonArms.GetStaffTipPosition();
	Vector3 aimPos = m_position + START_SCENE_FORWARD * START_MAGIC_AIM_LENGTH;
	aimPos.y += START_MAGIC_AIM_HEIGHT;
	Vector3 direction = aimPos - staffTipPos;
	direction.Normalize();

	Vector3 magicPos = staffTipPos;
	magicPos.y -= MAGIC_EFFECT_HEIGHT;

	/**炎を持っていなくても撃てる。ダメージはなし。クールダウンはゲーム中の炎と同じ長さ*/
	const char* modelPath = m_magicManager->GetModelPath(EnMagicType::Fire);
	AttackMagicStatus status = m_magicManager->GetBaseStatus(EnMagicType::Fire, PLAYER_MAGIC_LEVEL);
	status.m_attackValue = 0;

	AttackMagic* magic = NewGO<AttackMagic>(0, "magic");
	magic->SetMap(m_map);
	magic->SetSoundManager(m_soundManager);
	magic->Init(modelPath, status);
	magic->SetPositionAndDirection(magicPos, direction);
	m_soundManager->PlayMagicSE(EnMagicType::Fire, PLAYER_MAGIC_LEVEL, m_position);

	m_handLightTimer = START_HAND_LIGHT_TIME;
	m_startCoolDownTimer = status.m_maxCoolDown;
}


void IdleState::Enter(Player* player) 
{

}
void IdleState::Update(Player* player) 
{

	if(player->GetIsMove())
	{

		if (player->GetIsRun()) {
			player->ChangeState(EnPlayerState::Dash);
		}
		else {
			player->ChangeState(EnPlayerState::Walk);
		}
	}

}
void IdleState::Exit(Player* player) 
{

}


void WalkState::Enter(Player* player) 
{

}
void WalkState::Update(Player* player) 
{
	if(player->GetIsMove() == false)
	{
		player->ChangeState(EnPlayerState::Idle);
		return;
	}
	if(player->GetIsRun())
	{
		player->ChangeState(EnPlayerState::Dash);
	}
}
void WalkState::Exit(Player* player) 
{

}


void AttackState::Enter(Player* player) 
{

}
void AttackState::Update(Player* player) 
{
	player->UpdateAttackTimer();

	if(player->IsFinishedAttack())
	{
		player->ChangeState(EnPlayerState::Idle);
	}
}
void AttackState::Exit(Player* player) 
{

}


void DashState::Enter(Player* player) 
{

}
void DashState::Update(Player* player) 
{
	if (player->GetIsMove() == false)
	{
		player->ChangeState(EnPlayerState::Idle);
		return;
	}

	if (player->GetIsRun() == false)
	{
		player->ChangeState(EnPlayerState::Walk);
	}
}
void DashState::Exit(Player* player) 
{

}


void DodgeState::Enter(Player* player) 
{

}
void DodgeState::Update(Player* player) 
{
	if(player->IsFinishedDash())
	{
		player->ChangeState(EnPlayerState::Idle);
	}
}
void DodgeState::Exit(Player* player) 
{

}

