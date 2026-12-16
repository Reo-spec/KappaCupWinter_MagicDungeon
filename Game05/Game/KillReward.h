#pragma once

class PlayRecord;
class MagicManager;
class ItemLogUI;
class RewardGlowUI;
class SoundManager;

/**
 * 敵を倒したごほうびの係
 * 倒した数が 5 体ふえるごとに、持っている魔法（炎・氷・雷）からランダムで 1 つ選んで、クールダウンを縮める
 * IGameObject ではない。Game がメンバ変数で本体を持ち、Game::Update が毎フレーム Update を呼ぶ
 */
class KillReward
{
public:

	KillReward();

	/**倒した数を見て、5 体ふえていたらごほうびを出す*/
	void Update();

	void SetPlayRecord(const PlayRecord* playRecord) { m_playRecord = playRecord; }

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	void SetItemLog(ItemLogUI* itemLog) { m_itemLog = itemLog; }

	void SetRewardGlow(RewardGlowUI* rewardGlow) { m_rewardGlow = rewardGlow; }

	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

private:

	/**ランダムで 1 つ選んでクールダウンを縮め、ログと「ふわっ」を出す*/
	void GiveReward();

	/**倒した数を読む*/
	const PlayRecord* m_playRecord = nullptr;

	/**クールダウンを縮めてもらう*/
	MagicManager* m_magicManager = nullptr;

	/**どの魔法が短くなったかを出す*/
	ItemLogUI* m_itemLog = nullptr;

	/**画面全体の「ふわっ」*/
	RewardGlowUI* m_rewardGlow = nullptr;

	/**クールダウンが短くなった音を鳴らす*/
	SoundManager* m_soundManager = nullptr;

	/**今までにごほうびを出した回数（候補がなくて何も起きなかった回も数える）*/
	int m_rewardCount = 0;

};
