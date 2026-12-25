#pragma once

/**メニューで変えられるもの*/
enum class EnSettingItem : uint8_t
{
	Bgm,		/**BGM の音量*/
	Se,			/**効果音の音量*/
	Brightness,	/**画面の明るさ*/
	Max,
};

/**
 * メニューで変える設定（BGM・効果音の音量と、画面の明るさ）を持つ係
 * IGameObject ではない。Game がメンバ変数で本体を持ち、メニュー（MenuUI）にポインタを渡す（PlayRecord と同じ形）
 * もう一度遊ぶときは、新しい Game にコピーを渡す（ゲームを閉じるまで残すため）
 */
class GameSetting
{
public:
	GameSetting();

	/**値の段階（0 〜 10）*/
	static constexpr int MIN_VALUE = 0;
	static constexpr int MAX_VALUE = 10;

	/**明るさの、ありのままの値。これより小さいと暗く、大きいと明るくなる*/
	static constexpr int DEFAULT_BRIGHTNESS = 4;

	int GetValue(const EnSettingItem item)const { return m_values[static_cast<int>(item)]; }

	/**値を足す（メニューの左右の入力で、-1 か 1 を渡す）。0 〜 10 からはみ出さない*/
	void AddValue(const EnSettingItem item, const int add);

private:

	/**種類ごとの値*/
	int m_values[static_cast<int>(EnSettingItem::Max)];
};
