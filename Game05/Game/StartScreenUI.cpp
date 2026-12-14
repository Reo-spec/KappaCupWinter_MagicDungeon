#include "stdafx.h"
#include "StartScreenUI.h"

namespace
{
	/**ゲーム名*/
	static constexpr float TITLE_WIDTH = 1024.0f;
	static constexpr float TITLE_HEIGHT = 256.0f;
	static const Vector3 TITLE_POSITION = Vector3(0.0f, 260.0f, 0.0f);//TODO(仕様未定)

	/**「ゲームスタート」「メニュー」の絵の大きさ*/
	static constexpr float SELECT_WIDTH = 512.0f;
	static constexpr float SELECT_HEIGHT = 128.0f;
	static const Vector3 GAME_START_POSITION = Vector3(0.0f, 20.0f, 0.0f);//TODO(仕様未定)
	static const Vector3 MENU_POSITION = Vector3(0.0f, -80.0f, 0.0f);//TODO(仕様未定)

	/**選んでいるものの左右の印。絵の真ん中から、この長さだけ左右に離す（文字の幅に合わせる）*/
	static constexpr float CURSOR_SIZE = 64.0f;
	static constexpr float GAME_START_CURSOR_X = 235.0f;
	static constexpr float MENU_CURSOR_X = 150.0f;

	/**ヒント（薄く出す）*/
	static constexpr float HINT_WIDTH = 1024.0f;
	static constexpr float HINT_HEIGHT = 64.0f;
	static const Vector3 HINT_POSITION = Vector3(0.0f, -480.0f, 0.0f);//TODO(仕様未定)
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

	m_cursorLeftSprite.Init("Assets/sprite/startCursor.dds", CURSOR_SIZE, CURSOR_SIZE);
	m_cursorRightSprite.Init("Assets/sprite/startCursor.dds", CURSOR_SIZE, CURSOR_SIZE);
	UpdateCursor();

	m_hintSprite.Init("Assets/sprite/startHint.dds", HINT_WIDTH, HINT_HEIGHT);
	m_hintSprite.SetPosition(HINT_POSITION);
	m_hintSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, HINT_ALPHA));
	m_hintSprite.Update();

	return true;
}

void StartScreenUI::Update()
{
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

	/**上に倒したら「ゲームスタート」、下に倒したら「メニュー」*/
	if (stickY > 0.0f)
	{
		m_select = EnStartSelect::GameStart;
	}
	else
	{
		m_select = EnStartSelect::Menu;
	}

	UpdateCursor();
}

void StartScreenUI::UpdateCursor()
{
	Vector3 position = GAME_START_POSITION;
	float cursorX = GAME_START_CURSOR_X;
	if (m_select == EnStartSelect::Menu)
	{
		position = MENU_POSITION;
		cursorX = MENU_CURSOR_X;
	}

	m_cursorLeftSprite.SetPosition(Vector3(position.x - cursorX, position.y, 0.0f));
	m_cursorLeftSprite.Update();
	m_cursorRightSprite.SetPosition(Vector3(position.x + cursorX, position.y, 0.0f));
	m_cursorRightSprite.Update();
}

void StartScreenUI::Render(RenderContext& rc)
{
	m_titleSprite.Draw(rc);
	m_gameStartSprite.Draw(rc);
	m_menuSprite.Draw(rc);
	m_cursorLeftSprite.Draw(rc);
	m_cursorRightSprite.Draw(rc);
	m_hintSprite.Draw(rc);
}
