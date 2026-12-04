#include "stdafx.h"
#include "Torch.h"


namespace
{
	/** TODO: jsonなどで設定できるようにしたい */

	/** たいまつの色 */
	static const Vector3 POINT_LIGHT_COLOR = Vector3(1.8f, 0.5f, 0.0f);
	/** たいまつの範囲 */
	static constexpr float POINT_LIGHT_RANGE = 1000.0f;
	/** たいまつの影響度(1なら線形補完的に影響度が変わる) */
	static constexpr float POINT_LIGHT_AFFECT_POW_PARAMETER = 0.7;
}


Torch::Torch()
{
	m_pointLight = g_sceneLight->NewPointLight();
	m_pointLight ->SetColor(POINT_LIGHT_COLOR);
	m_pointLight ->SetRange(POINT_LIGHT_RANGE);
	m_pointLight ->SetAffectPowParam(POINT_LIGHT_AFFECT_POW_PARAMETER);
}


Torch::~Torch()
{
	if (g_sceneLight != nullptr && m_pointLight != nullptr) {
		g_sceneLight->DeletePointLight(m_pointLight);
		m_pointLight = nullptr;
	}
}
	


void Torch::Update(const Vector3& position)
{
	m_pointLight->SetPosition(position);
	m_pointLight->Update();
}