#pragma once
#include "Character.h"

class MagicManager;
class Map;
class Torch;


class Player :  public Character
{
public:
	Player();
	
	int playerState = 0;	//プレイヤーのステート(状態)を表す変数。

	void SetMap(Map* map) { m_map = map; }

	/**MagicManagerをいれるもの*/
	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	/**手に持つたいまつも描く*/
	void Render(RenderContext& rc)override;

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
	//回転回避の処理
	void Rolling();
	//魔法発射の処理関数
	void ShotMagic();

	void isTorch();

	//魔法発射の向きの計算用の関数
	Vector3 CalcMagicDirection();

	//移動用の向き参照(回転回避にも使用)
	Vector3 GetCameraDirection(float stickX, float stickY);

	/**撃つステートを続ける残り時間*/
	float m_attackStateTimer = 0.0f;

	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_Attack,
		enAnimationClip_Damage,
		enAnimationClip_Die,
		enAnimationClip_MoveAttack,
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

	bool m_isMagicListOpen = false;

	std::unique_ptr<Torch> m_torch = nullptr;

	/**たいまつを持つ左手の骨の番号*/
	int m_handBoneId = -1;

};

