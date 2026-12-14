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

void PressAUI::ShowPressA(const Vector3& worldPosition)
{
	/**カメラの後ろにあるときは出さない（敵の HP バーと同じ内積の確かめ方）*/
	Vector3 direction = worldPosition - g_camera3D->GetPosition();
	float dot = direction.Dot(g_camera3D->GetForward());

	if (dot <= 0.0f) {
		return;
	}

	/**世界の座標を「画面の座標」に直す*/
	Vector2 screenPosition;
	g_camera3D->CalcScreenPositionFromWorldPosition(screenPosition, worldPosition);

	m_showSpriteRender.SetPosition(Vector3(screenPosition.x, screenPosition.y, 0.0f));
	m_showSpriteRender.Update();

	m_isShowPressA = true;
}
