#pragma once
#include "EnemyType.h"
#include "SceneType.h"


/**宝箱に渡すためだけに使う*/
class MagicManager;
/**敵に渡すためだけに使う*/
class Player;

/**消すときに使う*/
class IEnemy;
class TreasureChest;

class FloorTorch;
class PressAUI;
class ItemLogUI;
/**敵に渡すためだけに使う*/
class PlayRecord;
/**敵と宝箱に渡すためだけに使う*/
class SoundManager;

class Map :public IGameObject
{
public:
	Map();
	~Map();

	void Update();

	void Render(RenderContext& rc);

	bool Start()override;

	/**魔法をいれるセッター*/
	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	/**敵に渡すPlayerを受け取るセッター*/
	void SetPlayer(Player* player) { m_player = player; }

	/**この座標が壁かどうかを聞いている*/
	bool IsWallAndCheckPosition(const Vector3&position)const;

	/**この座標がゴールのマスならtrueを返す*/
	bool IsGoalPosition(const Vector3&position)const;

	void PlaceFloorTorch(const Vector3& position);

	void SetPressA(PressAUI* pressAUI) { m_pressAUI = pressAUI; }

	/**宝箱を作るときに渡すため、手に入れたもののログを受け取る*/
	void SetItemLog(ItemLogUI* itemLogUI) { m_itemLogUI = itemLogUI; }

	/**敵を作るときに渡すため、遊んだ記録を受け取る（敵が死んだら倒した数を足してもらう）*/
	void SetPlayRecord(PlayRecord* playRecord) { m_playRecord = playRecord; }

	/**敵と宝箱を作るときに渡すため、音の係を受け取る*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**場面を覚えて、敵と宝箱に伝える（敵と宝箱は Game を知らないので、Map が中つぎする）*/
	void SetScene(const EnScene scene);

	/**生きている敵が 1 体でもプレイヤーを追いかけているか（BGM を速い曲にするため、Game が聞く）*/
	bool IsEnemyChasing()const;

	/**Map が置いた敵をみんな止める・動かす（デバッグGUIから）*/
	void SetEnemyStop(const bool isStop);

	/**Map が置いた敵をみんな攻撃だけにする・もどす（デバッグGUIから）*/
	void SetEnemyAttackOnly(const bool isAttackOnly);

private:

	/**今の場面（あとから作る敵や宝箱にも渡すため）*/
	EnScene m_scene = EnScene::Start;

	ModelRender m_mapFloorModelRender;
	ModelRender m_mapCeilingModelRender;

	PhysicsStaticObject physicsStaticObject;

	ModelRender m_mapWallRender;

	ModelRender m_wallCollisionRender;

	bool IsWall(int row, int column)const;

	char GetCellChar(int row, int column)const;

	//行と列をもらって座標を返す関数
	Vector3 GetCellPosition(int row, int column)const;

	/**迷路の文字から、敵の種類を取って返す、何もなかったらNoneを返す*/
	EnEnemyType GetEnemyType(char mapText)const;

	/**種類と位置を受け取ってリストにいれる　そして敵を作る*/
	void CreateEnemy(EnEnemyType enemyType, const Vector3& position);

	//壁の位置を配列で持つ
	std::vector<Vector3>m_wallPosition;
	std::vector<Quaternion>m_wallRotation;
	
	//当たり判定の可変長
	std::vector<std::unique_ptr<PhysicsStaticObject>>m_wallCollision;

	MagicManager* m_magicManager = nullptr;

	/**Handleとは物の本体ではなく、物を探すための引換券的な役割をになっている
	あとでさらに勉強する必要がある*/


	/**Map が置いた敵（Map が消えるときに一緒に消す）*/
	std::vector<GOHandle<IEnemy>>m_enemies;

	/**Map が置いた宝箱（Map が消えるときに一緒に消す）*/
	std::vector<GOHandle<TreasureChest>>m_treasureChest;

	/**敵に渡すためのPlayer(Map自身は使わない)*/
	Player* m_player = nullptr;

	std::vector<GOHandle<FloorTorch>>m_floorTorches;

	PressAUI* m_pressAUI = nullptr;
	ItemLogUI* m_itemLogUI = nullptr;

	/**敵に渡すための遊んだ記録（Map 自身は使わない）*/
	PlayRecord* m_playRecord = nullptr;

	/**敵と宝箱に渡すための音の係（Map 自身は使わない）*/
	SoundManager* m_soundManager = nullptr;

};

