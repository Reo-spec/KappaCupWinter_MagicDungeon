#pragma once

class PressAUI:public IGameObject
{
public:

	PressAUI() {};
	~PressAUI();

	bool Start()override;

	void Update()override;
	void Render(RenderContext& rc)override;

	void ShowPressA();

private:

	SpriteRender m_showSpriteRender;

	bool m_isShowPressA = false;

};

