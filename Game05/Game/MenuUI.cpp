#include "stdafx.h"
#include "MenuUI.h"

namespace
{
	/**後ろの板（画面の真ん中）*/
	static constexpr float BOARD_WIDTH = 1040.0f;
	static constexpr float BOARD_HEIGHT = 720.0f;

	/**「メニュー」の文字*/
	static constexpr float TITLE_WIDTH = 512.0f;
	static constexpr float TITLE_HEIGHT = 128.0f;
	static const Vector3 TITLE_POSITION = Vector3(0.0f, 250.0f, 0.0f);

	/**ボタンの説明（下）*/
	static constexpr float HINT_WIDTH = 1024.0f;
	static constexpr float HINT_HEIGHT = 64.0f;
	static const Vector3 HINT_POSITION = Vector3(0.0f, -290.0f, 0.0f);

	/**いちばん上の項目の高さと、項目どうしの間（上から BGM・SE・明るさ）*/
	static constexpr float ITEM_TOP_Y = 90.0f;
	static constexpr float ITEM_SPACE_Y = 130.0f;

	/**選んでいる項目の左の印（スタート画面と同じひし形）*/
	static constexpr float CURSOR_SIZE = 52.0f;
	static constexpr float CURSOR_X = -420.0f;

	/**項目の名前の絵（文字は絵の左に寄せてある）*/
	static constexpr float LABEL_WIDTH = 256.0f;
	static constexpr float LABEL_HEIGHT = 128.0f;
	static constexpr float LABEL_X = -250.0f;

	/**目盛りの絵の大きさと、いちばん左の目盛りの位置・目盛りどうしの間*/
	static constexpr float GAUGE_WIDTH = 64.0f;
	static constexpr float GAUGE_HEIGHT = 32.0f;
	static constexpr float GAUGE_LEFT_X = -110.0f;
	static constexpr float GAUGE_SPACE_X = 48.0f;

	/**数字の絵（文字は絵の右に寄せてある）*/
	static constexpr float NUMBER_WIDTH = 128.0f;
	static constexpr float NUMBER_HEIGHT = 64.0f;
	static constexpr float NUMBER_X = 384.0f;

	/**選んでいない項目の文字と数字の色（暗めの灰色）*/
	static const Vector4 UNSELECT_TEXT_COLOR = Vector4(0.53f, 0.51f, 0.48f, 1.0f);

	/**目盛りの中身の色。選んでいる項目はオレンジ、選んでいない項目は灰色*/
	static const Vector4 SELECT_GAUGE_COLOR = Vector4(1.0f, 0.77f, 0.43f, 1.0f);
	static const Vector4 UNSELECT_GAUGE_COLOR = Vector4(0.51f, 0.49f, 0.45f, 1.0f);

	/**左スティックをこれより倒したら、選ぶものや値を動かす（スタート画面と同じ）*/
	static constexpr float STICK_SELECT_VALUE = 0.5f;

	/**項目の名前の絵（EnSettingItem の順）*/
	static const char* LABEL_FILE_PATH[] =
	{
		"Assets/sprite/menuBgm.dds",
		"Assets/sprite/menuSe.dds",
		"Assets/sprite/menuBrightness.dds"
	};

	/**数字の絵（0 〜 10）*/
	static const char* NUMBER_FILE_PATH[] =
	{
		"Assets/sprite/menuNumber0.dds",
		"Assets/sprite/menuNumber1.dds",
		"Assets/sprite/menuNumber2.dds",
		"Assets/sprite/menuNumber3.dds",
		"Assets/sprite/menuNumber4.dds",
		"Assets/sprite/menuNumber5.dds",
		"Assets/sprite/menuNumber6.dds",
		"Assets/sprite/menuNumber7.dds",
		"Assets/sprite/menuNumber8.dds",
		"Assets/sprite/menuNumber9.dds",
		"Assets/sprite/menuNumber10.dds"
	};
}

bool MenuUI::Start()
{
	m_boardSprite.Init("Assets/sprite/menuBoard.dds", BOARD_WIDTH, BOARD_HEIGHT);
	m_boardSprite.Update();

	m_titleSprite.Init("Assets/sprite/menuTitle.dds", TITLE_WIDTH, TITLE_HEIGHT);
	m_titleSprite.SetPosition(TITLE_POSITION);
	m_titleSprite.Update();

	m_hintSprite.Init("Assets/sprite/menuHint.dds", HINT_WIDTH, HINT_HEIGHT);
	m_hintSprite.SetPosition(HINT_POSITION);
	m_hintSprite.Update();

	m_cursorSprite.Init("Assets/sprite/startCursor.dds", CURSOR_SIZE, CURSOR_SIZE);

	for (int item = 0; item < ITEM_COUNT; item++)
	{
		const float y = ITEM_TOP_Y - ITEM_SPACE_Y * item;

		m_labelSprites[item].Init(LABEL_FILE_PATH[item], LABEL_WIDTH, LABEL_HEIGHT);
		m_labelSprites[item].SetPosition(Vector3(LABEL_X, y, 0.0f));

		for (int i = 0; i < GAUGE_COUNT; i++)
		{
			const Vector3 gaugePosition = Vector3(GAUGE_LEFT_X + GAUGE_SPACE_X * i, y, 0.0f);

			m_gaugeFrameSprites[item][i].Init("Assets/sprite/menuGaugeFrame.dds", GAUGE_WIDTH, GAUGE_HEIGHT);
			m_gaugeFrameSprites[item][i].SetPosition(gaugePosition);
			m_gaugeFrameSprites[item][i].Update();

			m_gaugeFillSprites[item][i].Init("Assets/sprite/menuGaugeFill.dds", GAUGE_WIDTH, GAUGE_HEIGHT);
			m_gaugeFillSprites[item][i].SetPosition(gaugePosition);
		}

		for (int number = 0; number < NUMBER_COUNT; number++)
		{
			m_numberSprites[item][number].Init(NUMBER_FILE_PATH[number], NUMBER_WIDTH, NUMBER_HEIGHT);
			m_numberSprites[item][number].SetPosition(Vector3(NUMBER_X, y, 0.0f));
		}
	}

	UpdateLook();

	return true;
}

