#pragma once

class MagicManager;

class TorchCountUI:public IGameObject
{
public:

	static constexpr int DIGIT_IMAGE_COUNT = 10;

	TorchCountUI() {}
	~TorchCountUI() {}

	bool Start()override;

	void Update()override;
	void Render(RenderContext& rc)override;

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

private:

	SpriteRender m_iconSpriteRender;
	SpriteRender m_crossSpriteRender;

	SpriteRender m_hundredsDigitSprites[DIGIT_IMAGE_COUNT];
	SpriteRender m_tensDigitSprites[DIGIT_IMAGE_COUNT];
	SpriteRender m_onesDigitSprites[DIGIT_IMAGE_COUNT];

	MagicManager* m_magicManager = nullptr;

	/**松明の残り本数*/
	int m_torchCount = 0;

	int m_hundredsDigit = 0;
	int m_tensDigit = 0;
	int m_onesDigit = 0;

};
