#include "stdafx.h"
#include "Game.h"
#include "Map.h"
#include "Player.h"
#include "GameCamera.h"
#include "Magic.h"
#include "MagicSelectUI.h"
#include "HpBarUI.h"
#include "MagicListUI.h"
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

	m_msUI = NewGO<MagicSelectUI>(0, "magicSelectUI");

	m_msUI->SetMagicManager(&m_magicManager);

	/**HPばーを呼び出す*/
	m_hpBarUI = NewGO<HpBarUI>(0, "hpBarUI");
	m_hpBarUI->SetPlayer(m_player);

	m_magicListUI = NewGO<MagicListUI>(0, "magicListUI");
	m_magicListUI->SetMagicManager(&m_magicManager);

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
	DeleteGO(m_msUI);
	DeleteGO(m_hpBarUI);
}
