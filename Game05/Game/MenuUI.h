#pragma once
#include "GameSetting.h"

/**
 * メニュー（BGM・効果音の音量と、画面の明るさを変える画面）
 * スタート画面とポーズ画面の両方から開く。開く側が NewGO で作って SetGameSetting で設定を渡し、
 * IsClose になったら開いた側が DeleteGO する
 * 値は GameSetting が持つので、メニューを消しても残る
 */
class MenuUI : public IGameObject
{
public:
	MenuUI() {}
	~MenuUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetGameSetting(GameSetting* gameSetting) { m_gameSetting = gameSetting; }

	/**B が押されて、閉じてほしいか*/
	bool IsClose()const { return m_isClose; }

private:

	/**左スティックの上下で、選んでいる項目を変える*/
	void UpdateSelect();

	/**左スティックの左右で、選んでいる項目の値を変える*/
	void UpdateValue();

	/**選んでいる項目と値に合わせて、印・色・目盛り・数字を変える*/
	void UpdateLook();

	/**項目の数（BGM・SE・明るさ）*/
	static constexpr int ITEM_COUNT = static_cast<int>(EnSettingItem::Max);

	/**目盛りの数（値の最大と同じ）*/
	static constexpr int GAUGE_COUNT = GameSetting::MAX_VALUE;

	/**数字の絵の数（0 〜 10）*/
	static constexpr int NUMBER_COUNT = GameSetting::MAX_VALUE + 1;

	GameSetting* m_gameSetting = nullptr;

	SpriteRender m_boardSprite;
	SpriteRender m_titleSprite;
	SpriteRender m_hintSprite;
	SpriteRender m_cursorSprite;

	/**項目の名前（BGM・SE・明るさ）*/
	SpriteRender m_labelSprites[ITEM_COUNT];

	/**目盛りのわく（いつも出す）と中身（値の数だけ出す）*/
	SpriteRender m_gaugeFrameSprites[ITEM_COUNT][GAUGE_COUNT];
	SpriteRender m_gaugeFillSprites[ITEM_COUNT][GAUGE_COUNT];

	/**値の数字。今の値の絵だけを出す*/
	SpriteRender m_numberSprites[ITEM_COUNT][NUMBER_COUNT];

	/**選んでいる項目の番号（0 = BGM、1 = SE、2 = 明るさ）*/
	int m_selectIndex = 0;

	/**左スティックを倒したままか（倒すたびに 1 つだけ動かすため）*/
	bool m_isStickTiltY = false;
	bool m_isStickTiltX = false;

	bool m_isClose = false;
};
