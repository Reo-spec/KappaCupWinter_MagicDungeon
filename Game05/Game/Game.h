#pragma once

#include "Level3DRender/LevelRender.h"
/**本体を持たせるため前方宣言では足りない*/
#include "MagicManager.h"
/**デバッグGUIのパネル（本体を持つので前方宣言では足りない）*/
#include "DebugMagicPanel.h"

class Player;
class Map;
class GameCamera;
class Clear;
class UIManager;

class Game : public IGameObject
{
public:
	Game() {}
	~Game();
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

private:
	
	Vector3 m_pos;
	Map* m_map=nullptr;
	Player* m_player=nullptr;
	GameCamera* m_gameCamera=nullptr;

	MagicManager m_magicManager;

	Clear* m_clear = nullptr;

	UIManager* m_uiManager = nullptr;
	/**デバッグGUIの魔法のパネル（F1 → メニューの Game → Magic で開く）*/
	DebugMagicPanel m_debugMagicPanel;
};

