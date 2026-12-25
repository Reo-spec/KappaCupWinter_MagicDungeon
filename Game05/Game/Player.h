#pragma once
#include "Character.h"
#include "SceneType.h"
#include "FirstPersonArms.h"

class MagicManager;
class Map;
class Torch;
class PlayRecord;
class SoundManager;
class Player;

//
///** 状態のインターフェース（ひな形） */
class IState
{
public:

	virtual ~IState() {};

	/** 初期化処理 */
	virtual void Enter(Player* player) = 0;
	/** 更新処理 */
	virtual void Update(Player* player) = 0;
	/** 終了処理 */
	virtual void Exit(Player* player) = 0;
};


/** 待機状態 */
class IdleState : public IState
{
public:
	void Enter(Player* player) override;
	void Update(Player* player) override;
	void Exit(Player* player) override;
};


///** 歩き */
class WalkState : public IState
{
public:
	void Enter(Player* player) override;
	void Update(Player* player) override;
	void Exit(Player* player) override;
};

///** 攻撃 */
class AttackState : public IState
{
public:
	void Enter(Player* player) override;
	void Update(Player* player) override;
	void Exit(Player* player) override;
};

///** 走り */
class DashState : public IState
{
public:
	void Enter(Player* player) override;
	void Update(Player* player) override;
	void Exit(Player* player) override;
};

///** 走り回避 */
class DodgeState : public IState
{
public:
	void Enter(Player* player) override;
	void Update(Player* player) override;
	void Exit(Player* player) override;
};

/** プレイヤーの状態 */
enum class EnPlayerState : uint8_t
{
	Idle = 0,	// 待機
	Walk,		// 歩き
	Attack,		// 魔法を撃つ
	Dash,		// ダッシュ
	Dodge,		// ダッシュ回避
	Max,		// 状態の最大数
};

class Player :  public Character
{
	/** 構造体やEnumなど */
private:

	/** アニメーションクリップ */
	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_Attack,
		enAnimationClip_Damage,
		enAnimationClip_Die,
		enAnimationClip_MoveAttack,
		enAnimationClip_Dash,
		enAnimationClip_Num,
	};


	/** メンバ変数群 */
private:
	std::array<IState*, static_cast<int>(EnPlayerState::Max)> m_stateList;

	/**撃つステートを続ける残り時間*/
	float m_attackStateTimer = 0.0f;

	/**ダッシュの残り時間（0 より大きい間はダッシュ中）*/
	float m_dashTimer = 0.0f;

	/**次にダッシュできるまでの残り時間*/
	float m_dashCoolDownTimer = 0.0f;

	/**ダッシュする向き（始めたときのスティックの向き）*/
	Vector3 m_dashDirection;

	/** アニメーションクリップ */
	AnimationClip animationClips[enAnimationClip_Num];

	/**死んだときに戻る地点*/
	Vector3 m_startPosition;

	/**走っているか*/
	bool m_isRun = false;

	MagicManager* m_magicManager = nullptr;
	Map* m_map = nullptr;
	PlayRecord* m_playRecord = nullptr;
	SoundManager* m_soundManager = nullptr;

	bool m_isMagicListOpen = false;

	std::unique_ptr<Torch> m_torch = nullptr;

	/**今鳴らしている足音（くり返しなので、止めるときに DeleteGO する）*/
	SoundSource* m_footstepSound = nullptr;

	/**今鳴らしている足音のステート（1 = 歩き、3 = 走り、0 = 鳴らしていない）*/
	int m_footstepState = 0;

	/**残りの HP が 2 割以下か（2 割になった瞬間だけ音を鳴らすため）*/
	bool m_isLowHp = false;

	/**たいまつを持つ左手の骨の番号*/
	int m_handBoneId = -1;

	/**今の場面（Game から教えてもらう）*/
	EnScene m_scene = EnScene::Start;
	EnScene m_requestScene = EnScene::Invalid;

	/**体を隠しているか*/
	bool m_isHideBody = false;

	/**スタート画面でメニューを開いているか*/
	bool m_isMenuOpen = false;

	/**魔法をプレイヤーの向いている方へ撃つか*/
	bool m_isShotToPlayerForward = false;

	/**スタート画面で魔法を撃ってから、手を照らしておく残り時間*/
	float m_handLightTimer = 0.0f;

	/**スタート画面の炎の、次に撃てるまでの残り時間（見せない。ゲーム中のクールダウンとは別）*/
	float m_startCoolDownTimer = 0.0f;

	/**スタート画面（一人称）で見せる腕*/
	FirstPersonArms m_firstPersonArms;

	/** プレイヤーのステート(状態)を表す */
	EnPlayerState m_playerState = EnPlayerState::Idle;


	/** Publicな関数 */
