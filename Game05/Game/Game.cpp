#include "stdafx.h"
#include "Game.h"
#include "Map.h"
#include "Player.h"
#include "GameCamera.h"
#include "Magic.h"
#include "UIManager.h"
#include "MagicManager.h"
#include "DebugLoadTimePanel.h"
#include "StartScreenUI.h"
#include "ResultUI.h"

namespace
{
	/**カメラが引いている間、ここまで引いたら魔法使いの体を見せる（0 = 引き始め、1 = 引き終わり）*/
	static constexpr float SHOW_BODY_CAMERA_RATE = 0.5f;//TODO(仕様未定)
}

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

	/**魔法のエフェクトを読み込む。Game は main.cpp で 1 フレーム目より前に作られるので、
	コンストラクタ（MagicManager の）ではなく、フレームの中で呼ばれる Start で読む*/
	m_magicManager.ResistEffects();

	/**音のファイルを読み込む（MagicManager のエフェクトと同じく Start で読む）*/
	m_soundManager.ResistSounds();

	/**スタート画面からダンジョンまで、同じ曲を続けて鳴らす*/
	m_soundManager.PlayDungeonBGM();

	g_loadTimePanel.Begin("Map (constructor)");
	m_map = NewGO<Map>(0, "map");
	g_loadTimePanel.End("Map (constructor)");

	/**宝箱に魔法を渡すためにMAPを経由している*/
	m_map->SetMagicManager(&m_magicManager);

	/**敵と宝箱に音の係を渡すため、Map を経由する*/
	m_map->SetSoundManager(&m_soundManager);

	g_loadTimePanel.Begin("  Player (constructor)");
	m_player = NewGO<Player>(0, "player");
	g_loadTimePanel.End("  Player (constructor)");

	/**敵を置くときに渡すため、Map に Player を渡す*/
	m_map->SetPlayer(m_player);

	/**プレイヤーが魔法を聞く*/
	m_player->SetMagicManager(&m_magicManager);

	m_player->SetSoundManager(&m_soundManager);

	m_player->SetMap(m_map);

	/**遊んだ記録を配る。Player は死んだ回数、Map は敵に渡して倒した数を足してもらう*/
	m_player->SetPlayRecord(&m_playRecord);
	m_map->SetPlayRecord(&m_playRecord);

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	m_gameCamera->SetMagicManager(&m_magicManager);

	/**ここのセッターは生成順の関係で残した*/
	m_uiManager = NewGO<UIManager>(0, "uiManager");
	m_uiManager->SetMagicManager(&m_magicManager);
	m_uiManager->SetPlayer(m_player);
	m_uiManager->SetSoundManager(&m_soundManager);


	/**セッターゲッターの使い方のわかりやすい例
	次からの説明に使えるかも*/
	PressAUI* isPressA = m_uiManager->GetPressA();
	m_map->SetPressA(isPressA);

	/**宝箱を開けたときのログも、PRESS (A) と同じ道（Game → Map → 宝箱）で渡す*/
	m_map->SetItemLog(m_uiManager->GetItemLog());

	/**敵を倒したごほうびの係に、倒した数・クールダウン・ログ・「ふわっ」を渡す*/
	m_killReward.SetPlayRecord(&m_playRecord);
	m_killReward.SetMagicManager(&m_magicManager);
	m_killReward.SetItemLog(m_uiManager->GetItemLog());
	m_killReward.SetRewardGlow(m_uiManager->GetRewardGlow());
	m_killReward.SetSoundManager(&m_soundManager);


	/**デバッグGUI：魔法を持つ・持たないを切り替えるパネル（中身は DebugMagicPanel）*/
	m_debugMagicPanel.Init(&m_magicManager);

	/**デバッグGUI：一人称の腕の位置・向き・大きさを変えるパネル（中身は DebugArmsPanel）*/
	m_debugArmsPanel.Init(m_player->GetFirstPersonArms());

	/**デバッグGUI：クリア画面の確認用パネル（中身は DebugClearPanel）*/
	m_debugClearPanel.Init(&m_playRecord, this);

	/**デバッグGUI：敵を止める・魔法の向きを変えるパネル（中身は DebugPlayTestPanel）*/
	m_debugPlayTestPanel.Init(m_map, m_player);

	/**スタート画面の絵（ゲーム名・選ぶ所・ヒント）*/
	m_startScreenUI = NewGO<StartScreenUI>(0, "startScreenUI");
	m_startScreenUI->SetSoundManager(&m_soundManager);

	/**一人称の間は、魔法使いの体を隠す*/
	m_player->SetHideBody(true);

	/**最初はスタート画面。作ったみんなに伝える*/
	ChangeScene(EnScene::Start);

	g_loadTimePanel.End("Game::Start");
	g_loadTimePanel.Begin("Other Starts (Player, Enemy...)");

	return true;
}

