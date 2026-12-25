#include "stdafx.h"
#include "PauseUI.h"
#include "SoundManager.h"

namespace
{
	/**後ろを暗くする幕（画面いっぱい。UI もいっしょに暗くする）*/
	static constexpr float SHADE_WIDTH = 1920.0f;
	static constexpr float SHADE_HEIGHT = 1080.0f;
	static constexpr float SHADE_ALPHA = 0.6f;//TODO(仕様未定)

	/**後ろの板（メニューの板の絵を使い回す）*/
	static constexpr float BOARD_WIDTH = 720.0f;
	static constexpr float BOARD_HEIGHT = 440.0f;

	/**「ポーズ」の文字*/
	static constexpr float TITLE_WIDTH = 512.0f;
	static constexpr float TITLE_HEIGHT = 128.0f;
	static const Vector3 TITLE_POSITION = Vector3(0.0f, 130.0f, 0.0f);

	/**「メニュー」「タイトルに戻る」の絵の大きさと位置*/
	static constexpr float SELECT_WIDTH = 512.0f;
	static constexpr float SELECT_HEIGHT = 128.0f;
	static const Vector3 MENU_POSITION = Vector3(0.0f, 0.0f, 0.0f);
	static const Vector3 BACK_TITLE_POSITION = Vector3(0.0f, -110.0f, 0.0f);

	/**選んでいるものの左の印。絵の真ん中から、この長さだけ左に離す（文字の幅に合わせる）*/
	static constexpr float CURSOR_SIZE = 52.0f;
	static constexpr float MENU_CURSOR_X = 140.0f;
	static constexpr float BACK_TITLE_CURSOR_X = 215.0f;

	/**選んでいない方の文字の色（メニューと同じ暗めの灰色）*/
	static const Vector4 UNSELECT_TEXT_COLOR = Vector4(0.53f, 0.51f, 0.48f, 1.0f);

	/**左スティックをこれより倒したら、選ぶものを動かす（スタート画面と同じ）*/
	static constexpr float STICK_SELECT_VALUE = 0.5f;
}

bool PauseUI::Start()
{
	m_shadeSprite.Init("Assets/sprite/resultShade.dds", SHADE_WIDTH, SHADE_HEIGHT);
	m_shadeSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, SHADE_ALPHA));
	m_shadeSprite.Update();

	m_boardSprite.Init("Assets/sprite/menuBoard.dds", BOARD_WIDTH, BOARD_HEIGHT);
	m_boardSprite.Update();

	m_titleSprite.Init("Assets/sprite/pauseTitle.dds", TITLE_WIDTH, TITLE_HEIGHT);
	m_titleSprite.SetPosition(TITLE_POSITION);
	m_titleSprite.Update();

	m_menuSprite.Init("Assets/sprite/pauseMenu.dds", SELECT_WIDTH, SELECT_HEIGHT);
	m_menuSprite.SetPosition(MENU_POSITION);

	m_backTitleSprite.Init("Assets/sprite/pauseBackTitle.dds", SELECT_WIDTH, SELECT_HEIGHT);
	m_backTitleSprite.SetPosition(BACK_TITLE_POSITION);

	m_cursorSprite.Init("Assets/sprite/startCursor.dds", CURSOR_SIZE, CURSOR_SIZE);

	UpdateCursor();

	return true;
}

void PauseUI::Update()
{
	if (m_isMenuOpen)
	{
		return;
	}
	UpdateSelect();
}

void PauseUI::UpdateSelect()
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

	EnPauseSelect prevSelect = m_select;

	/**上に倒したら「メニュー」、下に倒したら「タイトルに戻る」*/
	if (stickY > 0.0f)
	{
		m_select = EnPauseSelect::Menu;
	}
	else
	{
		m_select = EnPauseSelect::BackTitle;
	}

	/**選んでいるものが変わったときだけ鳴らす*/
	if (m_select != prevSelect)
	{
		m_soundManager->PlaySE(EnSound::MenuSelect);
	}

	UpdateCursor();
}

void PauseUI::UpdateCursor()
{
	Vector3 position = MENU_POSITION;
	float cursorX = MENU_CURSOR_X;
	m_menuSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	m_backTitleSprite.SetMulColor(UNSELECT_TEXT_COLOR);
	if (m_select == EnPauseSelect::BackTitle)
	{
		position = BACK_TITLE_POSITION;
		cursorX = BACK_TITLE_CURSOR_X;
		m_menuSprite.SetMulColor(UNSELECT_TEXT_COLOR);
		m_backTitleSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	}
	m_menuSprite.Update();
	m_backTitleSprite.Update();

	m_cursorSprite.SetPosition(Vector3(position.x - cursorX, position.y, 0.0f));
	m_cursorSprite.Update();
}

void PauseUI::Render(RenderContext& rc)
{
	/**幕はメニューを開いている間も出す（後ろのゲームを暗いままにする）*/
	m_shadeSprite.Draw(rc);

	if (m_isMenuOpen)
	{
		return;
	}
	m_boardSprite.Draw(rc);
	m_titleSprite.Draw(rc);
	m_menuSprite.Draw(rc);
	m_backTitleSprite.Draw(rc);
	m_cursorSprite.Draw(rc);
}
