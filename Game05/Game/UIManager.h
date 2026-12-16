#pragma once
#include "SceneType.h"

class MagicManager;
class Player;
class SoundManager;
class MagicSelectUI;
class HpBarUI;
class MagicListUI;
class PressAUI;
class TorchCountUI;
class ExplanationUI;
class ItemLogUI;
class RewardGlowUI;

class UIManager:public IGameObject
{
public:

	UIManager();
	~UIManager();

	void Update()override;

	void Render(RenderContext& rc)override;

	void SetMagicManager(MagicManager* magicManager);
	void SetPlayer(Player* player);
	/**音の係を、音を鳴らす UI（魔法の一覧・回転 UI・ログ）に渡す*/
	void SetSoundManager(SoundManager* soundManager);

	/**ポインタで返す*/
	PressAUI* GetPressA()const { return m_pressAUI; }

	/**手に入れたもののログを、ポインタで返す（宝箱に渡すため）*/
	ItemLogUI* GetItemLog()const { return m_itemLogUI; }

	/**敵を倒したごほうびの「ふわっ」を、ポインタで返す（KillReward に渡すため）*/
	RewardGlowUI* GetRewardGlow()const { return m_rewardGlowUI; }

	/**場面を教えてもらう。ゲームの場面になったら UI を見せる*/
	void SetScene(const EnScene scene);

private:

	/**UI をすべて止める（見えなくなり、入力も受けない）*/
	void HideUI();

	/**止めた UI をすべて動かす*/
	void ShowUI();

	/**今の場面*/
	EnScene m_scene = EnScene::Start;

	/**UI を止めているか*/
	bool m_isHideUI = false;

	MagicManager* m_magicManager = nullptr;
	Player* m_player = nullptr;

	MagicSelectUI* m_magicSelectUI = nullptr;
	HpBarUI* m_hpBarUI = nullptr;
	MagicListUI* m_magicListUI = nullptr;
	PressAUI* m_pressAUI = nullptr;
	TorchCountUI* m_torchCountUI = nullptr;
	ExplanationUI* m_explanationUI = nullptr;
	ItemLogUI* m_itemLogUI = nullptr;
	RewardGlowUI* m_rewardGlowUI = nullptr;

};
