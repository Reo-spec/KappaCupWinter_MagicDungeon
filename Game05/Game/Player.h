#pragma once
#include "Character.h"
#include "SceneType.h"
#include "FirstPersonArms.h"

class MagicManager;
class Map;
class Torch;
class PlayRecord;
class SoundManager;


class Player :  public Character
{
public:
	Player();
	
	int playerState = 0;	//プレイヤーのステート(状態)を表す変数。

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
	void SetScene(const EnScene scene);

	/**体（と手に持つたいまつ）を隠すか。一人称の間は隠す*/
	void SetHideBody(const bool isHide) { m_isHideBody = isHide; }

	/**一人称の腕（デバッグ GUI で、位置・向き・大きさを変えるため）*/
	FirstPersonArms* GetFirstPersonArms() { return &m_firstPersonArms; }

	/**魔法をプレイヤーの向いている方へ撃つか（false ならカメラの向き。デバッグGUIから）*/
	void SetShotToPlayerForward(const bool isPlayerForward) { m_isShotToPlayerForward = isPlayerForward; }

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

	void isTorch();

	/**歩き・走りの足音を、ステートに合わせて鳴らす・止める*/
	void UpdateFootstepSound();

	/**残りの HP が 2 割になった瞬間に、知らせる音を鳴らす*/
	void UpdateLowHpSound();

	//魔法発射の向きの計算用の関数
	Vector3 CalcMagicDirection();

	//移動用の向き参照(ダッシュ回避にも使用)
	Vector3 GetCameraDirection(float stickX, float stickY);

	/**撃つステートを続ける残り時間*/
	float m_attackStateTimer = 0.0f;

	/**ダッシュの残り時間（0 より大きい間はダッシュ中）*/
	float m_dashTimer = 0.0f;

	/**次にダッシュできるまでの残り時間*/
	float m_dashCoolDownTimer = 0.0f;

	/**ダッシュする向き（始めたときのスティックの向き）*/
	Vector3 m_dashDirection;

	enum EnAnimationClip {		//アニメーション。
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
	AnimationClip animationClips[enAnimationClip_Num];		//アニメーションクリップ。

	//更新処理。
	void UpdateAction()override;

	/**手に持つたいまつを、手の骨に合わせる*/
	void UpdateAfterModel()override;

	/**死んだときの処理*/
	void Die()override;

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

	/**スタート画面でやること（たいまつ・炎の魔法）*/
	void UpdateStartScene();

	/**スタート画面で、炎の魔法を撃つ（ダメージなし。クールダウンはゲーム中の炎と同じ長さで、見せない）*/
	void ShotStartMagic();

	/**今の場面（Game から教えてもらう）*/
	EnScene m_scene = EnScene::Start;

	/**体を隠しているか*/
	bool m_isHideBody = false;

	/**魔法をプレイヤーの向いている方へ撃つか*/
	bool m_isShotToPlayerForward = false;

	/**スタート画面で魔法を撃ってから、手を照らしておく残り時間*/
	float m_handLightTimer = 0.0f;

	/**スタート画面の炎の、次に撃てるまでの残り時間（見せない。ゲーム中のクールダウンとは別）*/
	float m_startCoolDownTimer = 0.0f;

	/**スタート画面で、手が光で照らされているか（たいまつを付けている・魔法を撃った直後）。光がないときは腕を描かない*/
	bool IsHandLit()const;

	/**スタート画面（一人称）で見せる腕*/
	FirstPersonArms m_firstPersonArms;

};

