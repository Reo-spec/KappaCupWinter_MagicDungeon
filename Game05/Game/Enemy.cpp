#include "stdafx.h"
#include "Enemy.h"
#include "Player.h"
#include "DebugLoadTimePanel.h"
#include "PlayRecord.h"
#include "Map.h"
#include "SoundManager.h"

namespace
{
	/**敵の HP バーの大きさ*/
	static constexpr float ENEMY_HP_BAR_WIDTH = 100.0f;
	static constexpr float ENEMY_HP_BAR_HEIGHT = 10.0f;

	/**攻撃を始めてから球を出すためのOffset的な役割*/
	static constexpr float ATTACK_FRAME_TIME = 0.5f;

	/**敵側の1回目の凍る時間の定数*/
	static constexpr float ENEMY_BASE_FROZEN_TIME = 3.0f;

	/**レイで敵のHPバーの管理を行っている
	ここから下はそれに必要な定数を置いている*/

	/**見えなくなったHPバーを消すまでの時間*/
	static constexpr float ENEMY_HP_BAR_KEEP_TIME = 0.5f;
	/**之より遠い敵のHPバーは出さない*/
	static constexpr float ENEMY_HP_BAR_MAX_DISTANCE = 2000.0f;


	/**レイの始まり、プレイヤーの足元から頭よりも少し上の位置*/
	static constexpr float RAY_START_OFFSET_Y = 135.0f;
	/**レイの終わり、敵の体の真ん中の高さ*/
	static constexpr float RAY_END_OFFSET_Y = 65.0f;
	/**レイの終わりを、敵の真ん中から手前に戻す長さ*/
	static constexpr float RAY_END_BACK_LENGTH = 50.0f;

	/**魔法のエフェクトの大きさ（Magic.cpp の MAGIC_EFFECT_SCALE と同じ値）*/
	static constexpr float ENEMY_MAGIC_EFFECT_SCALE = 50.0f;

	/**氷のレベル2の範囲の半径（通路の端から端くらい）*/
	static constexpr float ICE_AREA_RADIUS = 200.0f;//TODO(仕様未定)
	/**氷の範囲が広がっている間、当たりを残しておく時間（あとから入っても凍るように）*/
	static constexpr float ICE_AREA_HIT_TIME = 0.3f;//TODO(仕様未定)
	/**氷の範囲の音を鳴らしておく時間（エフェクト iceAreaLv2 の長さ。90 フレーム = 1.5 秒）*/
	static constexpr float ICE_AREA_SOUND_TIME = 1.5f;

	/**雷のビームのいちばん長い長さ（通路2枚分）*/
	static constexpr float THUNDER_BEAM_LENGTH = 800.0f;//TODO(仕様未定)
	/**ビームの真ん中の線から、この距離までなら当たる*/
	static constexpr float THUNDER_BEAM_WIDTH = 68.0f;//TODO(仕様未定)
	/**撃つこの時間前に、ねらう向きを止める*/
	static constexpr float THUNDER_AIM_LOCK_TIME = 0.1f;//TODO(仕様未定)
	/**ビームが壁に当たっていないかを、この長さごとに調べる*/
	static constexpr float THUNDER_BEAM_STEP = 20.0f;
	/**ビームの出る高さ*/
	static constexpr float THUNDER_BEAM_HEIGHT = 75.0f;
	/**ビームの出る所を、敵の真ん中から前に出す長さ*/
	static constexpr float THUNDER_BEAM_START_OFFSET = 50.0f;
	/**ビームと予告の線のエフェクトを作ったときの長さ（エフェクトの 16 × 大きさ 50）*/
	static constexpr float THUNDER_BEAM_EFFECT_LENGTH = 800.0f;


	static constexpr EnemyStatus FIRE_ENEMY_STATUS =
	{
		EnMagicType::Fire,
		300,
		120.0f,
		"Assets/modelData/fireSlimeAnim.tkm",
		3.0f,
		1000.0f,
		1200.0f,
		{ "Assets/animData/fireSlime_idle.tka",/**animationPathを渡している*/
		"Assets/animData/fireSlime_move.tka",
		"Assets/animData/fireSlime_attack.tka",
		"Assets/animData/fireSlime_die.tka" },
		115.0f
	};

