#include "stdafx.h"
#include "GameSetting.h"

namespace
{
	/**音量のはじめの値（2026-12-16 に決定）*/
	static constexpr int START_BGM_VOLUME = 7;
	static constexpr int START_SE_VOLUME = 7;
}

GameSetting::GameSetting()
{
	m_values[static_cast<int>(EnSettingItem::Bgm)] = START_BGM_VOLUME;
	m_values[static_cast<int>(EnSettingItem::Se)] = START_SE_VOLUME;
	m_values[static_cast<int>(EnSettingItem::Brightness)] = DEFAULT_BRIGHTNESS;
}

void GameSetting::AddValue(const EnSettingItem item, const int add)
{
	const int index = static_cast<int>(item);
	m_values[index] += add;

	if (m_values[index] < MIN_VALUE)
	{
		m_values[index] = MIN_VALUE;
	}
	if (m_values[index] > MAX_VALUE)
	{
		m_values[index] = MAX_VALUE;
	}
}
