#include "stdafx.h"
#include "SoundManager.h"

namespace
{
	/**聞く人からここまでは、そのままの大きさ*/
	static constexpr float SOUND_NEAR_DISTANCE = 300.0f;//TODO(仕様未定)

	/**聞く人からここまで離れたら聞こえない（間はまっすぐ小さくなる）*/
	static constexpr float SOUND_FAR_DISTANCE = 1500.0f;//TODO(仕様未定)

	/**ふつうの曲と速い曲を入れかえる時間（秒）*/
	static constexpr float BATTLE_FADE_TIME = 1.0f;//TODO(仕様未定)

	/**もどしている途中でまた見つかったときに、速い曲にする時間（秒）*/
	static constexpr float BATTLE_QUICK_FADE_TIME = 0.1f;

	/**最後の敵がいなくなってから、ふつうの曲にもどし始めるまでの時間（秒）*/
	static constexpr float BATTLE_END_WAIT_TIME = 3.0f;//TODO(仕様未定)

	/**クリアの BGM に変えるとき、ダンジョンの BGM を消していく時間（秒）*/
	static constexpr float CLEAR_FADE_TIME = 1.0f;//TODO(仕様未定)
}

SoundManager::SoundManager()
{
	/**最初はどの音もファイルなし・大きさはそのまま*/
	for (int i = 0; i < static_cast<int>(EnSound::Max); i++)
	{
		m_filePath[i] = nullptr;
		m_volume[i] = 1.0f;//TODO(仕様未定) 鳴らしてみて、音ごとに大きさをそろえる
	}

	/**最初はどの魔法も音なし*/
	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		for (int level = 0; level < MAX_MAGIC_LEVEL; level++)
		{
			m_magicSound[level][i] = EnSound::None;
		}
		m_magicHitSound[i] = EnSound::None;
	}

	//魔法を撃った音（Lv1 はプレイヤー、Lv2 は敵）
	m_filePath[static_cast<int>(EnSound::FireMagicLv1)] = "Assets/sound/Lv1_Magic_Fire.wav";
	m_filePath[static_cast<int>(EnSound::IceMagicLv1)] = "Assets/sound/Lv1_Magic_Frozen.wav";
	m_filePath[static_cast<int>(EnSound::ThunderMagicLv1)] = "Assets/sound/Lv1_Magic_Thunder.wav";
	m_filePath[static_cast<int>(EnSound::HealMagicLv1)] = "Assets/sound/Lv1_Magic_Heal.wav";
	m_filePath[static_cast<int>(EnSound::FireMagicLv2)] = "Assets/sound/Lv2_Magic_Fire.wav";
	m_filePath[static_cast<int>(EnSound::IceMagicLv2)] = "Assets/sound/Lv2_Magic_Frozen.wav";
	m_filePath[static_cast<int>(EnSound::ThunderMagicLv2)] = "Assets/sound/Lv2_Magic_Thunder.wav";

	m_magicSound[0][static_cast<int>(EnMagicType::Fire)] = EnSound::FireMagicLv1;
	m_magicSound[0][static_cast<int>(EnMagicType::Ice)] = EnSound::IceMagicLv1;
	m_magicSound[0][static_cast<int>(EnMagicType::Thunder)] = EnSound::ThunderMagicLv1;
	m_magicSound[0][static_cast<int>(EnMagicType::Heal)] = EnSound::HealMagicLv1;
	m_magicSound[1][static_cast<int>(EnMagicType::Fire)] = EnSound::FireMagicLv2;
	m_magicSound[1][static_cast<int>(EnMagicType::Ice)] = EnSound::IceMagicLv2;
	m_magicSound[1][static_cast<int>(EnMagicType::Thunder)] = EnSound::ThunderMagicLv2;

	//魔法が当たった音（炎は音なし）
	m_filePath[static_cast<int>(EnSound::IceHit)] = "Assets/sound/Reach_Frozen.wav";
	m_filePath[static_cast<int>(EnSound::ThunderHit)] = "Assets/sound/Reach_Thunder.wav";

	m_magicHitSound[static_cast<int>(EnMagicType::Ice)] = EnSound::IceHit;
	m_magicHitSound[static_cast<int>(EnMagicType::Thunder)] = EnSound::ThunderHit;

	//UI とメニューの音
	m_filePath[static_cast<int>(EnSound::MagicSelectSlot)] = "Assets/sound/Magic_Select_Slot.wav";
	m_filePath[static_cast<int>(EnSound::MagicRotateUI)] = "Assets/sound/Magic_Rotate_UI.wav";
	m_filePath[static_cast<int>(EnSound::MenuSelect)] = "Assets/sound/Menu_Select.wav";
	m_filePath[static_cast<int>(EnSound::MenuPressA)] = "Assets/sound/Menu_PressA.wav";

	//宝箱・ログ・ごほうび・HP の音
	m_filePath[static_cast<int>(EnSound::OpenChest)] = "Assets/sound/Open_Chest.wav";
	m_filePath[static_cast<int>(EnSound::OpenChestLight)] = "Assets/sound/Open_Chest_2.wav";
	m_filePath[static_cast<int>(EnSound::GetItem)] = "Assets/sound/Get_Item.wav";
	m_filePath[static_cast<int>(EnSound::CoolDownLvUp)] = "Assets/sound/Magic_CoolDown_LvUp.wav";
	m_filePath[static_cast<int>(EnSound::PlayerLowHp)] = "Assets/sound/Player_HP_Rate_Last.wav";
	/**元のファイルがとても小さい音（いちばん大きい所でも 0.2 くらい）なので、BGM に負けないよう大きくする（1 より大きくもできる）*/
	m_volume[static_cast<int>(EnSound::PlayerLowHp)] = 4.0f;//TODO(仕様未定)
	m_filePath[static_cast<int>(EnSound::PlayerDie)] = "Assets/sound/Player_Die.wav";
	m_volume[static_cast<int>(EnSound::PlayerDie)] = 1.8f;//TODO(仕様未定)
	m_filePath[static_cast<int>(EnSound::CantAction)] = "Assets/sound/Dont_Move.wav";

	//たいまつと足音の音
	m_filePath[static_cast<int>(EnSound::SetTorch)] = "Assets/sound/Set_Torch.wav";
	m_filePath[static_cast<int>(EnSound::TorchFire)] = "Assets/sound/First_Torch_Sound.wav";
	m_filePath[static_cast<int>(EnSound::TorchBurn)] = "Assets/sound/Second_Torch_Sound.wav";
	m_filePath[static_cast<int>(EnSound::Walk)] = "Assets/sound/Walk.wav";
	/**足音は、聞こえるか聞こえないかくらいにする*/
	m_volume[static_cast<int>(EnSound::Walk)] = 0.1f;//TODO(仕様未定)
	m_filePath[static_cast<int>(EnSound::Run)] = "Assets/sound/Run.wav";
	m_volume[static_cast<int>(EnSound::Run)] = 0.15f;//TODO(仕様未定)

	//BGM（効果音が聞こえるよう、少し小さくする）
	m_filePath[static_cast<int>(EnSound::DungeonBGM)] = "Assets/sound/Title_And_InGame_BGM.wav";
	m_volume[static_cast<int>(EnSound::DungeonBGM)] = 0.5f;//TODO(仕様未定)
	m_filePath[static_cast<int>(EnSound::BattleBGM)] = "Assets/sound/Battle_BGM.wav";
	m_volume[static_cast<int>(EnSound::BattleBGM)] = 0.5f;//TODO(仕様未定)
	m_filePath[static_cast<int>(EnSound::ClearBGM)] = "Assets/sound/Clear_BGM.wav";
	m_volume[static_cast<int>(EnSound::ClearBGM)] = 0.5f;//TODO(仕様未定)
}