	static constexpr EnemyStatus ICE_ENEMY_STATUS =
	{
		EnMagicType::Ice,
		280,
		130.0f,
		"Assets/modelData/iceGoblinAnim.tkm",
		2.0f,
		1000.0f,
		1250.0f,
		{ "Assets/animData/iceGoblin_idle.tka",
		"Assets/animData/iceGoblin_move.tka",
		"Assets/animData/iceGoblin_attack.tka",
		"Assets/animData/iceGoblin_die.tka", },
		120
	};

	static constexpr EnemyStatus THUNDER_ENEMY_STATUS =
	{
		EnMagicType::Thunder,
		400,
		90.0f,
		"Assets/modelData/thunderGolemAnim.tkm",
		3.0f,
		1000.0f,
		1250.0f,
		{ "Assets/animData/thunderGolem_idle.tka",
		"Assets/animData/thunderGolem_move.tka",
		"Assets/animData/thunderGolem_attack.tka",
		"Assets/animData/thunderGolem_die.tka", },
		190
	};
}

void IEnemy::Init(Vector3 position,const EnemyStatus&status)
{
	m_enemyStatus = status;
	m_position = position;

	g_loadTimePanel.BeginSum("      Enemy: animation load");
	for (int i = 0;i < enEnemyAnimationClip_Num;i++)
	{
		m_animationClips[i].Load(m_enemyStatus.animationPath[i]);
		m_animationClips[enEnemyAnimationClip_Idle].SetLoopFlag(true);
		m_animationClips[enEnemyAnimationClip_Walk].SetLoopFlag(true);
		m_animationClips[enEnemyAnimationClip_Attack].SetLoopFlag(false);
		m_animationClips[enEnemyAnimationClip_Die].SetLoopFlag(false);
	}
	g_loadTimePanel.EndSum("      Enemy: animation load");

	g_loadTimePanel.BeginSum("      Enemy: model");
	m_modelRender.Init(m_enemyStatus.modelPath,m_animationClips,enEnemyAnimationClip_Num,enModelUpAxisZ);
	g_loadTimePanel.EndSum("      Enemy: model");
	m_modelRender.SetPosition(m_position);
	g_loadTimePanel.BeginSum("      Enemy: character controller");
	m_characterController.Init(40.0f, 50.0f, position);
	g_loadTimePanel.EndSum("      Enemy: character controller");
	m_baseStatus.maxHp = m_enemyStatus.maxHp;
	m_baseStatus.hp = m_baseStatus.maxHp;
	/**凍る時間を、魔法の効果のかかりに教える*/
	m_magicInfluence.SetBaseFrozenTime(ENEMY_BASE_FROZEN_TIME);

	g_loadTimePanel.BeginSum("      Enemy: hp bar");
	m_hpBar.Init(ENEMY_HP_BAR_WIDTH, ENEMY_HP_BAR_HEIGHT,Vector4(1.0f, 0.0f, 0.0f, 1.0f));
	g_loadTimePanel.EndSum("      Enemy: hp bar");
}

void IEnemy::SetScene(const EnScene scene)
{
	m_scene = scene;

	/**ポーズ中は止める。氷の範囲の音（くり返し）も止め、閉じたら続きから鳴らす*/
	SetPause(scene == EnScene::Pause);
	if (m_iceAreaSound != nullptr)
	{
		if (scene == EnScene::Pause)
		{
			m_iceAreaSound->Pause();
		}
		if (scene == EnScene::Play)
		{
			m_iceAreaSound->Play(true);
		}
	}
}

