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
		for (int level = 0; level < MAX_MAGIC_LEVEL; level++)
		{
			m_effectPath[level][i] = nullptr;
			m_hitEffectPath[level][i] = nullptr;
		}
	}

	//石の魔法のステータス
	//TODO(仕様未定) 石の数値
	m_modelPath[static_cast<int>(EnMagicType::Stone)] = "Assets/modelData/stoneMagic.tkm";
	m_iconPath[static_cast<int>(EnMagicType::Stone)] = "Assets/MagicIcon/Rock.dds";
	m_baseStatus[0][static_cast<int>(EnMagicType::Stone)].m_magicType = EnMagicType::Stone;
	m_baseStatus[0][static_cast<int>(EnMagicType::Stone)].m_moveSpeed = 1500.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Stone)].m_maxCoolDown = 2.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Stone)].m_maxLifeTime = 0.8f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Stone)].m_attackValue = 30;

	//炎の魔法のステータス
	// TODO(仕様未定) 炎の数値
	m_modelPath[static_cast<int>(EnMagicType::Fire)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Fire)] = "Assets/MagicIcon/FireIcon_circle.dds";
	m_effectPath[0][static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireMagicLv1.efk";
	m_hitEffectPath[0][static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireHitLv1.efk";
	m_baseStatus[0][static_cast<int>(EnMagicType::Fire)].m_magicType = EnMagicType::Fire;
	m_baseStatus[0][static_cast<int>(EnMagicType::Fire)].m_moveSpeed = 1000.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Fire)].m_maxCoolDown = 2.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Fire)].m_maxLifeTime = 3.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Fire)].m_attackValue = 50;

	//氷の魔法のステータス
	//TODO(仕様未定)
	m_modelPath[static_cast<int>(EnMagicType::Ice)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Ice)] = "Assets/MagicIcon/Ice_circle.dds";
	m_effectPath[0][static_cast<int>(EnMagicType::Ice)] = u"Assets/effect/iceMagicLv1.efk";
	m_hitEffectPath[0][static_cast<int>(EnMagicType::Ice)] = u"Assets/effect/iceHitLv1.efk";
	m_baseStatus[0][static_cast<int>(EnMagicType::Ice)].m_magicType = EnMagicType::Ice;
	m_baseStatus[0][static_cast<int>(EnMagicType::Ice)].m_moveSpeed = 900.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Ice)].m_maxCoolDown = 2.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Ice)].m_maxLifeTime = 3.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Ice)].m_attackValue = 45;

	//雷の魔法のステータス
	//TODO(仕様未定)
	m_modelPath[static_cast<int>(EnMagicType::Thunder)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Thunder)] = "Assets/MagicIcon/Thunder_circle.dds";
	m_effectPath[0][static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderMagicLv1.efk";
	m_hitEffectPath[0][static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderHitLv1.efk";
	m_baseStatus[0][static_cast<int>(EnMagicType::Thunder)].m_magicType = EnMagicType::Thunder;
	m_baseStatus[0][static_cast<int>(EnMagicType::Thunder)].m_moveSpeed = 900.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Thunder)].m_maxCoolDown = 1.5f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Thunder)].m_maxLifeTime = 3.0f;
	m_baseStatus[0][static_cast<int>(EnMagicType::Thunder)].m_attackValue = 45;

	//回復魔法のステータス
	m_modelPath[static_cast<int>(EnMagicType::Heal)] = nullptr;
	m_iconPath[static_cast<int>(EnMagicType::Heal)] = "Assets/MagicIcon/Heal_circle.dds";
	m_effectPath[0][static_cast<int>(EnMagicType::Heal)]= u"Assets/effect/healMagicLv1.efk";
	m_healStatus.m_maxCoolDown = 5.0f;
	m_healStatus.healRate = 0.2f;

	/**ここからレベル2（敵が使う）。ダメージは Lv1 の 1.5 倍で、ほかの数値は Lv1 と同じ*/
	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		m_baseStatus[0][i].m_level = 1;
		m_baseStatus[1][i] = m_baseStatus[0][i];
		m_baseStatus[1][i].m_level = 2;
	}

	//炎のレベル2：弾はそのまま、燃える間隔が短くなる
	//TODO(仕様未定) β版の仮の数値
	m_effectPath[1][static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireMagicLv2.efk";
	m_hitEffectPath[1][static_cast<int>(EnMagicType::Fire)] = u"Assets/effect/fireHitLv2.efk";
	m_baseStatus[1][static_cast<int>(EnMagicType::Fire)].m_attackValue = 75;

	//氷のレベル2：弾を撃たず、敵のまわりに範囲攻撃
	//TODO(仕様未定) β版の仮の数値
	m_effectPath[1][static_cast<int>(EnMagicType::Ice)] = u"Assets/effect/iceAreaLv2.efk";
	m_baseStatus[1][static_cast<int>(EnMagicType::Ice)].m_attackValue = 68;

	//雷のレベル2：一瞬のビーム
	//TODO(仕様未定) β版の仮の数値
	m_effectPath[1][static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderBeamLv2.efk";
	m_hitEffectPath[1][static_cast<int>(EnMagicType::Thunder)] = u"Assets/effect/thunderHitLv2.efk";
	m_baseStatus[1][static_cast<int>(EnMagicType::Thunder)].m_attackValue = 68;

}

void MagicManager::ResistEffects()
{
	for (int level = 1; level <= MAX_MAGIC_LEVEL; level++) {
		for (int i = 0;i < static_cast<int>(EnMagicType::Max);i++) {
			const EnMagicType magicType = static_cast<EnMagicType>(i);
			if (m_effectPath[level - 1][i] != nullptr) {
				EffectEngine::GetInstance()->ResistEffect(GetMagicEffectNumber(magicType, level), m_effectPath[level - 1][i]);
			}

			if (m_hitEffectPath[level - 1][i] != nullptr) {
				EffectEngine::GetInstance()->ResistEffect(GetMagicHitEffectNumber(magicType, level), m_hitEffectPath[level - 1][i]);
			}
		}
	}

	/**雷のレベル2の、ためている間に出す予告の線*/
	EffectEngine::GetInstance()->ResistEffect(THUNDER_WARN_EFFECT_NUMBER, u"Assets/effect/thunderWarnLine.efk");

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
		maxCoolDown = m_baseStatus[0][static_cast<int>(magicType)].m_maxCoolDown - m_coolDownReduceTime[static_cast<int>(magicType)];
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
	m_coolDownTimer[static_cast<int>(magicType)] = m_baseStatus[0][static_cast<int>(magicType)].m_maxCoolDown - m_coolDownReduceTime[static_cast<int>(magicType)];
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