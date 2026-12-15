#include "stdafx.h"
#include "MagicManager.h"

namespace
{
	static constexpr int NOT_FOUND_SLOT = -1;

	/**ごほうびでクールダウンを縮められるのは、1 つの魔法につきここまで（秒）*/
	static constexpr float MAX_COOL_DOWN_REDUCE_TIME = 1.0f;
}

MagicManager::MagicManager() 
{
	
	for (int i = 0;i < 3;i++)
	{
		m_magicSlot[i] = EnMagicType::None;
	}

	//クールダウンの残り時間を全部 0 にする（最初からすぐ撃てるように）
	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		m_coolDownTimer[i] = 0.0f;

		/**最初はどの魔法もクールダウンを縮めていない*/
		m_coolDownReduceTime[i] = 0.0f;

		/**最初はどの魔法もエフェクトなし*/
		m_effectPath[i] = nullptr;
		m_hitEffectPath[i] = nullptr;
	}

	//石の魔法のステータス
	//TODO(仕様未定) 石の数値
	m_modelPath[static_cast<int>(EnMagicType::Stone)] = "Assets/modelData/stoneMagic.tkm";
	m_iconPath[static_cast<int>(EnMagicType::Stone)] = "Assets/MagicIcon/Rock.dds";
	m_baseStatus[static_cast<int>(EnMagicType::Stone)].m_magicType = EnMagicType::Stone;
	m_baseStatus[static_cast<int>(EnMagicType::Stone)].m_moveSpeed = 1500.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Stone)].m_maxCoolDown = 2.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Stone)].m_maxLifeTime = 0.8f;
	m_baseStatus[static_cast<int>(EnMagicType::Stone)].m_attackValue = 30;

	//炎の魔法のステータス
	// TODO(仕様未定) 炎の数値
	m_modelPath[static_cast<int>(EnMagicType::Fire)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Fire)] = "Assets/MagicIcon/FireIcon_circle.dds";
	m_effectPath[static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireMagic.efk";
	m_hitEffectPath[static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireHit.efk";
	m_baseStatus[static_cast<int>(EnMagicType::Fire)].m_magicType = EnMagicType::Fire;
	m_baseStatus[static_cast<int>(EnMagicType::Fire)].m_moveSpeed = 1000.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Fire)].m_maxCoolDown = 2.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Fire)].m_maxLifeTime = 3.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Fire)].m_attackValue = 50;

	//氷の魔法のステータス
	//TODO(仕様未定)
	m_modelPath[static_cast<int>(EnMagicType::Ice)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Ice)] = "Assets/MagicIcon/Ice_circle.dds";
	m_effectPath[static_cast<int>(EnMagicType::Ice)] = u"Assets/effect/iceMagic.efk";
	m_hitEffectPath[static_cast<int>(EnMagicType::Ice)] = u"Assets/effect/iceHit.efk";
	m_baseStatus[static_cast<int>(EnMagicType::Ice)].m_magicType = EnMagicType::Ice;
	m_baseStatus[static_cast<int>(EnMagicType::Ice)].m_moveSpeed = 900.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Ice)].m_maxCoolDown = 2.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Ice)].m_maxLifeTime = 3.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Ice)].m_attackValue = 45;

	//雷の魔法のステータス
	//TODO(仕様未定)
	m_modelPath[static_cast<int>(EnMagicType::Thunder)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Thunder)] = "Assets/MagicIcon/Thunder_circle.dds";
	m_effectPath[static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderMagic.efk";
	m_hitEffectPath[static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderHit.efk";
	m_baseStatus[static_cast<int>(EnMagicType::Thunder)].m_magicType = EnMagicType::Thunder;
	m_baseStatus[static_cast<int>(EnMagicType::Thunder)].m_moveSpeed = 900.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Thunder)].m_maxCoolDown = 1.5f;
	m_baseStatus[static_cast<int>(EnMagicType::Thunder)].m_maxLifeTime = 3.0f;
	m_baseStatus[static_cast<int>(EnMagicType::Thunder)].m_attackValue = 45;

	//回復魔法のステータス
	m_modelPath[static_cast<int>(EnMagicType::Heal)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Heal)] = "Assets/MagicIcon/Heal_circle.dds";
	m_effectPath[static_cast<int>(EnMagicType::Heal)]= u"Assets/effect/healMagic.efk";
	m_healStatus.m_maxCoolDown = 5.0f;
	m_healStatus.healRate = 0.2f;

}

void MagicManager::ResistEffects()
{
	for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++) {
		const EnMagicType magicType = static_cast<EnMagicType>(i);
		if (m_effectPath[i] != nullptr) {
			EffectEngine::GetInstance()->ResistEffect(GetMagicEffectNumber(magicType), m_effectPath[i]);
		}
		
		if(m_hitEffectPath[i] != nullptr){
			EffectEngine::GetInstance()->ResistEffect(GetMagicHitEffectNumber(magicType), m_hitEffectPath[i]);
		}
	}

}