void IEnemy::UpdateAction()
{
	/**氷の範囲の音は、クリア画面になっても鳴り続けないよう、場面の切り上げより先に数える*/
	UpdateIceAreaSound();

	/**ゲームの場面のときだけ動く。それ以外は待っている形のまま止まる*/
	if (m_scene != EnScene::Play)
	{
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Idle);
		return;
	}

	/**氷の範囲は、撃った敵が凍ったり死んだりしても残すので、切り上げより先に数える*/
	UpdateIceAreaHit();

	if (m_magicInfluence.IsFrozen())
	{
		m_modelRender.SetAnimationSpeed(0.0f);
	}
	else
	{
		m_modelRender.SetAnimationSpeed(1.0f);
	}

	/**死んだらこの関数の中を通って切り上げ*/
	if (!m_isAlive) {
		CountDownDie();

		return;
	}

	/**止められているときは、その場で止まって魔法に当たるだけ*/
	if (m_isStop)
	{
		m_modelRender.SetAnimationSpeed(0.0f);
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z = 0.0f;
		MoveAction();
		CheckHitMagic("magic");
		if (m_player != nullptr)
		{
			UpdateHpBarTimer();
		}
		return;
	}

	MoveAction();

	//毎フレーム魔法にあったっているかをとっている
	CheckHitMagic("magic");

	//プレイヤーが渡されていなかったら動かない
	if (m_player == nullptr) {
		return;
	}

	UpdateHpBarTimer();

	if (m_magicInfluence.IsFrozen()) {
		return;
	}

	Vector3 diff = m_player->GetPosition() - m_position;
	diff.y = 0.0f;

	/**プレイヤーの方向を向くかどうかを場合分けしている*/
	if (diff.Length() < m_enemyStatus.chaseRange)
	{
		/**攻撃だけのときは歩かず、プレイヤーの方を向くだけ*/
		if (m_isAttackOnly)
		{
			m_moveSpeed.x = 0.0f;
			m_moveSpeed.z = 0.0f;

			Vector3 toPlayer = diff;
			toPlayer.Normalize();
			m_rotation.SetRotationYFromDirectionXZ(toPlayer);
			m_modelRender.SetRotation(m_rotation);
		}
		else
		{
			MoveToTarget(m_player->GetPosition());
		}
	}
	else {
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z = 0.0f;
	}

	if (m_enemyState == 2)
	{
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z = 0.0f;
	}


	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_nextAttackLimit -= deltaTime;

	if (diff.Length() <= m_enemyStatus.attackRange && m_nextAttackLimit <= 0.0f) {
		ReadyMagic();
		m_nextAttackLimit = m_enemyStatus.attackInterval;
	}

	CountDownMagicShot();

	ManageEnemyState();

	PlayAnimation();

}


bool IEnemy::IsVisibleFromCamera()const 
{
	/**遠すぎる敵を切り上げで見ないようにする*/
	Vector3 toPlayer = m_player->GetPosition() - m_position;
	if (toPlayer.Length() > ENEMY_HP_BAR_MAX_DISTANCE) 
	{
		return false;
	}

	/**レイの始まり、プレイヤーの頭上*/
	Vector3 rayStart = m_player->GetPosition();
	rayStart.y += RAY_START_OFFSET_Y;

	/**敵の体の真ん中に置く*/
	Vector3 enemyCenter = m_position;
	enemyCenter.y += RAY_END_OFFSET_Y;

	/**敵の真ん中、終わりから始まりの向き*/
	Vector3 toStart = rayStart - enemyCenter;
	toStart.Normalize();

	/***/
	Vector3 rayEnd = enemyCenter + toStart * RAY_END_BACK_LENGTH;

	/**当たったかどうかを判別している*/
	Vector3 hitPosition;
	/**レイの引数は始まりの位置と終わりの位置と当たった位置(座標)をいれる入れ物*/
	const bool isHit = PhysicsWorld::GetInstance()->RayTest(rayStart, rayEnd, hitPosition);

	return !isHit;
}

