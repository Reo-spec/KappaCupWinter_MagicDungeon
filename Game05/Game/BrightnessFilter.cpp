#include "stdafx.h"
#include "BrightnessFilter.h"

#include "GameSetting.h"

namespace
{
	/**明るさを 1 つ下げるごとに、何乗を増やすか（0 のとき 1.6 乗。真っ暗にはしない）*/
	static constexpr float DARK_GAMMA_STEP = 0.15f;//TODO(仕様未定)

	/**明るさを 1 つ上げるごとに、何乗を減らすか（10 のとき 0.52 乗。暗い所がうっすら見える）*/
	static constexpr float BRIGHT_GAMMA_STEP = 0.08f;//TODO(仕様未定)
}

void BrightnessFilter::Init()
{
	//SpriteRender の中でしていることを、自分で書く（絵を 3D の画面にして、シェーダーを自分のものにする）
	SpriteInitData initData;
	initData.m_textures[0] = &g_renderingEngine->GetMainRenderTargetTexture();
	initData.m_fxFilePath = "Assets/shader/brightness.fx";
	initData.m_width = UI_SPACE_WIDTH;
	initData.m_height = UI_SPACE_HEIGHT;
	//3D の画面の上に、明るさを変えた絵を上書きする
	initData.m_alphaBlendMode = AlphaBlendMode_None;
	//シェーダーに渡す値の場所と大きさを教える
	initData.m_expandConstantBuffer = &m_brightnessData;
	initData.m_expandConstantBufferSize = sizeof(m_brightnessData);
	m_sprite.Init(initData);

	//画面の真ん中に、画面いっぱいの大きさで置く
	m_sprite.Update(Vector3::Zero, Quaternion::Identity, Vector3::One);
}

void BrightnessFilter::SetBrightness(const int brightness)
{
	m_isChange = (brightness != GameSetting::DEFAULT_BRIGHTNESS);

	/**ありのままより暗くするときは 1 より大きく、明るくするときは 1 より小さくする*/
	if (brightness < GameSetting::DEFAULT_BRIGHTNESS)
	{
		m_brightnessData.gammaPower = 1.0f + (GameSetting::DEFAULT_BRIGHTNESS - brightness) * DARK_GAMMA_STEP;
	}
	else
	{
		m_brightnessData.gammaPower = 1.0f - (brightness - GameSetting::DEFAULT_BRIGHTNESS) * BRIGHT_GAMMA_STEP;
	}
}

void BrightnessFilter::Draw(RenderContext& rc)
{
	if (m_isChange == false)
	{
		return;
	}
	//すぐには描かず、エンジンの「2Dで描くものの一覧」に入れる（SpriteRender と同じ）
	g_renderingEngine->AddRenderObject(this);
}

void BrightnessFilter::OnRender2D(RenderContext& rc)
{
	m_sprite.Draw(rc);
}
