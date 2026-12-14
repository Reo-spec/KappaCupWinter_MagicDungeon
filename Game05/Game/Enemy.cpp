#include "stdafx.h"
#include "Enemy.h"
#include "Player.h"
#include "DebugLoadTimePanel.h"
#include "PlayRecord.h"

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

void IEnemy::UpdateAction()
{
	/**ゲームの場面のときだけ動く。それ以外は待っている形のまま止まる*/
	if (m_scene != EnScene::Play)
	{
		m_modelRender.PlayAnimation(enEnemyAnimationClip_Idle);
		return;
	}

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
		MoveToTarget(m_player->GetPosition());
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

void IEnemy::Die()
{
	m_isAlive = false;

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
	magic->Init(modelPath, status);
	magic->SetPositionAndDirection(magicPos, diff);

}

/**この関数は魔法の撃つタイミングとアニメーションのタイミングを合わせている*/
void IEnemy::CountDownMagicShot() 
{
	if (m_isShotDone || m_enemyState != 2) {
		return;
	}

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_magicTimer -= deltaTime;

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