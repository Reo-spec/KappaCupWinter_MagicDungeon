#include "stdafx.h"
#include "TorchCountUI.h"
#include "MagicManager.h"

namespace
{
	static constexpr float TORCH_ICON_SIZE = 96.0f;//TODO(仕様未定)
	static const Vector3 TORCH_ICON_POSITION = Vector3(720.0f, -440.0f, 0.0f);//TODO(仕様未定)

	static constexpr float CROSS_WIDTH = 32.0f;//TODO(仕様未定)
	static constexpr float CROSS_HEIGHT = 64.0f;//TODO(仕様未定)
	static const Vector3 CROSS_POSITION = Vector3(790.0f, -440.0f, 0.0f);//TODO(仕様未定)

	static constexpr float DIGIT_WIDTH = 32.0f;
	static constexpr float DIGIT_HEIGHT = 64.0f;

	static const Vector3 NUMBER_HUNDREDS_POSITION = Vector3(830.0f, -440.0f, 0.0f);
	static const Vector3 NUMBER_TENS_POSITION = Vector3(862.0f, -440.0f, 0.0f);
	static const Vector3 NUMBER_ONES_POSITION = Vector3(894.0f, -440.0f, 0.0f);

	static const char* DIGIT_FILE_PATHS[TorchCountUI::DIGIT_IMAGE_COUNT] =
	{
		"Assets/sprite/digit0.dds",
		"Assets/sprite/digit1.dds",
		"Assets/sprite/digit2.dds",
		"Assets/sprite/digit3.dds",
		"Assets/sprite/digit4.dds",
		"Assets/sprite/digit5.dds",
		"Assets/sprite/digit6.dds",
		"Assets/sprite/digit7.dds",
		"Assets/sprite/digit8.dds",
		"Assets/sprite/digit9.dds"
	};
}

bool TorchCountUI::Start()
{
	m_iconSpriteRender.Init("Assets/sprite/torchIcon.dds", TORCH_ICON_SIZE, TORCH_ICON_SIZE);
	m_iconSpriteRender.SetPosition(TORCH_ICON_POSITION);
	m_iconSpriteRender.Update();

	m_crossSpriteRender.Init("Assets/sprite/digitCross.dds", CROSS_WIDTH, CROSS_HEIGHT);
	m_crossSpriteRender.SetPosition(CROSS_POSITION);
	m_crossSpriteRender.Update();

	for (int i = 0;i < DIGIT_IMAGE_COUNT;i++) 
	{
		m_hundredsDigitSprites[i].Init(DIGIT_FILE_PATHS[i], DIGIT_WIDTH, DIGIT_HEIGHT);
		m_hundredsDigitSprites[i].SetPosition(NUMBER_HUNDREDS_POSITION);
		m_hundredsDigitSprites[i].Update();

		m_tensDigitSprites[i].Init(DIGIT_FILE_PATHS[i], DIGIT_WIDTH, DIGIT_HEIGHT);
		m_tensDigitSprites[i].SetPosition(NUMBER_TENS_POSITION);
		m_tensDigitSprites[i].Update();

		m_onesDigitSprites[i].Init(DIGIT_FILE_PATHS[i], DIGIT_WIDTH, DIGIT_HEIGHT);
		m_onesDigitSprites[i].SetPosition(NUMBER_ONES_POSITION);
		m_onesDigitSprites[i].Update();
	}

	return true;
}

void TorchCountUI::Update()
{
	if (m_magicManager == nullptr)
	{
		return;
	}

	m_torchCount = m_magicManager->GetTorchCount();


	m_onesDigit = m_torchCount % 10;
	m_tensDigit = (m_torchCount / 10) % 10;
	m_hundredsDigit = (m_torchCount / 100) % 10;


}

void TorchCountUI::Render(RenderContext& rc)
{
	if (m_magicManager->HasTorch() == false) {
		return;
	}

	m_iconSpriteRender.Draw(rc);
	m_crossSpriteRender.Draw(rc);
	m_onesDigitSprites[m_onesDigit].Draw(rc);
	if (m_torchCount >= 10) {
		m_tensDigitSprites[m_tensDigit].Draw(rc);
	}
	if (m_torchCount >= 100) {
		m_hundredsDigitSprites[m_hundredsDigit].Draw(rc);
	}
}
