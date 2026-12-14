#include "stdafx.h"
#include "ExplanationUI.h"

namespace
{
	static constexpr float EXPLANATION_SIZE = 320.0f;//TODO(仕様未定)
	static const Vector3 EXPLANATION_POSITION = Vector3(800.0f, 380.0f, 0.0f);//TODO(仕様未定)

	static constexpr float EXPLANATION_SHOW_TIME = 5.0f;
	static constexpr float EXPLANATION_CHANGE_TIME = 0.5f;
}

bool ExplanationUI::Start()
{
	m_firstSpriteRender.Init("Assets/sprite/controlGuideClear1.dds", EXPLANATION_SIZE, EXPLANATION_SIZE);
	m_firstSpriteRender.SetPosition(EXPLANATION_POSITION);
	m_firstSpriteRender.Update();

	m_secondSpriteRender.Init("Assets/sprite/controlGuideClear2.dds", EXPLANATION_SIZE, EXPLANATION_SIZE);
	m_secondSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	m_secondSpriteRender.SetPosition(EXPLANATION_POSITION);
	m_secondSpriteRender.Update();

	return true;
}

void ExplanationUI::Update()
{

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_readyTimer += deltaTime;

	/**5.5秒からなのでかっちり決める*/
	if (m_readyTimer >= EXPLANATION_SHOW_TIME + EXPLANATION_CHANGE_TIME)
	{
		if (m_isFirstShown) 
		{
			m_firstSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
			m_secondSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
		}
		else 
		{
			m_firstSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
			m_secondSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		}

		m_firstSpriteRender.Update();
		m_secondSpriteRender.Update();

		m_isFirstShown = !m_isFirstShown;
		m_readyTimer = 0.0f;

	}
	else if (m_readyTimer >= EXPLANATION_SHOW_TIME) 
	{
		/**0.5秒の内に何割進んだか*/
		float rate = (m_readyTimer - EXPLANATION_SHOW_TIME) / EXPLANATION_CHANGE_TIME;

		if (m_isFirstShown) 
		{
			m_firstSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f - rate));
			m_secondSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, rate));
		}
		else
		{
			m_firstSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, rate));
			m_secondSpriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f - rate));
		}

		m_firstSpriteRender.Update();
		m_secondSpriteRender.Update();

	}

}

void ExplanationUI::Render(RenderContext& rc)
{
	m_firstSpriteRender.Draw(rc);
	m_secondSpriteRender.Draw(rc);
}
