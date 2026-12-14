#include "stdafx.h"
#include "PlayRecord.h"
#include "Magic.h"

namespace
{
	/**ランクの表（GameSpec のクリア画面）。タイムは秒。「以内」なので、ちょうどの時間も入る*/
	static constexpr float RANK_S_TIME = 180.0f;
	static constexpr float RANK_A_TIME = 300.0f;
	static constexpr float RANK_B_TIME = 420.0f;

	static constexpr int RANK_S_DEFEAT_COUNT = 25;
	static constexpr int RANK_A_DEFEAT_COUNT = 20;
	static constexpr int RANK_B_DEFEAT_COUNT = 10;

	/**どのランクまで届いたかを、数で表す*/
	static constexpr int LEVEL_S = 3;
	static constexpr int LEVEL_A = 2;
	static constexpr int LEVEL_B = 1;
	static constexpr int LEVEL_C = 0;
}

int PlayRecord::GetCollectRate()const
{
	/**魔法の種類の数（None は数えない）。5 種類なら 1 つで 20%*/
	const int magicKindCount = static_cast<int>(EnMagicType::Max);
	return m_collectedMagicCount * 100 / magicKindCount;
}

int PlayRecord::GetTimeLevel()const
{
	if (m_playTime <= RANK_S_TIME)
	{
		return LEVEL_S;
	}
	if (m_playTime <= RANK_A_TIME)
	{
		return LEVEL_A;
	}
	if (m_playTime <= RANK_B_TIME)
	{
		return LEVEL_B;
	}
	return LEVEL_C;
}

int PlayRecord::GetDefeatLevel()const
{
	if (m_defeatCount >= RANK_S_DEFEAT_COUNT)
	{
		return LEVEL_S;
	}
	if (m_defeatCount >= RANK_A_DEFEAT_COUNT)
	{
		return LEVEL_A;
	}
	if (m_defeatCount >= RANK_B_DEFEAT_COUNT)
	{
		return LEVEL_B;
	}
	return LEVEL_C;
}

EnRank PlayRecord::GetRank()const
{
	const int timeLevel = GetTimeLevel();
	const int defeatLevel = GetDefeatLevel();

	/**低いほうのランクにする*/
	int level = timeLevel;
	if (defeatLevel < level)
	{
		level = defeatLevel;
	}

	/**タイムと倒した数で届いたランクがちがうときは「+」を付ける*/
	const bool isPlus = timeLevel != defeatLevel;

	/**S は両方が S のときだけなので、「+」は付かない*/
	if (level == LEVEL_S)
	{
		return EnRank::S;
	}

	if (level == LEVEL_A)
	{
		if (isPlus)
		{
			return EnRank::APlus;
		}
		return EnRank::A;
	}

	if (level == LEVEL_B)
	{
		if (isPlus)
		{
			return EnRank::BPlus;
		}
		return EnRank::B;
	}

	if (isPlus)
	{
		return EnRank::CPlus;
	}
	return EnRank::C;
}