void IEnemy::UpdateHpBar() 
{

	/**HPの割合でバーの長さを決める*/
	if (m_baseStatus.maxHp > 0) {
		float ratio = static_cast<float>(m_baseStatus.hp) / static_cast<float>(m_baseStatus.maxHp);
		m_hpBar.SetRatio(ratio);
	}

	/**頭の上の「世界の座標」*/
	Vector3 headPosition = m_position;
	headPosition.y += m_enemyStatus.hight;

	Vector3 headDirection = headPosition - g_camera3D->GetPosition();

	/**このDotの関数はｃ++のライブラリにある標準装備であり、
	Dotはベクトルの内積を計算して出している。なぜ内積が必要になったかというとその敵がカメラの前にいるのか、
	後ろにいるのかを調べて後ろにいるのなら表示しないということっを知るため。
	内積を使って0か1で向きを判断している*/
	float dotHead = headDirection.Dot(g_camera3D->GetForward());

	if (dotHead <= 0) {
		m_isHpBarVisible = false;

		return;
	}

	/**世界の座標を「画面の座標」に直す*/
	Vector2 screenPosition;
	g_camera3D->CalcScreenPositionFromWorldPosition(screenPosition, headPosition);

	/**バーは基準が左側だからそれに揃える*/
	m_hpBar.SetPosition(Vector3(screenPosition.x - ENEMY_HP_BAR_WIDTH * 0.5f, screenPosition.y, 0.0f));

	m_isHpBarVisible = true;

}


void IEnemy::UpdateHpBarTimer() 
{
	if (IsVisibleFromCamera()) 
	{
		/**敵が見えている間は、タイマーをMAXに戻す*/
		m_hpBarShowTimer = ENEMY_HP_BAR_KEEP_TIME;
	}
	else 
	{
		/**敵が見えなくなったらじわじわ減らす*/
		m_hpBarShowTimer -= g_gameTime->GetFrameDeltaTime();
	}

	if (m_hpBarShowTimer > 0.0f) {
		/**今までどうり位置を動かす*/
		UpdateHpBar();
	}
	else {
		m_hpBarShowTimer = 0.0f;
		m_isHpBarVisible = false;
	}
}

void IEnemy::Render(RenderContext& rc)
{
	//親（Character）の Render で、モデルを描く
	Character::Render(rc);

	/**敵がこちら(カメラを見ているかどうか)を見ているかどうかで見ていたらHPバーを描画する*/
	if (m_isHpBarVisible) 
	{	
		//そのあとに HP バーを描く
		m_hpBar.Render(rc);
	}
}

IEnemy::~IEnemy()
{
	/**予告の線はくり返し出るエフェクトなので、止めないと残り続ける*/
	if (m_warnEffect != nullptr)
	{
		m_warnEffect->Stop();
		m_warnEffect = nullptr;
	}

	/**氷の範囲の音はくり返し鳴っているので、止めないと鳴り続ける*/
	if (m_iceAreaSound != nullptr)
	{
		DeleteGO(m_iceAreaSound);
		m_iceAreaSound = nullptr;
	}
}

bool IEnemy::IsChasePlayer()const
{
	if (m_isAlive == false || m_player == nullptr)
	{
		return false;
	}

	/**UpdateAction でプレイヤーの方へ向かうときと同じ決め方（高さは見ない）*/
	Vector3 diff = m_player->GetPosition() - m_position;
	diff.y = 0.0f;
	if (diff.Length() < m_enemyStatus.chaseRange)
	{
		return true;
	}
	return false;
}

void IEnemy::Die()
{
	m_isAlive = false;

	/**ためている間に倒されたら、予告の線を消す*/
	if (m_warnEffect != nullptr)
	{
		m_warnEffect->Stop();
		m_warnEffect = nullptr;
	}

	/**クリア画面に出す、倒した数を足す（Character::Damage が HP 0 になったときに 1 回だけ呼ぶ）*/
	if (m_playRecord != nullptr)
	{
		m_playRecord->AddDefeatCount();
	}
}

