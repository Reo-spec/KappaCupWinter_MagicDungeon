#pragma once

class SoundManager;

/**
 * ポーズ画面の絵（後ろを暗くする幕・板・「ポーズ」・「メニュー／タイトルに戻る」・印）
 * Game がポーズになったときに作り、閉じたら Game が消す
 * 選んで A を押したあとのこと（メニューを開く・タイトルに戻る）は Game がする（スタート画面と同じ形）
 */
class PauseUI : public IGameObject
{
public:
	PauseUI() {}
	~PauseUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**「メニュー」を選んでいるか（違えば「タイトルに戻る」）*/
	bool IsSelectMenu()const { return m_select == EnPauseSelect::Menu; }

	/**選ぶ所を動かしたときの音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**メニューを開いているか（Game から）。開いている間は、選ぶ所を動かさず、幕だけ出す*/
	void SetMenuOpen(const bool isMenuOpen) { m_isMenuOpen = isMenuOpen; }

private:

	/**選べるもの*/
	enum class EnPauseSelect : uint8_t
	{
		Menu,
		BackTitle,
	};

	/**左スティックの上下で、選んでいるものを変える*/
	void UpdateSelect();

	/**選んでいるものの左に印を置き、選んでいる方を白、選んでいない方を灰色にする*/
	void UpdateCursor();

	SpriteRender m_shadeSprite;
	SpriteRender m_boardSprite;
	SpriteRender m_titleSprite;
	SpriteRender m_menuSprite;
	SpriteRender m_backTitleSprite;
	SpriteRender m_cursorSprite;

	EnPauseSelect m_select = EnPauseSelect::Menu;

	/**左スティックを倒したままか（倒すたびに 1 つだけ動かすため）*/
	bool m_isStickTilt = false;

	/**メニューを開いているか*/
	bool m_isMenuOpen = false;

	SoundManager* m_soundManager = nullptr;
};
