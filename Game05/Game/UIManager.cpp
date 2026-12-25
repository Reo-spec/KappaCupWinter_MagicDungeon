#include "stdafx.h"
#include "UIManager.h"
#include "MagicSelectUI.h"
#include "HpBarUI.h"
#include "MagicListUI.h"
#include "PressAUI.h"
#include "TorchCountUI.h"
#include "ExplanationUI.h"
#include "ItemLogUI.h"
#include "RewardGlowUI.h"

UIManager::UIManager()
{
	/**「ふわっ」はほかの UI より下に重ねたいので、いちばん先に作る（先に作ったものから描かれる）*/
	m_rewardGlowUI = NewGO<RewardGlowUI>(0, "rewardGlowUI");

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
	DeleteGO(m_rewardGlowUI);
}

void UIManager::Update()
{
	/**スタート画面とカメラが引く間は、UI を見せない。
	UI の Start（絵の読み込み）がすんでから止めたいので、Update で止める*/
	if (m_scene != EnScene::Play && m_scene != EnScene::Pause && m_isHideUI == false)
	{
		HideUI();
	}
}

void UIManager::SetScene(const EnScene scene)
{
	m_scene = scene;

	/**ポーズ中は UI を見せたまま、入力を受ける UI（魔法の輪・魔法の一覧）だけ止める*/
	m_magicSelectUI->SetPause(scene == EnScene::Pause);
	m_magicListUI->SetPause(scene == EnScene::Pause);

	/**UI は、カメラが引き終わってゲームが始まってから見せる*/
	if (m_scene == EnScene::Play && m_isHideUI)
	{
		ShowUI();
	}
}

void UIManager::HideUI()
{
	m_magicSelectUI->Deactivate();
	m_hpBarUI->Deactivate();
	m_magicListUI->Deactivate();
	m_pressAUI->Deactivate();
	m_torchCountUI->Deactivate();
	m_explanationUI->Deactivate();
	m_itemLogUI->Deactivate();
	m_rewardGlowUI->Deactivate();

	m_isHideUI = true;
}

void UIManager::ShowUI()
{
	m_magicSelectUI->Activate();
	m_hpBarUI->Activate();
	m_magicListUI->Activate();
	m_pressAUI->Activate();
	m_torchCountUI->Activate();
	m_explanationUI->Activate();
	m_itemLogUI->Activate();
	m_rewardGlowUI->Activate();

	m_isHideUI = false;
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

void UIManager::SetSoundManager(SoundManager* soundManager)
{
	m_magicListUI->SetSoundManager(soundManager);
	m_magicSelectUI->SetSoundManager(soundManager);
	m_itemLogUI->SetSoundManager(soundManager);
}

void UIManager::SetPlayer(Player* player)
{
	m_player = player;
	m_hpBarUI->SetPlayer(m_player);
}
