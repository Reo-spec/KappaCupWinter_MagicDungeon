#pragma once

class MagicManager;
class Player;
class MagicSelectUI;
class HpBarUI;
class MagicListUI;
class PressAUI;
class TorchCountUI;
class ExplanationUI;
class ItemLogUI;

class UIManager:public IGameObject
{
public:

	UIManager();
	~UIManager();

	void Update()override;

	void Render(RenderContext& rc)override;

	void SetMagicManager(MagicManager* magicManager);
	void SetPlayer(Player* player);

	/**ポインタで返す*/
	PressAUI* GetPressA()const { return m_pressAUI; }

	/**手に入れたもののログを、ポインタで返す（宝箱に渡すため）*/
	ItemLogUI* GetItemLog()const { return m_itemLogUI; }

private:

	MagicManager* m_magicManager = nullptr;
	Player* m_player = nullptr;

	MagicSelectUI* m_magicSelectUI = nullptr;
	HpBarUI* m_hpBarUI = nullptr;
	MagicListUI* m_magicListUI = nullptr;
	PressAUI* m_pressAUI = nullptr;
	TorchCountUI* m_torchCountUI = nullptr;
	ExplanationUI* m_explanationUI = nullptr;
	ItemLogUI* m_itemLogUI = nullptr;

};
