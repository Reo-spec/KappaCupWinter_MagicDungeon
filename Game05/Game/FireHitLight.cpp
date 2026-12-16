#include "stdafx.h"
#include "FireHitLight.h"

namespace
{
	/**光が消えるまでの時間（秒）*/
	static constexpr float FADE_TIME = 0.5f;//TODO(仕様未定)
}

FireHitLight::~FireHitLight()
{
	if (g_sceneLight != nullptr && m_pointLight != nullptr) {
		g_sceneLight->DeletePointLight(m_pointLight);
		m_pointLight = nullptr;
	}
}

void FireHitLight::Init(SPointLight* pointLight, const Vector3& color)
{
	m_pointLight = pointLight;
	m_color = color;
}

void FireHitLight::Update()
{
	m_timer += g_gameTime->GetFrameDeltaTime();

	if (m_timer >= FADE_TIME)
	{
		DeleteGO(this);
		return;
	}

	/**1（受け取ったとき）から 0（消えるとき）へ、時間に合わせて暗くする*/
	const float brightness = 1.0f - m_timer / FADE_TIME;
	m_pointLight->SetColor(m_color * brightness);
}