//最初はプレイヤーに向かって歩くだけ
//だがあとから改良できるようにTargetになっている
void IEnemy::MoveToTarget(const Vector3& target) 
{
	Vector3 diff = target - m_position;
	diff.y = 0.0f;

	if (diff.Length() <= 165.0f) {
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z= 0.0f;
		return;
	}

	diff.Normalize();
	m_moveSpeed.x = m_enemyStatus.moveSpeed * diff.x;
	m_moveSpeed.z = m_enemyStatus.moveSpeed * diff.z;

	//キャラクターの方向を変える。
	m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
	//回転を伝える。
	m_modelRender.SetRotation(m_rotation);
	
}

void IEnemy::SetMagicStatusAndPath(const AttackMagicStatus& status, const char* modelPath) 
{
	/**魔法のステータスとファイルパスをコピーして渡す*/
	m_attackMagicStatus = status;
	m_modelPath = modelPath;
}

void IEnemy::ManageEnemyState()
{

	if (m_enemyState == 2 && m_modelRender.IsPlayingAnimation())
	{
		return;
	}

	/**移動していたら*/
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{


		//ステートを1(歩き)にする。
		m_enemyState = 1;

	}
	//xとzの移動速度が無かったら(スティックの入力が無かったら)。
	else
	{
		//ステートを0(待機)にする。
		m_enemyState = 0;
	}

	if (!m_isAlive)
	{
		m_enemyState = 3;
	}
}



void IEnemy::MagicAttack() 
{
	/**魔法を渡されていない敵が撃たないようにする*/
	if (m_attackMagicStatus.m_magicType == EnMagicType::None) {
		return;
	}

	/**レベル2の氷と雷は弾を撃たない*/
	if (m_attackMagicStatus.m_level >= 2 && m_attackMagicStatus.m_magicType == EnMagicType::Ice) {
		IceAreaAttack();
		return;
	}
	if (m_attackMagicStatus.m_level >= 2 && m_attackMagicStatus.m_magicType == EnMagicType::Thunder) {
		ThunderBeamAttack();
		return;
	}

	//向いてる方向をとる
	Vector3 diff = m_player->GetPosition()-m_position;
	diff.y = 0.0f;

	diff.Normalize();

	Vector3 magicPos = m_position + diff * 50.0f;
	magicPos.y += 50.0f;

	//魔法の種類ごとにモデルとステータスを決める
	const char* modelPath = m_modelPath;
	AttackMagicStatus status = m_attackMagicStatus;

	AttackMagic* magic = NewGO<AttackMagic>(0, "enemyMagic");

	if (magic == nullptr) {
		return;
	}

	magic->SetMap(m_map);
	magic->SetSoundManager(m_soundManager);
	magic->Init(modelPath, status);
	magic->SetPositionAndDirection(magicPos, diff);

	/**撃った音（プレイヤーから遠いほど小さい）*/
	m_soundManager->PlayMagicSE(status.m_magicType, status.m_level, m_position);

}

/**この関数は魔法の撃つタイミングとアニメーションのタイミングを合わせている*/
void IEnemy::CountDownMagicShot() 
{
	if (m_isShotDone || m_enemyState != 2) {
		return;
	}

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_magicTimer -= deltaTime;

	/**雷のレベル2は、撃つ少し前までプレイヤーをねらい続け、そこでピタッと止める*/
	if (m_attackMagicStatus.m_level >= 2 && m_attackMagicStatus.m_magicType == EnMagicType::Thunder) {
		if (m_magicTimer > THUNDER_AIM_LOCK_TIME) {
			UpdateThunderAim();
		}
	}

	if (m_magicTimer <= 0.0f) {
		MagicAttack();

		/**魔法を撃ったかどうか*/
		m_isShotDone = true;
	}
}

void IEnemy::CountDownDie() 
{
	/**生きていたら切り上げ*/
	if (m_isAlive) {
		return;
	}

	/**Stateを死んだときの状態にする*/
	m_enemyState = 3;

	/**ここにこの関数を置く理由はif式で切り上げを作っているから
	本来のアニメーションを再生するところを通らなくなるから*/
	PlayAnimation();

	if (!m_modelRender.IsPlayingAnimation()) {
		DeleteGO(this);
	}

}