SoundManager::~SoundManager()
{
	/**BGM はくり返し鳴っているので、Game が消えるとき（もう一度遊ぶとき）にいっしょに消す*/
	if (m_dungeonBGM != nullptr)
	{
		DeleteGO(m_dungeonBGM);
	}
	if (m_battleBGM != nullptr)
	{
		DeleteGO(m_battleBGM);
	}
	if (m_clearBGM != nullptr)
	{
		DeleteGO(m_clearBGM);
	}
}

void SoundManager::ResistSounds()
{
	/**音の種類の番号を、そのままエンジンの番号にする
	（もう一度遊ぶときにまた呼ばれても、エンジンは同じ番号を読み直さない）*/
	for (int i = 0; i < static_cast<int>(EnSound::Max); i++)
	{
		if (m_filePath[i] == nullptr)
		{
			continue;
		}
		g_soundEngine->ResistWaveFileBank(i, m_filePath[i]);
	}
}

void SoundManager::PlaySE(const EnSound sound)
{
	/**1 回だけの音は、鳴り終わったらエンジンが DeleteGO してくれるので、ポインタは持っておかない*/
	SoundSource* se = NewGO<SoundSource>(0);
	se->Init(static_cast<int>(sound));
	se->SetVolume(m_volume[static_cast<int>(sound)] * m_seVolume);
	se->Play(false);
}