public:
	Player();
	
	void SetMap(Map* map) { m_map = map; }

	/**MagicManagerをいれるもの*/
	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	/**遊んだ記録をいれるもの（死んだら死んだ回数を足す）*/
	void SetPlayRecord(PlayRecord* playRecord) { m_playRecord = playRecord; }

	/**魔法を撃つ・たいまつを置く音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**手に持つたいまつも描く*/
	void Render(RenderContext& rc)override;

	/**場面を教えてもらう。カメラが引き始めたら、スタート画面のたいまつを消す*/
	void SetScene(const EnScene scene)
	{
		m_requestScene = scene;

		/**ポーズ中は UpdateAction が呼ばれないので、ポーズを閉じるときはここで止めるのをやめる
		（足音などを続きから鳴らすのは、次の UpdateAction でする）*/
		if (scene != EnScene::Pause)
		{
			SetPause(false);
		}
	}

	/**体（と手に持つたいまつ）を隠すか。一人称の間は隠す*/
	void SetHideBody(const bool isHide) { m_isHideBody = isHide; }

	/**一人称の腕（デバッグ GUI で、位置・向き・大きさを変えるため）*/
	FirstPersonArms* GetFirstPersonArms() { return &m_firstPersonArms; }

	/**魔法をプレイヤーの向いている方へ撃つか（false ならカメラの向き。デバッグGUIから）*/
	void SetShotToPlayerForward(const bool isPlayerForward) { m_isShotToPlayerForward = isPlayerForward; }

	/**スタート画面でメニューを開いているか（開いている間は、たいまつと炎の魔法を止める）*/
	void SetMenuOpen(const bool isMenuOpen) { m_isMenuOpen = isMenuOpen; }

	void  ChangeState(const EnPlayerState newState);

	/**Stateパターンで使用している関数たち*/
	bool GetIsRun() const { return m_isRun; }

	bool GetIsMove()const;

	void UpdateAttackTimer();

	bool IsFinishedAttack() const;

	bool IsFinishedDash() const;

	/** Privateな関数 */
private:
	~Player();
	//移動処理。
	void Move();
	//回転処理。
	void Rotation();
	//ステート管理。
	void ManageState();
	//アニメーションの再生。
	void PlayAnimation();
	/**ダッシュ回避の処理（X で始めて、決めた時間だけ前へ進む）*/
	void Dash();
	//魔法発射の処理関数
	void ShotMagic();

	// たいまつの更新
	void UpdateTorch();

	/**歩き・走りの足音を、ステートに合わせて鳴らす・止める*/
	void UpdateFootstepSound();

	/**残りの HP が 2 割になった瞬間に、知らせる音を鳴らす*/
	void UpdateLowHpSound();

	//魔法発射の向きの計算用の関数
	Vector3 CalcMagicDirection() const;

	//移動用の向き参照(ダッシュ回避にも使用)
	Vector3 GetCameraDirection(float stickX, float stickY) const;

	//更新処理。
	void UpdateAction()override;

	/**手に持つたいまつを、手の骨に合わせる*/
	void UpdateAfterModel()override;

	/**死んだときの処理*/
	void Die()override;

	/**スタート画面でやること（たいまつ・炎の魔法）*/
	void UpdateStartScene();

	/**スタート画面で、炎の魔法を撃つ（ダメージなし。クールダウンはゲーム中の炎と同じ長さで、見せない）*/
	void ShotStartMagic();

	/**スタート画面で、手が光で照らされているか（たいまつを付けている・魔法を撃った直後）。光がないときは腕を描かない*/
	bool IsHandLit()const;
};

