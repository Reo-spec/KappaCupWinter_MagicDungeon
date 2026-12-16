#pragma once
#include "Character.h"
#include "Magic.h"
#include "HpBar.h"
#include "EnemyType.h"
#include "SceneType.h"

class Player;
class PlayRecord;
class SoundManager;

/**castする回数を減らすため
	なぜcastする回数が減るかというと勝手にintに変えているから*/
enum EnEnemyAnimationClip {		/**アニメーション。*/
	enEnemyAnimationClip_Idle,
	enEnemyAnimationClip_Walk,
	enEnemyAnimationClip_Attack,
	enEnemyAnimationClip_Die,
	enEnemyAnimationClip_Num,
};

struct EnemyStatus 
{
	//敵のステータスをいれる
	EnMagicType magicType = EnMagicType::None;
	int maxHp = 0; 
	float moveSpeed = 0.0f;
	const char* modelPath = nullptr;
	float attackInterval = 0.0f;
	/**敵が攻撃してくる距離*/
	float attackRange = 0.0f;
	float chaseRange = 0.0f;
	/**animationのパスをいれる*/
	const char* animationPath[enEnemyAnimationClip_Num]{};
	float hight = 0.0f;

};

/**
*これは敵の
* 基底クラス
* 親クラスはCharacter
* このクラスは全ての敵に共通する
*/
class IEnemy : public Character
{
public:

	void SetPlayer(Player* player) { m_player = player; }

	/**色々な敵の撃つ魔法の種類を返している*/
	EnMagicType GetEnemyMagic()const { return m_enemyStatus.magicType; }

	/**その敵の魔法のステータスとファイルパスをコピーしていれている*/
	void SetMagicStatusAndPath(const AttackMagicStatus& status, const char* modelPath);

	void SetMap(const Map* map) { m_map = map; }

	/**場面を教えてもらう（Map から）*/
	void SetScene(const EnScene scene) { m_scene = scene; }

	/**遊んだ記録を教えてもらう（Map から。死んだら倒した数を足す）*/
	void SetPlayRecord(PlayRecord* playRecord) { m_playRecord = playRecord; }

	/**音の係を教えてもらう（Map から。魔法を撃った音・当たった音を鳴らす）*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**止めるか（デバッグGUIから Map をとおして）。止めている間は動かず・撃たず、アニメも止まる。魔法には当たる*/
	void SetStop(const bool isStop) { m_isStop = isStop; }

	/**攻撃だけにするか（デバッグGUIから Map をとおして）。歩かないが、プレイヤーの方を向いて、いつもどおり撃つ*/
	void SetAttackOnly(const bool isAttackOnly) { m_isAttackOnly = isAttackOnly; }

	/**生きていて、プレイヤーが追いかける距離（chaseRange）の内側にいるか（Map から。BGM に使う）*/
	bool IsChasePlayer()const;

	/**HpBarから持ってきたやつを使えるように*/
	void Render(RenderContext& rc)override;

protected:

	//初期化
	void Init(Vector3 position, const EnemyStatus& status);

	void UpdateAction()override;

	EnemyStatus m_enemyStatus;

	Player* m_player = nullptr;

	/**敵が魔法を打つためのステータス*/
	AttackMagicStatus m_attackMagicStatus;

	/**敵が撃つ魔法のモデルパス*/
	const char* m_modelPath = nullptr;

	void MoveToTarget(const Vector3&target);

	IEnemy() {};
	virtual ~IEnemy();

	void Die()override;

	float m_nextAttackLimit = 7.0f;

	/**animationをいれる箱*/
	AnimationClip m_animationClips[enEnemyAnimationClip_Num];		/**アニメーションクリップ。*/

	/**敵のアニメーションを管理*/
	void ManageEnemyState();

	/**魔法で攻撃する*/
	void MagicAttack();

	/**魔法を撃つ準備(作業分け)*/
	void ReadyMagic();

	/**氷のレベル2：弾は撃たず、敵のまわりに範囲攻撃を出す*/
	void IceAreaAttack();

	/**氷の範囲が広がっている間、プレイヤーが入ったら当てる*/
	void UpdateIceAreaHit();

	/**氷の範囲のエフェクトが終わったら、範囲の音を止める*/
	void UpdateIceAreaSound();

	/**雷のレベル2：一瞬のビームを出す*/
	void ThunderBeamAttack();

	/**雷のためている間、ねらう向きをプレイヤーに合わせ、予告の線を動かす*/
	void UpdateThunderAim();

	/**ビームの出る所（敵の少し前、この高さ）*/
	Vector3 GetBeamStartPosition()const;

	/**ビームの長さを決める（壁に当たったらそこで止まる）*/
	float CalcBeamLength(const Vector3& startPosition)const;

	/**ビームと予告の線のエフェクトを、出る所・向き・長さに合わせる*/
	void SetBeamEffectTransform(EffectEmitter* effect, const Vector3& startPosition, const float length);

	/**魔法とアニメーションの差を減らす関数*/
	void CountDownMagicShot();

	/**死んだときの処理を受け持つ関数(作業分け)
	{やられのアニメーションを再生して、終わったら消す}*/
	void CountDownDie();

	/**敵のHPバーを動かす*/
	void UpdateHpBar();

	/**HPばーを出しておく残り時間を記録している*/
	void UpdateHpBarTimer();

	/**今、見えているかどうかをカメラからとってくる*/
	bool IsVisibleFromCamera()const;

	/**HPバーを出しておく残り時間*/
	float m_hpBarShowTimer = 0.0f;

	/**頭の上のHPバー*/
	HpBar m_hpBar;

	/**HPバーを見せるか（カメラの後ろ・遠くの敵は見せない）*/
	bool m_isHpBarVisible = false;

	int m_enemyState = 0;

	/**敵が生きているかどうか*/
	bool m_isAlive = true;

	/**アニメーションをステートで振り分ける*/
	void PlayAnimation();

	/**魔法を出すまで残りの時間*/
	float m_magicTimer = 0.0f;

	/**もう魔法を出したか*/
	bool m_isShotDone = false;

	/**氷の範囲の当たりが残っている時間*/
	float m_iceAreaTimer = 0.0f;

	/**氷の範囲がもうプレイヤーに当たったか（1回の攻撃で1回だけ当てる）*/
	bool m_isIceAreaHit = false;

	/**氷の範囲の音（くり返し鳴らすので、エフェクトが終わったら自分で消す）*/
	SoundSource* m_iceAreaSound = nullptr;

	/**氷の範囲の音を止めるまでの残りの時間*/
	float m_iceAreaSoundTimer = 0.0f;

	/**雷のビームをねらう向き*/
	Vector3 m_thunderDirection;

	/**雷の予告の線（ためている間だけある）*/
	EffectEmitter* m_warnEffect = nullptr;

	/**今の場面（Game から Map をとおして教えてもらう）*/
	EnScene m_scene = EnScene::Start;

	/**止められているか（デバッグGUI）*/
	bool m_isStop = false;

	/**攻撃だけにしているか（デバッグGUI）*/
	bool m_isAttackOnly = false;

private:

	const Map* m_map = nullptr;

	/**遊んだ記録（Game が持っている本体を指す）*/
	PlayRecord* m_playRecord = nullptr;

	/**音の係（Game が持っている本体を指す）*/
	SoundManager* m_soundManager = nullptr;

};

class FireEnemy :public IEnemy 
{
public:
	void Init(Vector3 position);
};

class IceEnemy :public IEnemy
{
public:
	void Init(Vector3 position);
};

class ThunderEnemy :public IEnemy
{
public:
	void Init(Vector3 position);
};

