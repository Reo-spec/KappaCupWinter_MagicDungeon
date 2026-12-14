#include "stdafx.h"
#include "FloorTorch.h"
#include "Magic.h"

namespace 
{
	/** たいまつの色 */
	static const Vector3 POINT_LIGHT_COLOR = Vector3(1.8f, 0.5f, 0.0f);
	/** たいまつの範囲 */
	static constexpr float POINT_LIGHT_RANGE = 1000.0f;
	/** たいまつの影響度(1なら線形補完的に影響度が変わる) */
	static constexpr float POINT_LIGHT_AFFECT_POW_PARAMETER = 0.7;

	static constexpr int FLAME_EFFECT_NUMBER = static_cast<int>(EnMagicType::Max) * 2;
	static constexpr float FLAME_EFFECT_SCALE = 1.3f;
	static constexpr float FLAME_HEIGHT = 70.5f;

	/** 光の揺らぎの大きさ・3つの sin 波の速さと強さ・ずらす角度（Torch.cpp と同じ値） */
	static constexpr float FLICKER_WIDTH = 0.15f;//TODO(仕様未定)
	static constexpr float FLICKER_SPEED_1 = 3.1f;//TODO(仕様未定)
	static constexpr float FLICKER_SPEED_2 = 7.7f;//TODO(仕様未定)
	static constexpr float FLICKER_SPEED_3 = 17.3f;//TODO(仕様未定)
	static constexpr float FLICKER_WEIGHT_1 = 0.5f;//TODO(仕様未定)
	static constexpr float FLICKER_WEIGHT_2 = 0.3f;//TODO(仕様未定)
	static constexpr float FLICKER_WEIGHT_3 = 0.2f;//TODO(仕様未定)
	static constexpr float FLICKER_SHIFT_2 = 1.3f;
	static constexpr float FLICKER_SHIFT_3 = 4.1f;
	/** 置いた場所で揺らぎの始まりをずらす割合（たいまつどうしが、そろって明るくならないように） */
	static constexpr float FLICKER_START_RATE_X = 0.011f;
	static constexpr float FLICKER_START_RATE_Z = 0.017f;
}


FloorTorch::~FloorTorch() 
{
	if (g_sceneLight != nullptr && m_setTorchLight != nullptr) {
		g_sceneLight->DeletePointLight(m_setTorchLight);
		m_setTorchLight = nullptr;
	}

	if (m_flameEffect != nullptr) {
		m_flameEffect->Stop();
		m_flameEffect = nullptr;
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

	/** 置いた場所から、揺らぎの始まりの時間を決める（x と z で掛ける数を変えて、斜めに並んでも同じにならないようにする） */
	m_flickerTime = m_position.x * FLICKER_START_RATE_X + m_position.z * FLICKER_START_RATE_Z;

	EffectEngine::GetInstance()->ResistEffect(FLAME_EFFECT_NUMBER, u"Assets/effect/torchFlame.efk");

	m_flameEffect = NewGO<EffectEmitter>(0);
	m_flameEffect->Init(FLAME_EFFECT_NUMBER);
	m_flameEffect->SetScale(Vector3(FLAME_EFFECT_SCALE, FLAME_EFFECT_SCALE, FLAME_EFFECT_SCALE));
	const Vector3 flamePosition = Vector3(m_position.x, m_position.y + FLAME_HEIGHT, m_position.z);
	m_flameEffect->SetPosition(flamePosition);
	m_flameEffect->Play();

	return true;
}

void FloorTorch::Update()
{
	/** 光の揺らぎ。速さのちがう sin 波を3つ足して、炎らしい不規則な明るさにする */
	m_flickerTime += g_gameTime->GetFrameDeltaTime();
	float wave = sinf(m_flickerTime * FLICKER_SPEED_1) * FLICKER_WEIGHT_1;
	wave += sinf(m_flickerTime * FLICKER_SPEED_2 + FLICKER_SHIFT_2) * FLICKER_WEIGHT_2;
	wave += sinf(m_flickerTime * FLICKER_SPEED_3 + FLICKER_SHIFT_3) * FLICKER_WEIGHT_3;

	/** 元の明るさを 1 として、揺らぎのぶんだけ明るくしたり暗くしたりする */
	float brightness = 1.0f + wave * FLICKER_WIDTH;
	m_setTorchLight->SetColor(POINT_LIGHT_COLOR * brightness);
}

void FloorTorch::Render(RenderContext& rc)
{
	m_torch.Draw(rc);
}