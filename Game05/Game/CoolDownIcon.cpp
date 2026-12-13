#include "stdafx.h"
#include "CoolDownIcon.h"

namespace
{
	//輪をアイコンの外に描くので、四角をアイコンより大きくする倍率
	static constexpr float QUAD_SCALE = 1.4f;
}

void CoolDownIcon::Init(const char* iconPath, float iconSize)
{
	//SpriteRender の中でしていることを、自分で書く（シェーダーだけ自分のものにする）
	SpriteInitData initData;
	initData.m_ddsFilePath[0] = iconPath;
	initData.m_fxFilePath = "Assets/shader/coolDownIcon.fx";
	initData.m_width = static_cast<UINT>(iconSize * QUAD_SCALE);
	initData.m_height = static_cast<UINT>(iconSize * QUAD_SCALE);
	//アイコンの透明な所は透けるようにする（SpriteRender と同じ）
	initData.m_alphaBlendMode = AlphaBlendMode_Trans;
	//シェーダーに渡す値の場所と大きさを教える
	initData.m_expandConstantBuffer = &m_coolDownData;
	initData.m_expandConstantBufferSize = sizeof(m_coolDownData);
	m_sprite.Init(initData);

	m_coolDownData.iconScale = QUAD_SCALE;
}

void CoolDownIcon::SetCoolDownRate(float coolDownRate)
{
	//待っていた魔法が、ちょうど打てるようになったら光りはじめる
	if (m_coolDownData.coolDownRate < 1.0f && coolDownRate >= 1.0f) {
		m_coolDownData.flashTimer = 0.0f;
	}
	m_coolDownData.coolDownRate = coolDownRate;
}

void CoolDownIcon::Update()
{
	m_coolDownData.flashTimer += g_gameTime->GetFrameDeltaTime();

	m_sprite.Update(m_position, Quaternion::Identity, Vector3::One);
}

void CoolDownIcon::Draw(RenderContext& rc)
{
	//すぐには描かず、エンジンの「2Dで描くものの一覧」に入れる（SpriteRender と同じ）
	g_renderingEngine->AddRenderObject(this);
}

void CoolDownIcon::OnRender2D(RenderContext& rc)
{
	m_sprite.Draw(rc);
}
