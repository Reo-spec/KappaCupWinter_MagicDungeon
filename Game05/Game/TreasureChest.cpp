#include "stdafx.h"
#include "DebugLoadTimePanel.h"
#include "TreasureChest.h"
#include "Player.h"
#include "MagicManager.h"
#include "PressAUI.h"
#include "ItemLogUI.h"
#include "SoundManager.h"

namespace
{
	//宝箱とプレイヤーの距離
	static constexpr float OPEN_DISTANCE = 100.0f;//TODO仕様未定

	static constexpr int TORCH_COUNT = 10;//TODO(仕様未定)

	/**PRESS (A) を出す高さ（宝箱の床からの高さ。宝箱の高さは 76 くらい）*/
	static constexpr float PRESSA_HEIGHT = 110.0f;//TODO(仕様未定)

	static constexpr int OPEN_EFFECT_NUMBER = static_cast<int>(EnMagicType::Max) * 2 + 1;

}


bool TreasureChest::Start() 
{
	g_loadTimePanel.BeginSum("  TreasureChest::Start");
	m_closeChestRender.Init("Assets/modelData/treasureChest.tkm");
	m_openChestRender.Init("Assets/modelData/treasureChestOpen.tkm");

	m_chestCollisionRender.Init("Assets/modelData/treasureChestCol.tkm");

	//宝箱のモデルのPositionを設定
	m_closeChestRender.SetPosition(m_position);
	m_openChestRender.SetPosition(m_position);

	//宝箱のRotationを設定
	m_closeChestRender.SetRotation(m_rotation);
	m_openChestRender.SetRotation(m_rotation);

	//宝箱の当たり判定の場所を設定する
	m_chestCollisionRender.SetPosition(m_position);
	m_chestCollisionRender.SetRotation(m_rotation);

	m_closeChestRender.Update();
	m_openChestRender.Update();

	m_chestCollisionRender.Update();

	m_chestCollision.CreateFromModel(m_chestCollisionRender.GetModel(), m_chestCollisionRender.GetModel().GetWorldMatrix());

	EffectEngine::GetInstance()->ResistEffect(OPEN_EFFECT_NUMBER, u"Assets/effect/chestOpen.efk");

	//仕方なくFindGOを採用βで変更の可能性もある
	m_player = FindGO<Player>("player");

	g_loadTimePanel.EndSum("  TreasureChest::Start");
	return true ;
}

void TreasureChest::SetPosition(const Vector3& position)
{
	m_position = position;
}

void TreasureChest::SetRotation(const Quaternion& rotation) 
{
	m_rotation = rotation;
}

void TreasureChest::SetContents(EnMagicType magicType) 
{
	m_magicType = magicType;
}


void TreasureChest::SetTorch() 
{
	m_torch = true;
}

void TreasureChest::Update()
{
	/**スタート画面の A（ゲームスタート）で開かないよう、ゲームの場面のときだけ開けられる*/
	if (m_scene != EnScene::Play) {
		return;
	}

	if (m_player == nullptr) {
		return;
	}
	
	if (m_openChest == true) {
		return;
	}

	Vector3 target = m_player->GetPosition() - m_position;
	float diff = target.Length();

	if (m_magicManager != nullptr && m_magicManager->IsMagicListOpen()) {
		return;
	}

	if (diff < OPEN_DISTANCE && m_pressAUI != nullptr) 
	{
		/**宝箱の上の「世界の座標」を渡す*/
		Vector3 pressAPosition = m_position;
		pressAPosition.y += PRESSA_HEIGHT;
		m_pressAUI->ShowPressA(pressAPosition);
	}

	if (diff < OPEN_DISTANCE && g_pad[0]->IsTrigger(enButtonA)) {
		m_openChest = true;

		EffectEmitter* openEffect = NewGO<EffectEmitter>(0);
		openEffect->Init(OPEN_EFFECT_NUMBER);
		openEffect->SetPosition(m_position);
		openEffect->Play();

		/**ふたが開く音と、光の音をいっしょに鳴らす*/
		m_soundManager->PlaySE(EnSound::OpenChest);
		m_soundManager->PlaySE(EnSound::OpenChestLight);

		if (m_torch == true) {
			
			if (m_magicManager == nullptr) 
			{
				return;
			}
			
			m_magicManager->AddTorch(TORCH_COUNT);
			K2_LOG("たいまつの宝箱を開けた\n");

			if (m_itemLogUI != nullptr)
			{
				m_itemLogUI->AddTorchLog(TORCH_COUNT);
			}


		}
		else {
			
			if (m_magicManager == nullptr) {
				return;
			}

			m_magicManager->AddMagic(m_magicType);
			K2_LOG("魔法を手に入れた:%d\n", static_cast<int>(m_magicType));

			if (m_itemLogUI != nullptr)
			{
				m_itemLogUI->AddMagicLog(m_magicType);
			}
			K2_LOG("スロット0に魔法をセットした:%d\n", static_cast<int>(m_magicManager->GetNumberISlot(0)));
		}
	}

}

void TreasureChest::Render(RenderContext& rc) 
{

	if (m_openChest == true) {
		m_openChestRender.Draw(rc);
	}
	else {
		m_closeChestRender.Draw(rc);
	}
	
}