#include "stdafx.h"
#include "FloorTorch.h"

namespace 
{
	/** たいまつの色 */
	static const Vector3 POINT_LIGHT_COLOR = Vector3(1.8f, 0.5f, 0.0f);
	/** たいまつの範囲 */
	static constexpr float POINT_LIGHT_RANGE = 1000.0f;
	/** たいまつの影響度(1なら線形補完的に影響度が変わる) */
	static constexpr float POINT_LIGHT_AFFECT_POW_PARAMETER = 0.7;

}


FloorTorch::~FloorTorch() 
{
	if (g_sceneLight != nullptr && m_setTorchLight != nullptr) {
		g_sceneLight->DeletePointLight(m_setTorchLight);
		m_setTorchLight = nullptr;
	}
}

bool FloorTorch::Start() 
{
	m_torch.Init("Assets/modelData/torch.tkm");
	m_torch.SetPosition(m_position);
	m_torch.Update();

	m_setTorchLight = g_sceneLight->NewPointLight();
	m_setTorchLight->SetColor(POINT_LIGHT_COLOR);
	m_setTorchLight->SetRange(POINT_LIGHT_RANGE);
	m_setTorchLight->SetAffectPowParam(POINT_LIGHT_AFFECT_POW_PARAMETER);

	const Vector3 torchPosition = Vector3(m_position.x, m_position.y + 100.0f, m_position.z);
	m_setTorchLight->SetPosition(torchPosition);

	m_setTorchLight->Update();

	return true;
}

void FloorTorch::Render(RenderContext& rc) 
{
	m_torch.Draw(rc);
}