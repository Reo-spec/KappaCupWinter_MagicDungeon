#include "stdafx.h"
#include "UIManager.h"
#include "MagicSelectUI.h"
#include "HpBarUI.h"
#include "MagicListUI.h"
#include "PressAUI.h"
#include "TorchCountUI.h"
#include "ExplanationUI.h"
#include "ItemLogUI.h"

UIManager::UIManager()
{
	m_magicSelectUI = NewGO<MagicSelectUI>(0, "magicSelectUI");
	m_hpBarUI = NewGO<HpBarUI>(0, "hpBarUI");
	m_magicListUI = NewGO<MagicListUI>(0, "magicListUI");
	m_pressAUI = NewGO<PressAUI>(0, "pressAUI");
	m_torchCountUI = NewGO<TorchCountUI>(0, "torchCountUI");
	m_explanationUI = NewGO<ExplanationUI>(0, "explanationUI");
	m_itemLogUI = NewGO<ItemLogUI>(0, "itemLogUI");
}

UIManager::~UIManager()
{
	DeleteGO(m_magicSelectUI);
	DeleteGO(m_hpBarUI);
	DeleteGO(m_magicListUI);
	DeleteGO(m_pressAUI);
	DeleteGO(m_torchCountUI);
	DeleteGO(m_explanationUI);
	DeleteGO(m_itemLogUI);
}

void UIManager::Update()
{
}

void UIManager::Render(RenderContext& rc)
{
}

void UIManager::SetMagicManager(MagicManager* magicManager)
{
	m_magicManager = magicManager;
	m_magicSelectUI->SetMagicManager(m_magicManager);
	m_magicListUI->SetMagicManager(m_magicManager);
	m_torchCountUI->SetMagicManager(m_magicManager);
}

void UIManager::SetPlayer(Player* player)
{
	m_player = player;
	m_hpBarUI->SetPlayer(m_player);
}
