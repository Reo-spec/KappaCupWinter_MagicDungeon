#include "stdafx.h"
#include "StartScreenUI.h"
#include "SoundManager.h"

namespace
{
	/**ゲーム名（絵は 2048×512。画面ではこの大きさで出す）*/
	static constexpr float TITLE_WIDTH = 1280.0f;//TODO(仕様未定)
	static constexpr float TITLE_HEIGHT = 320.0f;//TODO(仕様未定)
	static const Vector3 TITLE_POSITION = Vector3(0.0f, 260.0f, 0.0f);//TODO(仕様未定)

	/**「Game Start」「Menu」の絵の大きさ*/
	static constexpr float SELECT_WIDTH = 512.0f;
	static constexpr float SELECT_HEIGHT = 128.0f;
	static const Vector3 GAME_START_POSITION = Vector3(0.0f, -40.0f, 0.0f);//TODO(仕様未定)
	static const Vector3 MENU_POSITION = Vector3(0.0f, -140.0f, 0.0f);//TODO(仕様未定)

	/**選んでいるものの左の印。絵の真ん中から、この長さだけ左に離す（文字の幅に合わせる）*/
	static constexpr float CURSOR_SIZE = 64.0f;
	static constexpr float GAME_START_CURSOR_X = 190.0f;
	static constexpr float MENU_CURSOR_X = 115.0f;

	/**選ぶ所の色（絵は白い字なので、この色を掛ける）。選んでいる方と印は金、選んでいない方は暗い灰色*/
	static const Vector4 SELECT_ON_COLOR = Vector4(1.0f, 0.78f, 0.35f, 1.0f);//TODO(仕様未定)
	static const Vector4 SELECT_OFF_COLOR = Vector4(0.42f, 0.4f, 0.38f, 0.8f);//TODO(仕様未定)

	/**ヒント（右下に小さく、薄く出す。絵の半分の大きさ）*/
	static constexpr float HINT_WIDTH = 512.0f;
	static constexpr float HINT_HEIGHT = 32.0f;
	/**文字の右はしが画面の右はしから 60 ぐらい内側に来る所（文字は絵のまん中にあり、半分の大きさで幅 約 204）*/
	static const Vector3 HINT_POSITION = Vector3(798.0f, -505.0f, 0.0f);//TODO(仕様未定)
	static constexpr float HINT_ALPHA = 0.5f;//TODO(仕様未定)

	/**左スティックをこれより倒したら、選ぶものを動かす*/
	static constexpr float STICK_SELECT_VALUE = 0.5f;
}

bool StartScreenUI::Start()
{
	m_titleSprite.Init("Assets/sprite/startTitle.dds", TITLE_WIDTH, TITLE_HEIGHT);
	m_titleSprite.SetPosition(TITLE_POSITION);
	m_titleSprite.Update();

	m_gameStartSprite.Init("Assets/sprite/startGameStart.dds", SELECT_WIDTH, SELECT_HEIGHT);
	m_gameStartSprite.SetPosition(GAME_START_POSITION);
	m_gameStartSprite.Update();

	m_menuSprite.Init("Assets/sprite/startMenu.dds", SELECT_WIDTH, SELECT_HEIGHT);
	m_menuSprite.SetPosition(MENU_POSITION);
	m_menuSprite.Update();

	m_cursorSprite.Init("Assets/sprite/startCursor.dds", CURSOR_SIZE, CURSOR_SIZE);
	m_cursorSprite.SetMulColor(SELECT_ON_COLOR);
	UpdateCursor();

	m_hintSprite.Init("Assets/sprite/startHint.dds", HINT_WIDTH, HINT_HEIGHT);
	m_hintSprite.SetPosition(HINT_POSITION);
	m_hintSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, HINT_ALPHA));
	m_hintSprite.Update();

	return true;
}

void StartScreenUI::Update()
{
	if (m_isMenuOpen)
	{
		return;
	}
	UpdateSelect();
}

void StartScreenUI::UpdateSelect()
{
	const float stickY = g_pad[0]->GetLStickYF();

	/**スティックをもどしたら、また動かせる*/
	if (fabsf(stickY) < STICK_SELECT_VALUE)
	{
		m_isStickTilt = false;
		return;
	}

	/**倒したままの間は、1 回しか動かさない*/
	if (m_isStickTilt)
	{
		return;
	}
	m_isStickTilt = true;

	EnStartSelect prevSelect = m_select;

	/**上に倒したら「ゲームスタート」、下に倒したら「メニュー」*/
	/**シーンを切り換えるだけで良くなっている　R*/
	if (stickY > 0.0f)
	{
		m_select = EnStartSelect::GameStart;
	}
	else
	{
		m_select = EnStartSelect::Menu;
	}

	/**選んでいるものが変わったときだけ鳴らす*/
	if (m_select != prevSelect)
	{
		m_soundManager->PlaySE(EnSound::MenuSelect);
	}

	UpdateCursor();
}

void StartScreenUI::UpdateCursor()
{
	Vector3 position = GAME_START_POSITION;
	float cursorX = GAME_START_CURSOR_X;
	m_gameStartSprite.SetMulColor(SELECT_ON_COLOR);
	m_menuSprite.SetMulColor(SELECT_OFF_COLOR);
	if (m_select == EnStartSelect::Menu)
	{
		position = MENU_POSITION;
		cursorX = MENU_CURSOR_X;
		m_gameStartSprite.SetMulColor(SELECT_OFF_COLOR);
		m_menuSprite.SetMulColor(SELECT_ON_COLOR);
	}

	m_cursorSprite.SetPosition(Vector3(position.x - cursorX, position.y, 0.0f));
	m_cursorSprite.Update();
}

void StartScreenUI::Render(RenderContext& rc)
{
	/**メニューを開いている間は、メニューの板と重ならないよう出さない*/
	if (m_isMenuOpen)
	{
		return;
	}
	m_titleSprite.Draw(rc);
	m_gameStartSprite.Draw(rc);
	m_menuSprite.Draw(rc);
	m_cursorSprite.Draw(rc);
	m_hintSprite.Draw(rc);
}