//空いている１番前のスロットを探して一覧にいれる
void MagicManager::AddMagic(EnMagicType magicType) 
{
	m_magicTypes.push_back(magicType);

	for (int i = 0;i < 3;i++) 
	{
		if (m_magicSlot[i] == EnMagicType::None) 
		{
			//もらった魔法(引数)を入れる
			m_magicSlot[i] = magicType;

			return;
		}
	}

}

void MagicManager::SelectNowMagic(const EnMagicType magicType)
{
	int foundSlot = NOT_FOUND_SLOT;

	for (int i = 0;i < 3;i++)
	{
		if (m_magicSlot[i] == magicType)
		{
			foundSlot = i;
			break;
		}
	}

	if (foundSlot != NOT_FOUND_SLOT) 
	{
		const EnMagicType tempMagic = m_magicSlot[m_selectedSlot];
		m_magicSlot[m_selectedSlot] = m_magicSlot[foundSlot];
		m_magicSlot[foundSlot] = tempMagic;
	}
	else 
	{
		m_magicSlot[m_selectedSlot] = magicType;
	}
}

bool MagicManager::HasAnyMagic()const 
{
	for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++) 
	{
		EnMagicType magicType = static_cast<EnMagicType>(i);
		if (CountMagic(magicType)) 
		{
			return true;
		}
	}
	return false;
}

bool MagicManager::IsThisSlot(const EnMagicType magicType)const
{


	for (int i = 0;i < 3;i++)
	{
		if (m_magicSlot[i] == magicType)
		{
			return true;
		}
	}

	return false;
}


void MagicManager::CoolDownLimit() 
{

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	for (int i = 0; i < static_cast<int>(EnMagicType::Max);i++) {
		/**残り時間をフレーム分を減らす*/
		m_coolDownTimer[i] -= deltaTime;

		/**クールダウンの減少で0になったら止める*/
		if (m_coolDownTimer[i] <= 0.0f) {
			m_coolDownTimer[i] = 0.0f;
		}
	}
}

bool MagicManager::IsReady(EnMagicType magicType)const {

	/**その魔法の残り時間を取り出す*/
	float coolDownTimer = m_coolDownTimer[static_cast<int>(magicType)];

	/**残り時間が0以下なら撃てる*/
	return coolDownTimer <= 0.0f;
}


float MagicManager::GetCoolDownRate(EnMagicType magicType)const 
{
	float coolDownTimer = m_coolDownTimer[static_cast<int>(magicType)];

	if (coolDownTimer <= 0.0f) {
		return 1.0f;
	}

	/**その魔法の最大待ち時間を取り出す*/
	float maxCoolDown = 0.0f;
	if (magicType == EnMagicType::Heal) {
		maxCoolDown = m_healStatus.m_maxCoolDown;
	}
	else {
		/**ごほうびで縮めた分を引いた長さ（UseMagic で入れた長さと同じにする）*/
		maxCoolDown = m_baseStatus[static_cast<int>(magicType)].m_maxCoolDown - m_coolDownReduceTime[static_cast<int>(magicType)];
	}

	/**残り割合を1から引いて、進んだ割合で計算する*/
	return 1.0f - coolDownTimer / maxCoolDown;
}


void MagicManager::UseMagic(EnMagicType magicType) 
{
	if (magicType == EnMagicType::Heal) {
		m_coolDownTimer[static_cast<int>(magicType)] = m_healStatus.m_maxCoolDown;

		return;
	}


	/**ごほうびで縮めた分を引いた長さを入れる*/
	m_coolDownTimer[static_cast<int>(magicType)] = m_baseStatus[static_cast<int>(magicType)].m_maxCoolDown - m_coolDownReduceTime[static_cast<int>(magicType)];
}

void MagicManager::ReduceCoolDown(const EnMagicType magicType, const float reduceTime)
{
	m_coolDownReduceTime[static_cast<int>(magicType)] += reduceTime;

	/**1 秒より多くは縮めない（もう 1 秒縮んでいる魔法が選ばれたら、ごほうびはむだになる）*/
	if (m_coolDownReduceTime[static_cast<int>(magicType)] > MAX_COOL_DOWN_REDUCE_TIME)
	{
		m_coolDownReduceTime[static_cast<int>(magicType)] = MAX_COOL_DOWN_REDUCE_TIME;
	}
}

bool MagicManager::IsCoolDownReduceMax(const EnMagicType magicType)const
{
	return m_coolDownReduceTime[static_cast<int>(magicType)] >= MAX_COOL_DOWN_REDUCE_TIME;
}


//β版に実装予定の魔法のレベル用に個数を数えている関数
int MagicManager::CountMagic(EnMagicType magicType)const 
{
	/**ここの関数のイメージは一旦前部データをいれてそこから全部見て何個入っているかを判断する関数*/

	int LevelCount = 0;

	for (int i = 0;i < m_magicTypes.size();i++) 
	{
		if (m_magicTypes[i] == magicType)
		{
			LevelCount++;
		}
	}

	return LevelCount;
}

void MagicManager::UseTorch() 
{
	if (m_torchCount > 0) {
		m_torchCount--;
	}
}