#include "stdafx.h"
#include "HpBarGlow.h"

void HpBarGlow::Init(const Vector3& position, float width, float height)
{
	//SpriteRender の中でしていることを、自分で書く（シェーダーだけ自分のものにする）
	SpriteInitData initData;
	initData.m_ddsFilePath[0] = "Assets/sprite/hpBarFrameGlow.dds";
	initData.m_fxFilePath = "Assets/shader/hpBarGlow.fx";
	initData.m_width = static_cast<UINT>(width);
	initData.m_height = static_cast<UINT>(height);
	//画面の色に足し算で重ねる
	initData.m_alphaBlendMode = AlphaBlendMode_Add;
	//シェーダーに渡す値の場所と大きさを教える（毎フレーム、描くときにエンジンが中身を送ってくれる）
	initData.m_expandConstantBuffer = &m_glowData;
	initData.m_expandConstantBufferSize = sizeof(m_glowData);
	m_sprite.Init(initData);

	//基準を「左端の、上下の真ん中」にして置く（HPバーの枠と同じ）
	m_sprite.Update(position, Quaternion::Identity, Vector3::One, Vector2(0.0f, 0.5f));
}

void HpBarGlow::Update()
{
	m_glowData.time += g_gameTime->GetFrameDeltaTime();
}

void HpBarGlow::Draw(RenderContext& rc)
{
	//すぐには描かず、エンジンの「2Dで描くものの一覧」に入れる（SpriteRender と同じ）
	g_renderingEngine->AddRenderObject(this);
}

void HpBarGlow::OnRender2D(RenderContext& rc)
{
	m_sprite.Draw(rc);
}
