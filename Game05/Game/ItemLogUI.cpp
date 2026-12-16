#include "stdafx.h"
#include "ItemLogUI.h"
#include "SoundManager.h"

namespace
{
	/**いちばん上のログの、左はしの位置*/
	static constexpr float LOG_LEFT_X = -900.0f;//TODO(仕様未定)
	static constexpr float LOG_TOP_Y = 300.0f;//TODO(仕様未定)

	/**ログとログの間かく（文字の高さくらい）*/
	static constexpr float LOG_LINE_HEIGHT = 36.0f;//TODO(仕様未定)

	/**文字の大きさ*/
	static constexpr float LOG_FONT_SCALE = 0.7f;

	/**文字の色（PRESS (A) と同じ金）*/
	static const Vector3 LOG_COLOR = Vector3(1.0f, 0.78f, 0.35f);//TODO(仕様未定)

	/**文字のうしろの黒い影のずらし幅*/
	static constexpr float LOG_SHADOW_OFFSET = 1.5f;//TODO(仕様未定)

	/**1つのログを出す時間と、薄くなりはじめる時間*/
	static constexpr float LOG_TIME = 2.0f;
	static constexpr float LOG_FADE_START_TIME = 0.5f;

	/**下へすべる速さ（1秒に動く距離）*/
	static constexpr float LOG_SLIDE_SPEED = 200.0f;//TODO(仕様未定)

	/**新しいログを、自分の場所からどれだけ下に出すか*/
	static constexpr float LOG_RISE_OFFSET = 20.0f;//TODO(仕様未定)

	/**新しいログが上がる速さ（1秒に動く距離）*/
	static constexpr float LOG_RISE_SPEED = 40.0f;//TODO(仕様未定)

	/**光らせるログの、いちばん明るいときの色（白っぽい金）*/
	static const Vector3 LOG_GLOW_COLOR = Vector3(1.0f, 0.97f, 0.8f);//TODO(仕様未定)

	/**光らせるログが、明るくなって戻るのを 1 秒に何回くり返すか*/
	static constexpr float LOG_GLOW_COUNT_PER_SECOND = 2.0f;//TODO(仕様未定)
}

bool ItemLogUI::Start()
{
	for (int i = 0;i < LOG_MAX;i++)
	{
		m_logFonts[i].SetScale(LOG_FONT_SCALE);

		/**左はしをそろえるため、文字の左はし（上下はまん中）を位置に合わせる*/
		m_logFonts[i].SetPivot(0.0f, 0.5f);

		m_logTimers[i] = 0.0f;
		m_logPositionY[i] = LOG_TOP_Y;
		m_isGlowLog[i] = false;
	}

	return true;
}

void ItemLogUI::Update()
{
	const float deltaTime = g_gameTime->GetFrameDeltaTime();

	for (int i = 0;i < m_logCount;i++)
	{
		m_logTimers[i] += deltaTime;

		/**今いるべき高さ。上から i 番目なので、i 行ぶん下*/
		const float targetY = LOG_TOP_Y - LOG_LINE_HEIGHT * i;

		/**ずらされたログは、すーっと下へすべらせる。行きすぎたら止める*/
		if (m_logPositionY[i] > targetY)
		{
			m_logPositionY[i] -= LOG_SLIDE_SPEED * deltaTime;

			if (m_logPositionY[i] < targetY)
			{
				m_logPositionY[i] = targetY;
			}
		}

		/**新しいログは、少し下からゆっくり上がる。行きすぎたら止める*/
		if (m_logPositionY[i] < targetY)
		{
			m_logPositionY[i] += LOG_RISE_SPEED * deltaTime;

			if (m_logPositionY[i] > targetY)
			{
				m_logPositionY[i] = targetY;
			}
		}

		m_logFonts[i].SetPosition(Vector3(LOG_LEFT_X, m_logPositionY[i], 0.0f));

		/**0.5 秒まではそのまま。そのあと 2 秒まで同じ速さで薄くする*/
		float alpha = 1.0f;
		if (m_logTimers[i] > LOG_FADE_START_TIME)
		{
			alpha = 1.0f - (m_logTimers[i] - LOG_FADE_START_TIME) / (LOG_TIME - LOG_FADE_START_TIME);
		}
		if (alpha < 0.0f)
		{
			alpha = 0.0f;
		}

		/**ふつうのログは金のまま。光らせるログは、金と白っぽい金の間を行ったり来たりさせて光って見せる*/
		Vector3 color = LOG_COLOR;
		if (m_isGlowLog[i])
		{
			/**sin は -1〜1 なので、0〜1 に直してから色をまぜる割合にする*/
			const float glowRate = (sinf(m_logTimers[i] * LOG_GLOW_COUNT_PER_SECOND * Math::PI2) + 1.0f) * 0.5f;
			color.x = LOG_COLOR.x + (LOG_GLOW_COLOR.x - LOG_COLOR.x) * glowRate;
			color.y = LOG_COLOR.y + (LOG_GLOW_COLOR.y - LOG_COLOR.y) * glowRate;
			color.z = LOG_COLOR.z + (LOG_GLOW_COLOR.z - LOG_COLOR.z) * glowRate;
		}

		/**影も文字といっしょに薄くする（影だけ残らないように）*/
		m_logFonts[i].SetColor(color.x, color.y, color.z, alpha);
		m_logFonts[i].SetShadowParam(true, LOG_SHADOW_OFFSET, Vector4(0.0f, 0.0f, 0.0f, alpha));
	}

	/**時間が来たログを消す。古いログほど下にあるので、いちばん下だけを見ればよい*/
	if (m_logCount > 0 && m_logTimers[m_logCount - 1] >= LOG_TIME)
	{
		m_logCount--;
	}
}

