#pragma once

class SoundManager;

/**
 * スタート画面の絵（ゲーム名・「ゲームスタート／メニュー」・選んでいる方の印・ヒント）
 * Game が作り、カメラが引き始めたら Game が消す
 * 手は 3D の腕（FirstPersonArms。Player が持つ）
 */
class StartScreenUI : public IGameObject
{
public:
	StartScreenUI() {}
	~StartScreenUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**「ゲームスタート」を選んでいるか*/
	bool IsSelectGameStart()const { return m_select == EnStartSelect::GameStart; }

	/**選ぶ所を動かしたときの音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**メニューを開いているか（Game から）。開いている間は、選ぶ所を動かさず、絵も出さない*/
	void SetMenuOpen(const bool isMenuOpen) { m_isMenuOpen = isMenuOpen; }

private:

	/**選べるもの*/
	enum class EnStartSelect : uint8_t
	{
		GameStart,
		Menu,
	};

	/**左スティックの上下で、選んでいるものを変える*/
	void UpdateSelect();

	/**選んでいるものの左に印を置き、選んでいる方を金、選んでいない方を灰色にする*/
	void UpdateCursor();

	SpriteRender m_titleSprite;
	SpriteRender m_gameStartSprite;
	SpriteRender m_menuSprite;
	SpriteRender m_cursorSprite;
	SpriteRender m_hintSprite;

	EnStartSelect m_select = EnStartSelect::GameStart;

	/**左スティックを倒したままか（倒すたびに 1 つだけ動かすため）*/
	bool m_isStickTilt = false;

	/**メニューを開いているか*/
	bool m_isMenuOpen = false;

	SoundManager* m_soundManager = nullptr;
};
