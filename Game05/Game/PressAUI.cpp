#include "stdafx.h"
#include "PressAUI.h"

namespace 
{
	static const float PRESSA_SPRITE_WIDTH = 256.0f;
	static const float PRESSA_SPRITE_HEIGHT = 64.0f;
}

PressAUI::~PressAUI()
{
	
}

bool PressAUI::Start() 
{
	m_showSpriteRender.Init("Assets/sprite/pressA.dds",PRESSA_SPRITE_WIDTH, PRESSA_SPRITE_HEIGHT);
	m_showSpriteRender.Update();

	return true;
}

void PressAUI::Update() 
{

}

void PressAUI::Render(RenderContext& rc) 
{
	if (m_isShowPressA) {
		m_showSpriteRender.Draw(rc);
	}

	m_isShowPressA = false;

}

void PressAUI::ShowPressA()
{
	m_isShowPressA = true;
}