void ItemLogUI::Render(RenderContext& rc)
{
	for (int i = 0;i < m_logCount;i++)
	{
		m_logFonts[i].Draw(rc);
	}
}

void ItemLogUI::AddMagicLog(const EnMagicType magicType)
{
	/**アイテムを手に入れたログの音（クールダウンのログは KillReward が別の音を鳴らす）*/
	m_soundManager->PlaySE(EnSound::GetItem);

	if (magicType == EnMagicType::Stone)
	{
		AddLog(L"石の魔法をゲットした", false);
	}
	if (magicType == EnMagicType::Fire)
	{
		AddLog(L"炎の魔法をゲットした", false);
	}
	if (magicType == EnMagicType::Ice)
	{
		AddLog(L"氷の魔法をゲットした", false);
	}
	if (magicType == EnMagicType::Thunder)
	{
		AddLog(L"雷の魔法をゲットした", false);
	}
	if (magicType == EnMagicType::Heal)
	{
		AddLog(L"回復の魔法をゲットした", false);
	}
}

void ItemLogUI::AddTorchLog(const int torchCount)
{
	/**本数を文字にして「たいまつ x20 をゲットした」の形にする*/
	wchar_t text[32];
	swprintf_s(text, L"たいまつ x%d をゲットした", torchCount);

	m_soundManager->PlaySE(EnSound::GetItem);

	AddLog(text, false);
}

void ItemLogUI::AddCoolDownLog(const EnMagicType magicType)
{
	if (magicType == EnMagicType::Fire)
	{
		AddLog(L"炎の魔法のクールダウンが短くなった", true);
	}
	if (magicType == EnMagicType::Ice)
	{
		AddLog(L"氷の魔法のクールダウンが短くなった", true);
	}
	if (magicType == EnMagicType::Thunder)
	{
		AddLog(L"雷の魔法のクールダウンが短くなった", true);
	}
}

void ItemLogUI::AddCoolDownMaxLog(const EnMagicType magicType)
{
	if (magicType == EnMagicType::Fire)
	{
		AddLog(L"この魔法はこれ以上強くならない：炎", false);
	}
	if (magicType == EnMagicType::Ice)
	{
		AddLog(L"この魔法はこれ以上強くならない：氷", false);
	}
	if (magicType == EnMagicType::Thunder)
	{
		AddLog(L"この魔法はこれ以上強くならない：雷", false);
	}
}

void ItemLogUI::AddLog(const wchar_t* text, const bool isGlow)
{
	/**3 つ出ているときは、いちばん古い（いちばん下の）ログを、時間が残っていてもすぐに消す*/
	if (m_logCount == LOG_MAX)
	{
		m_logCount--;
	}

	/**前のログを1つずつ下へずらす。下から順に動かさないと、まだ動かしていないログを上書きしてしまう*/
	for (int i = m_logCount;i > 0;i--)
	{
		m_logFonts[i].SetText(m_logFonts[i - 1].GetText());
		m_logTimers[i] = m_logTimers[i - 1];
		m_logPositionY[i] = m_logPositionY[i - 1];
		m_isGlowLog[i] = m_isGlowLog[i - 1];
	}

	/**新しいログは、いちばん上の場所より少し下にパッと出す（Update で上がっていく）*/
	m_logFonts[0].SetText(text);
	m_logTimers[0] = 0.0f;
	m_logPositionY[0] = LOG_TOP_Y - LOG_RISE_OFFSET;
	m_isGlowLog[0] = isGlow;

	m_logCount++;
}