/**魔法を撃つ準備をしている(これはOffset的なもの)*/
void IEnemy::ReadyMagic() 
{
	/**エネミーのStateを2(魔法を撃っている状態)に変化させている*/
	m_enemyState = 2;

	m_magicTimer = ATTACK_FRAME_TIME;

	m_isShotDone = false;

	/**雷のレベル2は、ためている間に予告の線を出す*/
	if (m_attackMagicStatus.m_level >= 2 && m_attackMagicStatus.m_magicType == EnMagicType::Thunder) {
		/**前の線が残っていたら止めてから作る*/
		if (m_warnEffect != nullptr) {
			m_warnEffect->Stop();
		}

		m_warnEffect = NewGO<EffectEmitter>(0);
		m_warnEffect->Init(THUNDER_WARN_EFFECT_NUMBER);
		UpdateThunderAim();
		m_warnEffect->Play();
	}
}

void IEnemy::IceAreaAttack()
{
	/**敵の足もとに吹雪のエフェクトを出す*/
	EffectEmitter* effect = NewGO<EffectEmitter>(0);
	effect->Init(GetMagicEffectNumber(EnMagicType::Ice, m_attackMagicStatus.m_level));
	effect->SetScale(Vector3(ENEMY_MAGIC_EFFECT_SCALE, ENEMY_MAGIC_EFFECT_SCALE, ENEMY_MAGIC_EFFECT_SCALE));
	effect->SetPosition(m_position);
	effect->Play();

	/**ここから少しの間、範囲に入ったら当たる*/
	m_iceAreaTimer = ICE_AREA_HIT_TIME;
	m_isIceAreaHit = false;

	/**範囲の音は、エフェクトが出ている間だけ鳴らす。前の音が残っていたら止めてから鳴らす*/
	if (m_iceAreaSound != nullptr)
	{
		DeleteGO(m_iceAreaSound);
	}
	m_iceAreaSound = m_soundManager->PlayLoopSEAtPosition(EnSound::IceMagicLv2, m_position);
	m_iceAreaSoundTimer = ICE_AREA_SOUND_TIME;
}

void IEnemy::UpdateIceAreaSound()
{
	if (m_iceAreaSound == nullptr) {
		return;
	}

	m_iceAreaSoundTimer -= g_gameTime->GetFrameDeltaTime();

	if (m_iceAreaSoundTimer <= 0.0f) {
		DeleteGO(m_iceAreaSound);
		m_iceAreaSound = nullptr;
	}
}

void IEnemy::UpdateIceAreaHit()
{
	if (m_iceAreaTimer <= 0.0f) {
		return;
	}

	m_iceAreaTimer -= g_gameTime->GetFrameDeltaTime();

	/**1回の攻撃では1回だけ当てる*/
	if (m_isIceAreaHit || m_player == nullptr) {
		return;
	}

	Vector3 diff = m_player->GetPosition() - m_position;
	diff.y = 0.0f;

	if (diff.Length() <= ICE_AREA_RADIUS) {
		m_player->ReceiveMagic(EnMagicType::Ice, m_attackMagicStatus.m_level, m_attackMagicStatus.m_attackValue);
		m_soundManager->PlayMagicHitSE(EnMagicType::Ice, m_player->GetPosition());
		m_isIceAreaHit = true;
	}
}