void MenuUI::Update()
{
	/**B で閉じる。消すのは開いた側*/
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		m_isClose = true;
		return;
	}

	UpdateSelect();
	UpdateValue();
}

void MenuUI::UpdateSelect()
{
	const float stickY = g_pad[0]->GetLStickYF();

	/**スティックをもどしたら、また動かせる*/
	if (fabsf(stickY) < STICK_SELECT_VALUE)
	{
		m_isStickTiltY = false;
		return;
	}

	/**倒したままの間は、1 回しか動かさない*/
	if (m_isStickTiltY)
	{
		return;
	}
	m_isStickTiltY = true;

	/**上に倒したら 1 つ上、下に倒したら 1 つ下。いちばん上と下で止まる*/
	if (stickY > 0.0f)
	{
		if (m_selectIndex > 0)
		{
			m_selectIndex--;
		}
	}
	else
	{
		if (m_selectIndex < ITEM_COUNT - 1)
		{
			m_selectIndex++;
		}
	}

	UpdateLook();
}

void MenuUI::UpdateValue()
{
	const float stickX = g_pad[0]->GetLStickXF();

	if (fabsf(stickX) < STICK_SELECT_VALUE)
	{
		m_isStickTiltX = false;
		return;
	}

	if (m_isStickTiltX)
	{
		return;
	}
	m_isStickTiltX = true;

	/**右に倒したら 1 つ上げる、左に倒したら 1 つ下げる*/
	const EnSettingItem item = static_cast<EnSettingItem>(m_selectIndex);
	if (stickX > 0.0f)
	{
		m_gameSetting->AddValue(item, 1);
	}
	else
	{
		m_gameSetting->AddValue(item, -1);
	}

	UpdateLook();
}

void MenuUI::UpdateLook()
{
	/**選んでいる項目の左に印を置く*/
	const float selectY = ITEM_TOP_Y - ITEM_SPACE_Y * m_selectIndex;
	m_cursorSprite.SetPosition(Vector3(CURSOR_X, selectY, 0.0f));
	m_cursorSprite.Update();

	for (int item = 0; item < ITEM_COUNT; item++)
	{
		/**選んでいる項目は白い文字とオレンジの目盛り、選んでいない項目は灰色*/
		Vector4 textColor = UNSELECT_TEXT_COLOR;
		Vector4 gaugeColor = UNSELECT_GAUGE_COLOR;
		if (item == m_selectIndex)
		{
			textColor = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
			gaugeColor = SELECT_GAUGE_COLOR;
		}

		m_labelSprites[item].SetMulColor(textColor);
		m_labelSprites[item].Update();

		for (int i = 0; i < GAUGE_COUNT; i++)
		{
			m_gaugeFillSprites[item][i].SetMulColor(gaugeColor);
			m_gaugeFillSprites[item][i].Update();
		}

		for (int number = 0; number < NUMBER_COUNT; number++)
		{
			m_numberSprites[item][number].SetMulColor(textColor);
			m_numberSprites[item][number].Update();
		}
	}
}

void MenuUI::Render(RenderContext& rc)
{
	m_boardSprite.Draw(rc);
	m_titleSprite.Draw(rc);
	m_hintSprite.Draw(rc);
	m_cursorSprite.Draw(rc);

	for (int item = 0; item < ITEM_COUNT; item++)
	{
		const int value = m_gameSetting->GetValue(static_cast<EnSettingItem>(item));

		m_labelSprites[item].Draw(rc);

		/**わくは全部、中身は値の数だけ（わくの上に重ねる）*/
		for (int i = 0; i < GAUGE_COUNT; i++)
		{
			m_gaugeFrameSprites[item][i].Draw(rc);
		}
		for (int i = 0; i < value; i++)
		{
			m_gaugeFillSprites[item][i].Draw(rc);
		}

		/**数字は今の値の絵だけ*/
		m_numberSprites[item][value].Draw(rc);
	}
}
