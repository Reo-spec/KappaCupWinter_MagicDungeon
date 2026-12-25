#include "stdafx.h"
#include "DebugLoadTimePanel.h"
#include "MagicListUI.h"
#include "MagicManager.h"
#include "SoundManager.h"

namespace
{
	static constexpr float LIST_WIDTH = 256.0f;
	static constexpr float LIST_HEIGHT = 64.0f;
	static constexpr float LIST_POS_X = -700.0f;
	static constexpr float LIST_POS_Y = -80.0f;

	static constexpr float ICON_SIZE = 64.0f;
}


bool MagicListUI::Start() 
{
	g_loadTimePanel.Begin("  MagicListUI::Start");
	m_magicListBg.Init("Assets/sprite/magicListBg.dds", LIST_WIDTH, LIST_HEIGHT);
	m_magicListBg.SetPosition({ LIST_POS_X, LIST_POS_Y, 0.0f });
	m_magicListBg.Update();

	m_redSelectCircle.Init("Assets/sprite/magicListCursor.dds", ICON_SIZE, ICON_SIZE);

	/**アイコンを配列にいれて取り出しやすいようにする*/
	for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++)
	{
		EnMagicType magicType = static_cast<EnMagicType>(i);
		m_magicIconSprites[i].Init(m_magicManager->GetIconPath(magicType), ICON_SIZE, ICON_SIZE);
	}

	/**ロードの時間を測るようにいれた関数*/
	g_loadTimePanel.End("  MagicListUI::Start");

	return true;
}

void MagicListUI::Update()
{
	if (m_isPause)
	{
		return;
	}

	if (g_pad[0]->IsTrigger(enButtonY)) 
	{
		if (m_magicManager->IsMagicListOpen())
		{
			m_magicManager->SetMagicListOpen(false);
			m_soundManager->PlaySE(EnSound::MagicSelectSlot);
		}
		else if(m_magicManager->HasAnyMagic())
		{
			m_magicManager->SetMagicListOpen(true);
			m_cursorIndex = 0;
			m_soundManager->PlaySE(EnSound::MagicSelectSlot);
		}
	}

	/**アイコンを左端に揃える*/
	float firstX = LIST_POS_X - LIST_WIDTH / 2.0f + ICON_SIZE / 2.0f;

	int showCount = 0;

	m_cursorMagic = EnMagicType::None;

	/**1つずつ位置を計算している*/
	for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++)
	{
		EnMagicType magicType = static_cast<EnMagicType>(i);
		if (IsShowMagic(magicType) == false)
		{
			continue;
		}

		Vector3 pos;
		pos.x = firstX + showCount * ICON_SIZE;
		pos.y = LIST_POS_Y;
		pos.z = 0.0f;
		m_magicIconSprites[i].SetPosition(pos);
		m_magicIconSprites[i].Update();


		if (showCount == m_cursorIndex)
		{
			m_cursorMagic = magicType;
			m_redSelectCircle.SetPosition(pos);
			m_redSelectCircle.Update();
		}

		showCount++;
	}

	if (m_magicManager->IsMagicListOpen() == false) {
		return;
	}
	
	if (showCount == 0) {
		return;
	}

	if (m_cursorIndex >= showCount) {
		m_cursorIndex = showCount - 1;
	}

	bool isRightInput = g_pad[0]->IsTrigger(enButtonRB1);

	bool isLeftInput = g_pad[0]->IsTrigger(enButtonLB1);

	if (isRightInput || isLeftInput) {
		m_soundManager->PlaySE(EnSound::MagicSelectSlot);
	}

	if (isRightInput) {
		m_cursorIndex++;
		if (m_cursorIndex >= showCount) {
			m_cursorIndex = 0;
		}
	}

	if (isLeftInput) {
		m_cursorIndex--;
		if (m_cursorIndex <0) {
			m_cursorIndex = showCount - 1;
		}
	}

	if (g_pad[0]->IsTrigger(enButtonA) && m_cursorMagic != EnMagicType::None)
	{
		m_magicManager->SelectNowMagic(m_cursorMagic);
		m_soundManager->PlaySE(EnSound::MagicSelectSlot);
	}

}

void MagicListUI::Render(RenderContext& rc) 
{
	if (m_magicManager->IsMagicListOpen() == false) {
		return;
	}

	m_magicListBg.Draw(rc);

	for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++) {
		
		EnMagicType magicType = static_cast<EnMagicType>(i);
		if (IsShowMagic(magicType) == false)
		{
			continue;
		}
		/*アイコンを描くかどうかを上のifで判断している**/
		m_magicIconSprites[i].Draw(rc);
	}

	if (m_cursorMagic != EnMagicType::None)
	{
		m_redSelectCircle.Draw(rc);
	}

}

bool MagicListUI::IsShowMagic(EnMagicType magicType)const
{
	if (m_magicManager->CountMagic(magicType) == 0) {
		return false;
	}

	if (m_magicManager->IsThisSlot(magicType)) {
		return false;
	}
	return true;
}