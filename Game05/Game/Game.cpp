#include "stdafx.h"
#include "Game.h"
#include "Map.h"
#include "Player.h"
#include "GameCamera.h"
#include "Magic.h"
#include "UIManager.h"
#include "MagicManager.h"
#include "Clear.h"
#include "DebugLoadTimePanel.h"

bool Game::Start()
{
	g_loadTimePanel.Begin("Game::Start");

	// ライトの調整
	// ダンジョン内なので暗めにしたい
	// TODO:トーンマップをいれるとモデルの色に合わせて明るくなってしまうのでOFF
	//		将来的には全体的に調整をいれてトーンマップ入れたい
	g_renderingEngine->DisableTonemap();
	g_sceneLight->SetAmbinet(Vector3(0.03f));
	g_sceneLight->SetDirectionLight(0, Vector3(0.0f, -1.0f, 0.0f), Vector3(0.03f));


	g_loadTimePanel.Begin("Map (constructor)");
	m_map = NewGO<Map>(0, "map");
	g_loadTimePanel.End("Map (constructor)");

	/**宝箱に魔法を渡すためにMAPを経由している*/
	m_map->SetMagicManager(&m_magicManager);

	g_loadTimePanel.Begin("  Player (constructor)");
	m_player = NewGO<Player>(0, "player");
	g_loadTimePanel.End("  Player (constructor)");

	/**敵を置くときに渡すため、Map に Player を渡す*/
	m_map->SetPlayer(m_player);

	/**プレイヤーが魔法を聞く*/
	m_player->SetMagicManager(&m_magicManager);

	m_player->SetMap(m_map);

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	m_gameCamera->SetMagicManager(&m_magicManager);

	/**ここのセッターは生成順の関係で残した*/
	m_uiManager = NewGO<UIManager>(0, "uiManager");
	m_uiManager->SetMagicManager(&m_magicManager);
	m_uiManager->SetPlayer(m_player);


	/**セッターゲッターの使い方のわかりやすい例
	次からの説明に使えるかも*/
	PressAUI* isPressA = m_uiManager->GetPressA();
	m_map->SetPressA(isPressA);

	/**宝箱を開けたときのログも、PRESS (A) と同じ道（Game → Map → 宝箱）で渡す*/
	m_map->SetItemLog(m_uiManager->GetItemLog());


	/**デバッグGUI：魔法を持つ・持たないを切り替えるパネル（中身は DebugMagicPanel）*/
	m_debugMagicPanel.Init(&m_magicManager);

	g_loadTimePanel.End("Game::Start");
	g_loadTimePanel.Begin("Other Starts (Player, Enemy...)");

	return true;
}

void Game::Update()
{
	g_loadTimePanel.End("Other Starts (Player, Enemy...)");
	g_loadTimePanel.End("Game load (all)");

	m_magicManager.CoolDownLimit();

	/**プレイヤーがゴールのマスに入ったかどうか*/
	if (m_map->IsGoalPosition(m_player->GetPosition()))
	{
		m_clear = NewGO<Clear>(0, "clear");
		DeleteGO(this);

		return;
	}
}

void Game::Render(RenderContext&rc)
{


}

Game::~Game() 
{
	/**飛んでいる魔法を消す*/
	const std::vector<AttackMagic*>& playerMagics = FindGOs<AttackMagic>("magic");
	for (int i = 0;i < playerMagics.size();i++) {
		DeleteGO(playerMagics[i]);
	}

	const std::vector<AttackMagic*>& enemyMagics = FindGOs<AttackMagic>("enemyMagic");
	for (int i = 0;i < enemyMagics.size();i++) {
		DeleteGO(enemyMagics[i]);
	}

	DeleteGO(m_map);
	DeleteGO(m_player);
	DeleteGO(m_gameCamera);
	DeleteGO(m_uiManager);
}
