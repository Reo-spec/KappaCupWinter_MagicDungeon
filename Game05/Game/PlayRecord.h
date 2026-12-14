#pragma once

/**クリア画面のランク（上から順に高い）*/
enum class EnRank : uint8_t
{
	S,
	APlus,
	A,
	BPlus,
	B,
	CPlus,
	C,
};

/**
 * 遊んだ記録（タイム・倒した敵の数・死んだ回数）を持つ係
 * IGameObject ではない。Game がメンバ変数で本体を持ち、Player と Map（→ 敵）にポインタを配る（MagicManager と同じ形）
 * クリア画面（ResultUI）には、本体ではなくコピーを渡す（もう一度遊ぶとき、Game が消えても絵を残すため）
 */
class PlayRecord
{
public:

	/**タイムを進める（Game がゲームの場面の間だけ、毎フレーム呼ぶ）*/
	void AddPlayTime(const float deltaTime) { m_playTime += deltaTime; }

	/**倒した敵の数を 1 足す（敵が死んだときに呼ぶ）*/
	void AddDefeatCount() { m_defeatCount++; }

	/**死んだ回数を 1 足す（Player が死んだときに呼ぶ）*/
	void AddDeathCount() { m_deathCount++; }

	/**タイム（秒）*/
	float GetPlayTime()const { return m_playTime; }

	int GetDefeatCount()const { return m_defeatCount; }

	int GetDeathCount()const { return m_deathCount; }

	/**手に入れた魔法の種類の数を入れる（Game がクリアしたときに MagicManager から数えて入れる）*/
	void SetCollectedMagicCount(const int count) { m_collectedMagicCount = count; }

	/**魔法の収集率（%）。魔法 5 種類のうち、いくつ手に入れたか。ランクには入れない*/
	int GetCollectRate()const;

	/**タイムと倒した数から、ランクを決めて返す*/
	EnRank GetRank()const;

private:

	/**タイムがどのランクまで届いたか（3 = S、2 = A、1 = B、0 = C）*/
	int GetTimeLevel()const;

	/**倒した数がどのランクまで届いたか（3 = S、2 = A、1 = B、0 = C）*/
	int GetDefeatLevel()const;

	float m_playTime = 0.0f;
	int m_defeatCount = 0;
	int m_deathCount = 0;
	int m_collectedMagicCount = 0;
};