void SoundManager::PlaySEAtPosition(const EnSound sound, const Vector3& position)
{
	float distanceRate = CalcDistanceRate(position);

	/**遠すぎて聞こえないなら、作らない*/
	if (distanceRate <= 0.0f)
	{
		return;
	}

	SoundSource* se = NewGO<SoundSource>(0);
	se->Init(static_cast<int>(sound));
	se->SetVolume(m_volume[static_cast<int>(sound)] * m_seVolume * distanceRate);
	se->Play(false);
}

SoundSource* SoundManager::PlayLoopSE(const EnSound sound)
{
	SoundSource* se = NewGO<SoundSource>(0);
	se->Init(static_cast<int>(sound));
	se->SetVolume(m_volume[static_cast<int>(sound)] * m_seVolume);
	se->Play(true);
	return se;
}

SoundSource* SoundManager::PlayLoopSEAtPosition(const EnSound sound, const Vector3& position)
{
	/**呼んだ側が DeleteGO するので、遠くて聞こえなくても作って返す*/
	float distanceRate = CalcDistanceRate(position);

	SoundSource* se = NewGO<SoundSource>(0);
	se->Init(static_cast<int>(sound));
	se->SetVolume(m_volume[static_cast<int>(sound)] * m_seVolume * distanceRate);
	se->Play(true);
	return se;
}

void SoundManager::PlayMagicSE(const EnMagicType magicType, const int level, const Vector3& position)
{
	EnSound sound = m_magicSound[level - 1][static_cast<int>(magicType)];
	if (sound == EnSound::None)
	{
		return;
	}
	PlaySEAtPosition(sound, position);
}

void SoundManager::PlayMagicHitSE(const EnMagicType magicType, const Vector3& position)
{
	EnSound sound = m_magicHitSound[static_cast<int>(magicType)];
	if (sound == EnSound::None)
	{
		return;
	}
	PlaySEAtPosition(sound, position);
}

void SoundManager::PlayDungeonBGM()
{
	/**2 曲を同時に鳴らし始め、音量だけで入れかえる。速い曲は最初は聞こえない*/
	m_dungeonBGM = PlayBGM(EnSound::DungeonBGM, 1.0f);
	m_battleBGM = PlayBGM(EnSound::BattleBGM, 0.0f);
}

void SoundManager::PlayClearBGM()
{
	m_isClearFade = true;
	m_clearFadeRate = 1.0f;
}

void SoundManager::UpdateBGM()
{
	if (m_isClearFade)
	{
		UpdateClearFade();
		return;
	}

	if (m_dungeonBGM == nullptr)
	{
		return;
	}

	UpdateBattleRate();

	/**ふつうの曲と速い曲の音量を、足して 1 になるように入れかえる*/
	SetBGMRate(m_dungeonBGM, EnSound::DungeonBGM, 1.0f - m_battleRate);
	SetBGMRate(m_battleBGM, EnSound::BattleBGM, m_battleRate);
}

