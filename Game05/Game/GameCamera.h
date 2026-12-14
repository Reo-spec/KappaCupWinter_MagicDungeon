#pragma once
//ばねカメラを採用
#include "camera/SpringCamera.h"
#include "SceneType.h"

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

	void SetScene(const EnScene scene) { m_scene = scene; }

	/**カメラがどこまで引いたか（0 = 一人称、1 = 三人称）*/
	float GetCameraChangeRate()const;

	/**カメラが引き終わったか*/
	bool IsCameraChangeEnd()const;

private:

	/**スタート画面：魔法使いの目の高さから、正面を見る*/
	void UpdateFirstPerson();

	/**一人称から三人称へ、カメラを引く*/
	void UpdateCameraChange();

	/**一人称のときの視点と注視点を計算する*/
	void CalcFirstPerson(Vector3& position, Vector3& target)const;

	/**今の場面（Game から教えてもらう）*/
	EnScene m_scene = EnScene::Start;

	/**カメラを引き始めてからの時間*/
	float m_cameraChangeTimer = 0.0f;

	Player* m_player;	//プレイヤー。
	Vector3 m_toCameraPos = { 0.0f, 0.0f, 0.0f };	//注視点から視点に向かうベクトル。
	SpringCamera m_springCamera;	//ばねカメラ。
	
	/**前のフレームの注視点*/
	Vector3 m_oldTarget;

	MagicManager* m_magicManager = nullptr;
};

