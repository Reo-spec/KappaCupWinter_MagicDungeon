#pragma once

class MagicManager;
class Player;
class MagicSelectUI;
class HpBarUI;
class MagicListUI;
class PressAUI;
class TorchCountUI;
class ExplanationUI;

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

private:

	MagicManager* m_magicManager = nullptr;
	Player* m_player = nullptr;

	MagicSelectUI* m_magicSelectUI = nullptr;
	HpBarUI* m_hpBarUI = nullptr;
	MagicListUI* m_magicListUI = nullptr;
	PressAUI* m_pressAUI = nullptr;
	TorchCountUI* m_torchCountUI = nullptr;
	ExplanationUI* m_explanationUI = nullptr;

};
