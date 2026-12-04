#pragma once
//ばねカメラを採用
#include "camera/SpringCamera.h"

class Player;
class MagicManager;

class GameCamera : public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	bool Start() override;
	void Update() override;

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }
private:
	Player* m_player;	//プレイヤー。
	Vector3 m_toCameraPos = { 0.0f, 0.0f, 0.0f };	//注視点から視点に向かうベクトル。
	SpringCamera m_springCamera;	//ばねカメラ。
	
	/**前のフレームの注視点*/
	Vector3 m_oldTarget;

	MagicManager* m_magicManager = nullptr;
};