void IEnemy::ThunderBeamAttack()
{
	/**撃ったら予告の線は消す*/
	if (m_warnEffect != nullptr) {
		m_warnEffect->Stop();
		m_warnEffect = nullptr;
	}

	const Vector3 startPosition = GetBeamStartPosition();
	const float length = CalcBeamLength(startPosition);

	/**プレイヤーがビームの線の横、どれだけ離れているかを調べる*/
	Vector3 toPlayer = m_player->GetPosition() - startPosition;
	toPlayer.y = 0.0f;

	/**内積で、ビームの向きにどれだけ進んだ所にいるかを出す*/
	const float forwardLength = toPlayer.Dot(m_thunderDirection);

	/**ビームの前と後ろの外にいたら当たらない*/
	if (forwardLength >= 0.0f && forwardLength <= length) {
		/**ビームの線からプレイヤーまでの横の長さ*/
		Vector3 side = toPlayer - m_thunderDirection * forwardLength;

		if (side.Length() <= THUNDER_BEAM_WIDTH) {
			m_player->ReceiveMagic(EnMagicType::Thunder, m_attackMagicStatus.m_level, m_attackMagicStatus.m_attackValue);
			m_soundManager->PlayMagicHitSE(EnMagicType::Thunder, m_player->GetPosition());
		}
	}

	/**撃った音（プレイヤーから遠いほど小さい）*/
	m_soundManager->PlayMagicSE(EnMagicType::Thunder, m_attackMagicStatus.m_level, m_position);

	//TODO(仕様未定) 当たったときのエフェクトをどこに出すか
	EffectEmitter* effect = NewGO<EffectEmitter>(0);
	effect->Init(GetMagicEffectNumber(EnMagicType::Thunder, m_attackMagicStatus.m_level));
	SetBeamEffectTransform(effect, startPosition, length);
	effect->Play();
}

void IEnemy::UpdateThunderAim()
{
	if (m_player == nullptr) {
		return;
	}

	m_thunderDirection = m_player->GetPosition() - m_position;
	m_thunderDirection.y = 0.0f;
	m_thunderDirection.Normalize();

	/**予告の線をねらう向きに合わせて動かす*/
	if (m_warnEffect != nullptr) {
		const Vector3 startPosition = GetBeamStartPosition();
		SetBeamEffectTransform(m_warnEffect, startPosition, CalcBeamLength(startPosition));
	}
}

Vector3 IEnemy::GetBeamStartPosition()const
{
	Vector3 startPosition = m_position + m_thunderDirection * THUNDER_BEAM_START_OFFSET;
	startPosition.y += THUNDER_BEAM_HEIGHT;

	return startPosition;
}

float IEnemy::CalcBeamLength(const Vector3& startPosition)const
{
	/**少しずつ先へのばして、壁があったらそこで止める*/
	float length = 0.0f;
	while (length < THUNDER_BEAM_LENGTH) {
		Vector3 checkPosition = startPosition + m_thunderDirection * (length + THUNDER_BEAM_STEP);

		if (m_map->IsWallAndCheckPosition(checkPosition)) {
			break;
		}

		length += THUNDER_BEAM_STEP;
	}

	return length;
}

void IEnemy::SetBeamEffectTransform(EffectEmitter* effect, const Vector3& startPosition, const float length)
{
	/**エフェクトはビームの真ん中が中心なので、長さの半分だけ前に置く*/
	Vector3 centerPosition = startPosition + m_thunderDirection * (length * 0.5f);
	effect->SetPosition(centerPosition);

	Quaternion rotation;
	rotation.SetRotationYFromDirectionXZ(m_thunderDirection);
	effect->SetRotation(rotation);

	/**エフェクトは 800 の長さで作ったので、壁で短くなった分だけ奥行きをちぢめる*/
	effect->SetScale(Vector3(ENEMY_MAGIC_EFFECT_SCALE, ENEMY_MAGIC_EFFECT_SCALE, ENEMY_MAGIC_EFFECT_SCALE * length / THUNDER_BEAM_EFFECT_LENGTH));
}

void IEnemy::PlayAnimation() 
{
	switch (m_enemyState) 
	{
	case 0:
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Idle);
		break;
    /**歩きのanimation*/
	case 1:
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Walk);
		break;
	/**攻撃のanimation*/
	case 2:
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Attack);
		break;
	/**倒される時のanimation*/
	case 3:
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Die);
		break;
	default:
		break;
	}
}


void FireEnemy::Init(Vector3 position)
{
	IEnemy::Init(position, FIRE_ENEMY_STATUS);

}

void IceEnemy::Init(Vector3 position) 
{
	IEnemy::Init(position, ICE_ENEMY_STATUS);
}

void ThunderEnemy::Init(Vector3 position)
{
	IEnemy::Init(position, THUNDER_ENEMY_STATUS);
}