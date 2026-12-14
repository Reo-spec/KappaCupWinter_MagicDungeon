#pragma once

class ExplanationUI:public IGameObject
{
public:

	ExplanationUI() {}
	~ExplanationUI() {}

	bool Start()override;

	void Update()override;
	void Render(RenderContext& rc)override;

private:

	float m_readyTimer = 0.0f;

	bool m_isFirstShown = true ;

	SpriteRender m_firstSpriteRender;
	SpriteRender m_secondSpriteRender;
};
