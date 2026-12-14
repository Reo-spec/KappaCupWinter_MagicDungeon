#pragma once

#include "Level3DRender/LevelRender.h"
/**本体を持たせるため前方宣言では足りない*/
#include "MagicManager.h"
/**デバッグGUIのパネル（本体を持つので前方宣言では足りない）*/
#include "DebugMagicPanel.h"
#include "DebugArmsPanel.h"
#include "SceneType.h"

class Player;
class Map;
class GameCamera;
class Clear;
class UIManager;
class StartScreenUI;

class Game : public IGameObject
{
public:
	Game() {}
	~Game();
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

private:

	/**場面を変えて、みんなに伝える*/
	void ChangeScene(const EnScene scene);

	/**今の場面*/
	EnScene m_scene = EnScene::Start;

	/**スタート画面の絵（ゲーム名・選ぶ所・ヒント）。カメラが引き始めたら消す*/
	StartScreenUI* m_startScreenUI = nullptr;

	Vector3 m_pos;
	Map* m_map=nullptr;
	Player* m_player=nullptr;
	GameCamera* m_gameCamera=nullptr;

	MagicManager m_magicManager;

	Clear* m_clear = nullptr;

	UIManager* m_uiManager = nullptr;
	/**デバッグGUIの魔法のパネル（F1 → メニューの Game → Magic で開く）*/
	DebugMagicPanel m_debugMagicPanel;
	/**デバッグGUIの一人称の腕のパネル（F1 → メニューの Game → FirstPersonArms で開く）*/
	DebugArmsPanel m_debugArmsPanel;
};

