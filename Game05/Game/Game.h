#pragma once

#include "Level3DRender/LevelRender.h"
/**本体を持たせるため前方宣言では足りない*/
#include "MagicManager.h"
/**デバッグGUIのパネル（本体を持つので前方宣言では足りない）*/
#include "DebugMagicPanel.h"
#include "DebugArmsPanel.h"
#include "DebugClearPanel.h"
#include "DebugPlayTestPanel.h"
#include "SceneType.h"
/**本体を持たせるため前方宣言では足りない*/
#include "PlayRecord.h"
/**本体を持たせるため前方宣言では足りない*/
#include "KillReward.h"
/**本体を持たせるため前方宣言では足りない*/
#include "SoundManager.h"

class Player;
class Map;
class GameCamera;
class UIManager;
class StartScreenUI;
class ResultUI;

class Game : public IGameObject
{
public:
	Game() {}
	~Game();
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**前の Game のクリア画面を受け取る（ロードが終わるまで出しておき、終わったら消す）*/
	void SetPrevResultUI(ResultUI* resultUI) { m_prevResultUI = resultUI; }

	/**ゴールに着いたときと同じように、クリア画面にする（デバッグGUIのボタンから呼ぶ）*/
	void GoToClear();

private:

	/**クリア画面で A が押されたら、新しい Game を作ってもう一度ロードする*/
	void ReloadGame();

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

	/**音の係。Map（→ 敵・宝箱）・Player・UIManager・スタート画面に配る*/
	SoundManager m_soundManager;

	/**遊んだ記録（タイム・倒した数・死んだ回数）。Player と Map（→ 敵）にポインタを配る*/
	PlayRecord m_playRecord;

	/**敵を倒したごほうびの係（5 体ごとに魔法のクールダウンを縮める）*/
	KillReward m_killReward;

	/**クリア画面の絵。Clear の場面になったら作る*/
	ResultUI* m_resultUI = nullptr;

	/**前の Game から受け取ったクリア画面の絵。ロードが終わったら消す*/
	ResultUI* m_prevResultUI = nullptr;

	UIManager* m_uiManager = nullptr;
	/**デバッグGUIの魔法のパネル（F1 → メニューの Game → Magic で開く）*/
	DebugMagicPanel m_debugMagicPanel;
	/**デバッグGUIの一人称の腕のパネル（F1 → メニューの Game → FirstPersonArms で開く）*/
	DebugArmsPanel m_debugArmsPanel;
	/**デバッグGUIのクリア画面のパネル（F1 → メニューの Game → Clear で開く）*/
	DebugClearPanel m_debugClearPanel;
	/**デバッグGUIの遊んで確かめるパネル（F1 → メニューの Game → PlayTest で開く）*/
	DebugPlayTestPanel m_debugPlayTestPanel;
};