void Game::Update()
{
	g_loadTimePanel.End("Other Starts (Player, Enemy...)");
	g_loadTimePanel.End("Game load (all)");

	/**前の Game のクリア画面は、ロードが終わったので消す*/
	if (m_prevResultUI != nullptr)
	{
		DeleteGO(m_prevResultUI);
		m_prevResultUI = nullptr;
	}

	/**敵の音を遠いほど小さくするため、聞く人（プレイヤー）の位置を教える*/
	m_soundManager.SetListenerPosition(m_player->GetPosition());

	/**BGM の音量を入れかえる（クリア画面の曲に変えるときも、ここで進める）*/
	m_soundManager.UpdateBGM();

	if (m_scene == EnScene::Clear)
	{
		/**クリア画面で全部出たあと A が押されたら、もう一度ロードする*/
		if (m_resultUI->IsGoNext())
		{
			ReloadGame();
		}
		return;
	}

	if (m_scene == EnScene::Start)
	{
		/**「ゲームスタート」を選んで A を押したら、カメラを引く。「メニュー」は今は何もしない*/
		if (g_pad[0]->IsTrigger(enButtonA) && m_startScreenUI->IsSelectGameStart())
		{
			m_soundManager.PlaySE(EnSound::MenuPressA);
			ChangeScene(EnScene::CameraChange);
		}
		return;
	}

	if (m_scene == EnScene::CameraChange)
	{
		/**引いている途中で、魔法使いの体を見せる*/
		if (m_gameCamera->GetCameraChangeRate() >= SHOW_BODY_CAMERA_RATE)
		{
			m_player->SetHideBody(false);
		}

		/**カメラが引き終わったらゲームにする*/
		if (m_gameCamera->IsCameraChangeEnd())
		{
			ChangeScene(EnScene::Play);
		}
		return;
	}

	m_magicManager.CoolDownLimit();

	/**敵に追いかけられていたら、BGM を速い曲にする*/
	m_soundManager.SetEnemyFound(m_map->IsEnemyChasing());

	/**倒した数が 5 体ふえていたら、ごほうびを出す*/
	m_killReward.Update();

	/**タイムを進める（ゲームの場面の間だけ。ポーズ画面ができたら、ポーズ中は進めない）*/
	m_playRecord.AddPlayTime(g_gameTime->GetFrameDeltaTime());

	/**プレイヤーがゴールのマスに入ったら、クリア画面にする*/
	if (m_map->IsGoalPosition(m_player->GetPosition()))
	{
		ChangeScene(EnScene::Clear);
		return;
	}
}

void Game::GoToClear()
{
	if (m_scene != EnScene::Play)
	{
		return;
	}
	ChangeScene(EnScene::Clear);
}

void Game::ReloadGame()
{
	/**ロードの間は画面が止まるので、「NOW LOADING」を出しておく*/
	m_resultUI->ShowLoading();

	/**もう一度スタート画面から（迷路をロードし直す）*/
	g_loadTimePanel.Begin("Game load (all)");
	Game* nextGame = NewGO<Game>(0, "game");

	/**クリア画面は新しい Game にあずける。この Game が消えても残り、ロードが終わったら新しい Game が消す*/
	nextGame->SetPrevResultUI(m_resultUI);
	m_resultUI = nullptr;

	DeleteGO(this);
}

void Game::Render(RenderContext&rc)
{


}

void Game::ChangeScene(const EnScene scene)
{
	m_scene = scene;

	m_player->SetScene(scene);
	m_gameCamera->SetScene(scene);
	m_map->SetScene(scene);
	m_uiManager->SetScene(scene);

	/**ゲーム名などの絵は、カメラが引き始めたら消すだけ*/
	if (scene == EnScene::CameraChange && m_startScreenUI != nullptr)
	{
		DeleteGO(m_startScreenUI);
		m_startScreenUI = nullptr;
	}

	/**クリア画面の絵を作り、遊んだ記録のコピーを渡す*/
	if (scene == EnScene::Clear)
	{
		/**手に入れた魔法の種類を数えて、記録に入れる（収集率に使う）*/
		int collectedMagicCount = 0;
		for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
		{
			if (m_magicManager.CountMagic(static_cast<EnMagicType>(i)) > 0)
			{
				collectedMagicCount++;
			}
		}
		m_playRecord.SetCollectedMagicCount(collectedMagicCount);

		m_resultUI = NewGO<ResultUI>(0, "resultUI");
		m_resultUI->SetPlayRecord(m_playRecord);

		/**ダンジョンの曲をフェードアウトして、クリアの曲にする*/
		m_soundManager.PlayClearBGM();
	}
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

	if (m_startScreenUI != nullptr)
	{
		DeleteGO(m_startScreenUI);
	}

	/**新しい Game にあずけたときは nullptr になっているので、ここでは消えない*/
	if (m_resultUI != nullptr)
	{
		DeleteGO(m_resultUI);
	}

	if (m_prevResultUI != nullptr)
	{
		DeleteGO(m_prevResultUI);
	}
}
