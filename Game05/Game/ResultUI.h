#pragma once
#include "PlayRecord.h"

/**
 * クリア画面（リザルト）の絵
 * Game が Clear の場面になったときに作り、遊んだ記録のコピーを渡す
 * 見出し → タイム → 倒した数 → 死んだ回数 → 魔法の収集率 → ランクのハンコ、の順に出す。途中で A を押したら残りを一気に出す
 * 全部出たあと A を押したら IsGoNext が true になり、Game がもう一度ロードする
 * ロードの間も残しておき、新しい Game がロードし終わったら消す
 */
class ResultUI : public IGameObject
{
public:
	ResultUI() {}
	~ResultUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**遊んだ記録のコピーを受け取る（NewGO のすぐあとに呼ぶ。Start で数字の絵を決めるため）*/
	void SetPlayRecord(const PlayRecord& playRecord) { m_playRecord = playRecord; }

	/**全部出たあと、A が押されたか（Game がもう一度ロードする合図）*/
	bool IsGoNext()const { return m_isGoNext; }

	/**ロードが始まる。「NOW LOADING」を出し、入力を受けなくする*/
	void ShowLoading() { m_isLoading = true; }

private:

	/**今どこまで出したか（上から出す順）*/
	enum class EnResultStep : uint8_t
	{
		Title,		/**見出しだけ*/
		Time,		/**タイムまで*/
		Defeat,		/**倒した数まで*/
		Death,		/**死んだ回数まで*/
		Collect,	/**魔法の収集率まで*/
		Rank,		/**ハンコを押している*/
		End,		/**全部出た。PRESS (A) を出す*/
	};

	/**次の項目を出す*/
	void GoNextStep();

	/**残りを一気に出す*/
	void ShowAll();

	/**ハンコを押す動き（大きく薄い所から、元の大きさまで縮みながら濃くなる）*/
	void UpdateStamp();

	/**タイムの数字の絵を、けたごとに決める（Start で 1 回だけ）*/
	void InitTimeDigits();

	/**倒した数・死んだ回数の数字の絵を、けたごとに決める（Start で 1 回だけ）。何けたかを返す*/
	int InitCountDigits(SpriteRender* digits, const int count, const float y);

	/**魔法の収集率の数字と「%」の絵を決める（Start で 1 回だけ）*/
	void InitCollectDigits();

	/**今のステップより前（同じも含む）か*/
	bool IsShown(const EnResultStep step)const;

	PlayRecord m_playRecord;

	EnResultStep m_step = EnResultStep::Title;

	/**今のステップになってからの時間*/
	float m_stepTimer = 0.0f;

	bool m_isGoNext = false;
	bool m_isLoading = false;

	/**ダンジョンを暗くする黒い絵（画面いっぱい）*/
	SpriteRender m_shadeSprite;
	SpriteRender m_titleSprite;
	SpriteRender m_timeSprite;
	SpriteRender m_defeatSprite;
	SpriteRender m_deathSprite;
	SpriteRender m_collectSprite;
	SpriteRender m_rankSprite;
	SpriteRender m_pressASprite;
	SpriteRender m_loadingSprite;

	/**タイムの数字（時・:・分 2 けた・:・秒 2 けた）*/
	static constexpr int TIME_CHAR_COUNT = 7;
	SpriteRender m_timeDigits[TIME_CHAR_COUNT];

	/**倒した数と死んだ回数の数字（999 まで）*/
	static constexpr int COUNT_DIGIT_MAX = 3;
	SpriteRender m_defeatDigits[COUNT_DIGIT_MAX];
	SpriteRender m_deathDigits[COUNT_DIGIT_MAX];
	SpriteRender m_collectDigits[COUNT_DIGIT_MAX];
	SpriteRender m_percentSprite;

	/**数字が何けたか（上のけたの 0 は出さないため）*/
	int m_defeatDigitCount = 1;
	int m_deathDigitCount = 1;
	int m_collectDigitCount = 1;
};
