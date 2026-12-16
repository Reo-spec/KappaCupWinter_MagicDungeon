#include "stdafx.h"
#include "KillReward.h"
#include "PlayRecord.h"
#include "MagicManager.h"
#include "ItemLogUI.h"
#include "RewardGlowUI.h"
#include "SoundManager.h"
#include <ctime>

namespace
{
	/**何体倒すごとにごほうびを出すか*/
	static constexpr int DEFEAT_COUNT_PER_REWARD = 5;//TODO(仕様未定)

	/**1 回のごほうびで縮める秒数*/
	static constexpr float REDUCE_TIME = 0.5f;

	/**ごほうびの候補になる魔法（石と回復は入れない）*/
	static constexpr int REWARD_MAGIC_COUNT = 3;
	static const EnMagicType REWARD_MAGIC_TYPES[REWARD_MAGIC_COUNT] =
	{
		EnMagicType::Fire,
		EnMagicType::Ice,
		EnMagicType::Thunder
	};
}

KillReward::KillReward()
{
	/**起動するたびにちがう魔法が選ばれるように、ランダムの元を今の時刻にする*/
	srand(static_cast<unsigned int>(time(nullptr)));
}

void KillReward::Update()
{
	if (m_playRecord == nullptr)
	{
		return;
	}

	/**倒した数から、ここまでに出すはずのごほうびの回数を出す（例：12 体なら 2 回）*/
	const int rewardCount = m_playRecord->GetDefeatCount() / DEFEAT_COUNT_PER_REWARD;

	/**まだ出していない分があれば、1 回出す*/
	if (rewardCount > m_rewardCount)
	{
		m_rewardCount++;
		GiveReward();
	}
}

void KillReward::GiveReward()
{
	/**候補の中から、持っている魔法だけを集める*/
	EnMagicType haveMagics[REWARD_MAGIC_COUNT];
	int haveMagicCount = 0;

	for (int i = 0;i < REWARD_MAGIC_COUNT;i++)
	{
		if (m_magicManager->CountMagic(REWARD_MAGIC_TYPES[i]) > 0)
		{
			haveMagics[haveMagicCount] = REWARD_MAGIC_TYPES[i];
			haveMagicCount++;
		}
	}

	/**どれも持っていないときは、何も起きない（倒した数は数え続ける）*/
	if (haveMagicCount == 0)
	{
		return;
	}

	/**持っている魔法が全部もう縮みきっているときも、何も起きない（新しい魔法を手に入れたら、また出る）*/
	int notMaxCount = 0;
	for (int i = 0;i < haveMagicCount;i++)
	{
		if (m_magicManager->IsCoolDownReduceMax(haveMagics[i]) == false)
		{
			notMaxCount++;
		}
	}
	if (notMaxCount == 0)
	{
		return;
	}

	/**持っている魔法からランダムで 1 つ選ぶ。もう縮みきっている魔法も選ばれる*/
	const EnMagicType magicType = haveMagics[rand() % haveMagicCount];

	/**縮みきっている魔法が選ばれたら、ごほうびはむだになる。光らないログだけ出して、ふわっは出さない*/
	if (m_magicManager->IsCoolDownReduceMax(magicType))
	{
		m_itemLog->AddCoolDownMaxLog(magicType);
		return;
	}

	m_magicManager->ReduceCoolDown(magicType, REDUCE_TIME);
	m_itemLog->AddCoolDownLog(magicType);
	m_rewardGlow->Play();
	m_soundManager->PlaySE(EnSound::CoolDownLvUp);
}
