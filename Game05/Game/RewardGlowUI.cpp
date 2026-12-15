#include "stdafx.h"
#include "RewardGlowUI.h"

namespace
{
	/**画面いっぱいに引きのばす大きさ*/
	static constexpr float SCREEN_WIDTH = 1920.0f;
	static constexpr float SCREEN_HEIGHT = 1080.0f;

	/**明るくなるまでの時間と、全部の長さ（明るくなったあと、残りの時間で薄くなって消える）*/
	static constexpr float GLOW_IN_TIME = 0.2f;//TODO(仕様未定)
	static constexpr float GLOW_TIME = 1.0f;//TODO(仕様未定)

	/**いちばん明るいときの濃さ（うっすら光らせる）*/
	static constexpr float GLOW_MAX_ALPHA = 0.8f;//TODO(仕様未定)

	/**光の粒が上がる速さ（1秒に動く距離）*/
	static constexpr float SPARKLE_RISE_SPEED = 80.0f;//TODO(仕様未定)
}

bool RewardGlowUI::Start()
{
	m_edgeSpriteRender.Init("Assets/sprite/rewardGlowEdge.dds", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_edgeSpriteRender.Update();

	m_sparkleSpriteRender.Init("Assets/sprite/rewardSparkle.dds", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_sparkleSpriteRender.Update();

	return true;
}

void RewardGlowUI::Update()
{
	if (m_isPlaying == false)
	{
		return;
	}

	m_timer += g_gameTime->GetFrameDeltaTime();

	/**時間が来たら終わり*/
	if (m_timer >= GLOW_TIME)
	{
		m_isPlaying = false;
		return;
	}

	/**0.2 秒で明るくして、そのあと 1 秒までに同じ速さで薄くする*/
	float alpha = 0.0f;
	if (m_timer < GLOW_IN_TIME)
	{
		alpha = m_timer / GLOW_IN_TIME;
	}
	else
	{
		alpha = 1.0f - (m_timer - GLOW_IN_TIME) / (GLOW_TIME - GLOW_IN_TIME);
	}
	alpha *= GLOW_MAX_ALPHA;

	m_edgeSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	m_edgeSpriteRender.Update();

	/**光の粒は、出してからの時間に合わせて上へずらす*/
	m_sparkleSpriteRender.SetPosition(Vector3(0.0f, SPARKLE_RISE_SPEED * m_timer, 0.0f));
	m_sparkleSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	m_sparkleSpriteRender.Update();
}

void RewardGlowUI::Render(RenderContext& rc)
{
	if (m_isPlaying == false)
	{
		return;
	}

	m_edgeSpriteRender.Draw(rc);
	m_sparkleSpriteRender.Draw(rc);
}

void RewardGlowUI::Play()
{
	m_isPlaying = true;
	m_timer = 0.0f;
}
