#pragma once

class PressAUI:public IGameObject
{
public:

	PressAUI() {};
	~PressAUI();

	bool Start()override;

	void Update()override;
	void Render(RenderContext& rc)override;

	/**worldPosition は PRESS (A) を出したい所の「世界の座標」*/
	void ShowPressA(const Vector3& worldPosition);

private:

	SpriteRender m_showSpriteRender;

	bool m_isShowPressA = false;

};