void SoundManager::UpdateBattleRate()
{
	const float deltaTime = g_gameTime->GetFrameDeltaTime();

	if (m_isEnemyFound)
	{
		/**もどし始めたあと（待つ時間が終わって、まだ速い曲が残っている）にまた見つかったら、すぐに切りかえる*/
		if (m_battleEndTimer <= 0.0f && m_battleRate > 0.0f)
		{
			m_isQuickFade = true;
		}

		/**見つかっている間は、待つ時間をずっと最初にもどしておく*/
		m_battleEndTimer = BATTLE_END_WAIT_TIME;
	}
	else if (m_battleEndTimer > 0.0f)
	{
		m_battleEndTimer -= deltaTime;
	}

	/**待つ時間が残っている間は速い曲へ、終わったらふつうの曲へ近づける*/
	if (m_battleEndTimer > 0.0f)
	{
		float fadeTime = BATTLE_FADE_TIME;
		if (m_isQuickFade)
		{
			fadeTime = BATTLE_QUICK_FADE_TIME;
		}

		m_battleRate += deltaTime / fadeTime;
		if (m_battleRate >= 1.0f)
		{
			m_battleRate = 1.0f;
			m_isQuickFade = false;
		}
	}
	else
	{
		m_battleRate -= deltaTime / BATTLE_FADE_TIME;
		if (m_battleRate <= 0.0f)
		{
			m_battleRate = 0.0f;
		}
	}
}

void SoundManager::UpdateClearFade()
{
	/**もうクリアの曲になっていたら、何もしない*/
	if (m_clearBGM != nullptr)
	{
		return;
	}

	m_clearFadeRate -= g_gameTime->GetFrameDeltaTime() / CLEAR_FADE_TIME;

	if (m_clearFadeRate > 0.0f)
	{
		/**今の入れかえの割合のまま、2 曲とも小さくしていく*/
		SetBGMRate(m_dungeonBGM, EnSound::DungeonBGM, (1.0f - m_battleRate) * m_clearFadeRate);
		SetBGMRate(m_battleBGM, EnSound::BattleBGM, m_battleRate * m_clearFadeRate);
		return;
	}

	/**消えきったら、ダンジョンの曲を止めて、クリアの曲を鳴らし始める*/
	if (m_dungeonBGM != nullptr)
	{
		DeleteGO(m_dungeonBGM);
		m_dungeonBGM = nullptr;
	}
	if (m_battleBGM != nullptr)
	{
		DeleteGO(m_battleBGM);
		m_battleBGM = nullptr;
	}
	m_clearBGM = PlayBGM(EnSound::ClearBGM, 1.0f);
}

SoundSource* SoundManager::PlayBGM(const EnSound sound, const float rate)
{
	SoundSource* bgm = NewGO<SoundSource>(0);
	bgm->Init(static_cast<int>(sound));
	SetBGMRate(bgm, sound, rate);
	bgm->Play(true);
	return bgm;
}

void SoundManager::SetBGMRate(SoundSource* bgm, const EnSound sound, const float rate)
{
	if (bgm == nullptr)
	{
		return;
	}
	bgm->SetVolume(m_volume[static_cast<int>(sound)] * m_bgmVolume * rate);
}

float SoundManager::CalcDistanceRate(const Vector3& position)const
{
	Vector3 diff = position - m_listenerPosition;
	float distance = diff.Length();

	if (distance <= SOUND_NEAR_DISTANCE)
	{
		return 1.0f;
	}
	if (distance >= SOUND_FAR_DISTANCE)
	{
		return 0.0f;
	}

	/**近い所の 1 から、遠い所の 0 まで、まっすぐ小さくする*/
	return 1.0f - (distance - SOUND_NEAR_DISTANCE) / (SOUND_FAR_DISTANCE - SOUND_NEAR_DISTANCE);
}
