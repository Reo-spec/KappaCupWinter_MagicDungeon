#pragma once
#include "Magic.h"
#include "SceneType.h"

class Player;
class MagicManager;
class PressAUI;
class ItemLogUI;
class SoundManager;

class TreasureChest:public IGameObject
{
public:

	TreasureChest() {};
	~TreasureChest() {};

	bool Start()override;
	void Update()override;

	void Render(RenderContext& rc)override;

	//Positionと魔法の中身とRotationと松明を渡す用
	void SetPosition(const Vector3& position);
	void SetRotation(const Quaternion& rotation);
	void SetContents(EnMagicType magicType);
	void SetTorch();

	/**セッター*/
	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	void SetPressA(PressAUI* pressAUI) { m_pressAUI = pressAUI; }

	/**開けたときに、手に入れたものをログに出すため*/
	void SetItemLog(ItemLogUI* itemLogUI) { m_itemLogUI = itemLogUI; }

	/**場面を教えてもらう（Map から）*/
	void SetScene(const EnScene scene) { m_scene = scene; }

	/**開けたときの音を鳴らすため（Map から）*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

protected:

private:
	EnMagicType m_magicType = EnMagicType::None;

	bool m_torch = false;
	bool m_openChest = false;

	Vector3 m_position;
	Quaternion m_rotation;

	ModelRender m_closeChestRender;
	ModelRender m_openChestRender;

	ModelRender m_chestCollisionRender;

	PhysicsStaticObject m_chestCollision;

	Player* m_player = nullptr;
	MagicManager* m_magicManager = nullptr;
	PressAUI* m_pressAUI = nullptr;
	ItemLogUI* m_itemLogUI = nullptr;
	SoundManager* m_soundManager = nullptr;

	/**今の場面。ゲームの場面のときだけ開けられる*/
	EnScene m_scene = EnScene::Start;
};

