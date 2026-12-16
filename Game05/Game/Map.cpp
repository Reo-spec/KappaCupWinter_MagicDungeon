#include "stdafx.h"
#include "Map.h"
#include "TreasureChest.h"
#include "Enemy.h"
#include "MagicManager.h"
#include "DebugLoadTimePanel.h"
#include "FloorTorch.h"

namespace
{
	/**迷路の行の数(縦マスの数)*/
	static constexpr int MAZE_ROW_COUNT = 31;

	/**迷路の列の数(横マスの数)*/
	static constexpr int MAZE_COLUMN_COUNT = 31;


	/**スタートの行の数*/
	static constexpr int START_CORRIDOR_ROW_COUNT = 6;
	/**スタートの列の数*/
	static constexpr int START_CORRIDOR_COLUMN_COUNT = 13;
	/**スタートの通路の0行目が迷路で数えて何行目にあたるか*/
	static constexpr int START_CORRIDOR_ROW_OFFSET = 31;
	/**スタート通路の0列目が迷路で何列目に当たるか*/
	static constexpr int START_CORRIDOR_COLUMN_OFFSET = 0;

	/**1マスの大きさ*/
	static constexpr float CELL_SIZE = 400.0f;//TODO(仕様未定)

	/**敵が撃つ魔法のレベル*/
	static constexpr int ENEMY_MAGIC_LEVEL = 2;//TODO(仕様未定)

	/**世界の座標を渡す*/
	static const Vector3  MAZE_CORNER_POSITION = Vector3(-11.5f * CELL_SIZE, 0.0f, 35.5f * CELL_SIZE);

	//これは1次元配列で複数回これを通ることで2つの値がわかるようになる
	//2次元配列だと制限が多いらしい
	constexpr const char* MAZE_MAP[] = {
			"#################G#############",
			"#...#.....#............i....#C#",
			"#.#.#.#.#.#.###############.#.#",
			"#.#...#.#.t.#...#.......O.#...#",
			"#.#####.#####.#.#.#####.#.###.#",
			"#.#...#.#...#.#.#.#.....#f..#.#",
			"#.#.#.#.#.#.#.#.#.#.#####.#.#.#",
			"#.#.#C#...#...#...#..t..#.#.#.#",
			"#.#.###########.#######.#.#.#.#",
			"#.#..f..#.....#C#.......#.#.#.#",
			"#.###.###.###.###.#####O#.#.#.#",
			"#i....#...#.#.i...#....C#.#.#.#",
			"#######.###.#########.###.#.#.#",
			"#.....#...#.....#.....#...t.#.#",
			"#.###.#.#.###.#.#.###O#.###.#.#",
			"#.#.#.#.#.O..f#...#...#...#...#",
			"#.#.#.###.#.#.#####.#.###.#####",
			"#.#...t...#.#.#...#.#...#.....#",
			"#.#.#######.#.#.#.#.#.#######.#",
			"#..f#F#.....#H#.#.#.#.......#.#",
			"###.#.#.###.###.#.#.###.#.#.#.#",
			"#...#f#...#.....#.i.#...#.#t#.#",
			"#.###.###.#O#########.###.#.#.#",
			"#.#.....#.#...#.......#...#T#.#",
			"#.###.###.#.###.###.###.#####.#",
			"#...#i....#....f..#.#...#...#.#",
			"#.#.#.###########.#.#.###.#.#.#",
			"#.#.#.#f..f...#...#.#.....#.#.#",
			"#.#.#.###.###.#####.#######.#.#",
			"#.....t...#............i.I#...#",
			"###.###########################",
	};

	constexpr const char* START_CORRIDOR_MAP[] =
	{
		"###.#######L#",
		"##M.........#",
		"###########.#",
		"###########.#",
		"###########S#",
		"#############",
	};
}


bool Map::IsWall(int row,int column)const
{
	if (0 <= row && row < MAZE_ROW_COUNT && 0 <= column && column < MAZE_COLUMN_COUNT) 
	{
		return MAZE_MAP[row][column] == '#';
	}

	int corridorRow = row - START_CORRIDOR_ROW_OFFSET;
	int corridorColumn = column - START_CORRIDOR_COLUMN_OFFSET;

	if (0 <= corridorRow && corridorRow < START_CORRIDOR_ROW_COUNT && 0 <= corridorColumn && corridorColumn < START_CORRIDOR_COLUMN_COUNT) 
	{
		return START_CORRIDOR_MAP[corridorRow][corridorColumn] == '#';
	}

	return true;
}

char Map::GetCellChar(int row, int column)const
{
	if (0 <= row && row < MAZE_ROW_COUNT && 0 <= column && column < MAZE_COLUMN_COUNT)
	{
		return MAZE_MAP[row][column];
	}

	int corridorRow = row - START_CORRIDOR_ROW_OFFSET;
	int corridorColumn = column - START_CORRIDOR_COLUMN_OFFSET;

	if (0 <= corridorRow && corridorRow < START_CORRIDOR_ROW_COUNT && 0 <= corridorColumn && corridorColumn < START_CORRIDOR_COLUMN_COUNT)
	{
		return START_CORRIDOR_MAP[corridorRow][corridorColumn];
	}
	return '#';
}


Vector3 Map::GetCellPosition(int row,int column) const
{
	//ワールド座標をとってMAPを配置する準備をしている
	Vector3 cellPosition;
	cellPosition.x = MAZE_CORNER_POSITION.x + column * CELL_SIZE + CELL_SIZE / 2;
	cellPosition.y = 0.0f;
	cellPosition.z = MAZE_CORNER_POSITION.z - (row * CELL_SIZE + CELL_SIZE / 2);

	return cellPosition;
}

Map::Map() 
{
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();

	g_loadTimePanel.Begin("  Map: floor model");
	m_mapFloorModelRender.Init("Assets/modelData/mazeFloorBumpy.tkm");
	g_loadTimePanel.End("  Map: floor model");

	g_loadTimePanel.Begin("  Map: ceiling model");
	m_mapCeilingModelRender.Init("Assets/modelData/mazeCeiling.tkm");
	g_loadTimePanel.End("  Map: ceiling model");

	g_loadTimePanel.Begin("  Map: wall position loop");
	Vector3 cellPosition = GetCellPosition(35, 11);

	int mapWallCounter = 0;

	for (int row = 0; row < MAZE_ROW_COUNT+ START_CORRIDOR_ROW_COUNT; row++)
	{
		//行と列を定数の回数見る
		for (int column = 0;column < MAZE_COLUMN_COUNT;column++) 
		{
			if (IsWall(row, column))
			{

				Vector3 wallCenterPosition = GetCellPosition(row, column);

				//MAPの上が壁かどうかを確認している
				if (!IsWall(row - 1, column))
				{
					Vector3 Position = wallCenterPosition;
					Position.z += CELL_SIZE / 2;
					Quaternion Rotation;
					Rotation.SetRotationDegY(0.0f);
					m_wallPosition.push_back(Position);
					m_wallRotation.push_back(Rotation);
					mapWallCounter++;
				}
				
				//MAPの下が壁かどうかを調べている
				if (!IsWall(row + 1, column))
				{
					Vector3 Position = wallCenterPosition;
					Position.z -= CELL_SIZE / 2;
					Quaternion Rotation;
					Rotation.SetRotationDegY(180.0f);
					m_wallPosition.push_back(Position);
					m_wallRotation.push_back(Rotation);
					mapWallCounter++;
				}
				
				//MAPの左が壁かどうかを調べる
				if (!IsWall(row , column - 1))
				{
					Vector3 Position = wallCenterPosition;
					Position.x -= CELL_SIZE / 2;
					Quaternion Rotation;
					Rotation.SetRotationDegY(-90.0f);
					m_wallPosition.push_back(Position);
					m_wallRotation.push_back(Rotation);
					mapWallCounter++;
				}
				
				//MAPの右が壁かどうかを調べている
				if (!IsWall(row , column +1))
				{
					Vector3 Position = wallCenterPosition;
					Position.x += CELL_SIZE / 2;
					Quaternion Rotation;
					Rotation.SetRotationDegY(90.0f);
					m_wallPosition.push_back(Position);
					m_wallRotation.push_back(Rotation);
					mapWallCounter++;
				}

				K2_LOG("覚えた板の数:%d\n", (int)m_wallPosition.size());
			}
		}
	}

	g_loadTimePanel.End("  Map: wall position loop");

	//引数はもともと7つ
	g_loadTimePanel.Begin("  Map: wall model");
	m_mapWallRender.Init("Assets/modelData/dungeonWall.tkm",nullptr,0,enModelUpAxisZ,true,m_wallPosition.size(), false);
	g_loadTimePanel.End("  Map: wall model");

	g_loadTimePanel.Begin("  Map: wall collision");
	m_wallCollisionRender.Init("Assets/modelData/dungeonWallCol.tkm");

	for (int i = 0;i < m_wallPosition.size();i++) 
	{
		//初期設定
		m_wallCollisionRender.SetPosition(m_wallPosition[i]);
		m_wallCollisionRender.SetRotation(m_wallRotation[i]);
		m_wallCollisionRender.Update();

		//配列に詰める
		auto wallCollision = std::make_unique<PhysicsStaticObject>();

		//当たり判定の作成
		wallCollision->CreateFromModel(m_wallCollisionRender.GetModel(), m_wallCollisionRender.GetModel().GetWorldMatrix());

		//中身をコピーして使うからmoveをお使っている
		m_wallCollision.push_back(std::move(wallCollision));
	}
	g_loadTimePanel.End("  Map: wall collision");

	
	m_mapFloorModelRender.SetPosition(MAZE_CORNER_POSITION);
	m_mapCeilingModelRender.SetPosition(MAZE_CORNER_POSITION);

	m_mapFloorModelRender.Update();
	m_mapCeilingModelRender.Update();

	g_loadTimePanel.Begin("  Map: floor collision");
	physicsStaticObject.CreateFromModel(m_mapFloorModelRender.GetModel(), m_mapFloorModelRender.GetModel().GetWorldMatrix());
	g_loadTimePanel.End("  Map: floor collision");

	K2_LOG("板の枚数:%d\n",mapWallCounter);
	K2_LOG("座標: x=%f y=%f z=%f\n", cellPosition.x,cellPosition.y,cellPosition.z);

}

bool Map::Start()
{
	g_loadTimePanel.Begin("  Map::Start (chest, enemy)");

	for (int row = 0; row < MAZE_ROW_COUNT + START_CORRIDOR_ROW_COUNT; row++)
	{
		//行と列を定数の回数見る
		for (int column = 0;column < MAZE_COLUMN_COUNT;column++)
		{

			GetCellChar(row, column);
		
			char mapText = GetCellChar(row, column);

			Quaternion chestRotation;

			if (!IsWall(row - 1, column))
			{
				chestRotation.SetRotationDegY(0.0f);
			}
			else if (!IsWall(row + 1, column))
			{
				chestRotation.SetRotationDegY(180.0f);
			}
			else if (!IsWall(row, column - 1))
			{
				chestRotation.SetRotationDegY(-90.0f);
			}
			else if (!IsWall(row, column + 1))
			{
				chestRotation.SetRotationDegY(90.0f);
			}


			if (mapText == 'M')
			{
				//石の魔法が入った宝箱
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetContents(EnMagicType::Stone);
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}
			if (mapText == 'F')
			{
				//炎の魔法が入った宝箱
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetContents(EnMagicType::Fire);
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}
			if (mapText == 'I') 
			{
				/**氷の魔法が入った宝箱*/
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetContents(EnMagicType::Ice);
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}
			if (mapText == 'T')
			{
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetContents(EnMagicType::Thunder);
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}
			if (mapText == 'H')
			{
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetContents(EnMagicType::Heal);
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}



if (mapText == 'L')
			{
				//たいまつの宝箱（α版では開けたらログを出すだけ）
				TreasureChest* tc = NewGO<TreasureChest>(0, "treasureChest");
				GOHandle<TreasureChest> chestHandle;
				chestHandle.Reset(tc);
				m_treasureChest.push_back(chestHandle);
				tc->SetPosition(GetCellPosition(row, column));
				tc->SetRotation(chestRotation);
				tc->SetTorch();
				tc->SetMagicManager(m_magicManager);
				tc->SetPressA(m_pressAUI);
				tc->SetItemLog(m_itemLogUI);
				tc->SetSoundManager(m_soundManager);
				tc->SetScene(m_scene);
			}
			
			/**迷路の文字から敵の種類を調べて、敵のマスなら敵を作る*/
			const EnEnemyType enemyType = GetEnemyType(mapText);

			if (enemyType!=EnEnemyType::None) {
				CreateEnemy(enemyType, GetCellPosition(row, column));
			}


		}
	}
	g_loadTimePanel.End("  Map::Start (chest, enemy)");
	return true;
}

EnEnemyType Map::GetEnemyType(char mapText)const 
{
	switch (mapText) 
	{
	case 'f':
		return EnEnemyType::Fire;
	case 'i':
		return EnEnemyType::Ice;
	case 't':
		return EnEnemyType::Thunder;
	default:
		return EnEnemyType::None;
	}
}

void Map::CreateEnemy(EnEnemyType enemyType, const Vector3& position) 
{
	IEnemy* enemy = nullptr;

	switch (enemyType) 
	{
		case EnEnemyType::Fire:
		{
			g_loadTimePanel.BeginSum("    Map: Fire enemy");
			FireEnemy* fireEnemy = NewGO<FireEnemy>(0, "fireEnemy");
			fireEnemy->Init(position);
			g_loadTimePanel.EndSum("    Map: Fire enemy");
			enemy = fireEnemy;
			break;
		}
		case EnEnemyType::Ice:
		{
			g_loadTimePanel.BeginSum("    Map: Ice enemy");
			IceEnemy* iceEnemy = NewGO<IceEnemy>(0, "iceEnemy");
			iceEnemy->Init(position);
			g_loadTimePanel.EndSum("    Map: Ice enemy");
			enemy = iceEnemy;
			break;
		}
		case EnEnemyType::Thunder:
		{
			g_loadTimePanel.BeginSum("    Map: Thunder enemy");
			ThunderEnemy* thunderEnemy = NewGO<ThunderEnemy>(0, "thunderEnemy");
			thunderEnemy->Init(position);
			g_loadTimePanel.EndSum("    Map: Thunder enemy");
			enemy = thunderEnemy;
			break;
		}
	}

	/**ここから下全敵共通*/
	if (enemy == nullptr) {
		return;
	}

	GOHandle<IEnemy> enemyHandle;
	enemyHandle.Reset(enemy);
	m_enemies.push_back(enemyHandle);
	enemy->SetPlayer(m_player);
	enemy->SetScene(m_scene);

	/**死んだら倒した数を足してもらうため、遊んだ記録を渡す*/
	enemy->SetPlayRecord(m_playRecord);

	/**魔法を撃った音・当たった音を鳴らすため、音の係を渡す*/
	enemy->SetSoundManager(m_soundManager);

	//敵は MagicManager を知らないので、Map が数値を取り出してコピーを渡す（C2）
	enemy->SetMagicStatusAndPath(
		m_magicManager->GetBaseStatus(enemy->GetEnemyMagic(), ENEMY_MAGIC_LEVEL),
		m_magicManager->GetModelPath(enemy->GetEnemyMagic())
	);

	//壁の判定のために Map 自身を渡す
	enemy->SetMap(this);

}


bool Map::IsWallAndCheckPosition(const Vector3& position)const
{
	int column = (position.x - MAZE_CORNER_POSITION.x) / CELL_SIZE;
	int row = (MAZE_CORNER_POSITION.z - position.z) / CELL_SIZE;

	return 	IsWall(row, column);
}

bool Map::IsGoalPosition(const Vector3& position)const 
{
	int column = (position.x - MAZE_CORNER_POSITION.x) / CELL_SIZE;
	int row = (MAZE_CORNER_POSITION.z - position.z) / CELL_SIZE;

	return GetCellChar(row, column) == 'G';
}

void Map::SetScene(const EnScene scene)
{
	m_scene = scene;

	/**Map が置いた敵に伝える*/
	for (int i = 0; i < m_enemies.size(); i++)
	{
		IEnemy* enemy = m_enemies[i].Get();
		if (enemy != nullptr)
		{
			enemy->SetScene(scene);
		}
	}

	/**Map が置いた宝箱に伝える*/
	for (int i = 0; i < m_treasureChest.size(); i++)
	{
		TreasureChest* chest = m_treasureChest[i].Get();
		if (chest != nullptr)
		{
			chest->SetScene(scene);
		}
	}
}

bool Map::IsEnemyChasing()const
{
	for (int i = 0; i < m_enemies.size(); i++)
	{
		IEnemy* enemy = m_enemies[i].Get();
		if (enemy != nullptr && enemy->IsChasePlayer())
		{
			return true;
		}
	}
	return false;
}

void Map::SetEnemyStop(const bool isStop)
{
	for (int i = 0; i < m_enemies.size(); i++)
	{
		IEnemy* enemy = m_enemies[i].Get();
		if (enemy != nullptr)
		{
			enemy->SetStop(isStop);
		}
	}
}

void Map::SetEnemyAttackOnly(const bool isAttackOnly)
{
	for (int i = 0; i < m_enemies.size(); i++)
	{
		IEnemy* enemy = m_enemies[i].Get();
		if (enemy != nullptr)
		{
			enemy->SetAttackOnly(isAttackOnly);
		}
	}
}



Map::~Map()
{
	/**MAPが置いた敵を消す*/
	for (int i = 0;i < m_enemies.size();i++) 
	{
		IEnemy* enemy = m_enemies[i].Get();
		if (enemy != nullptr) {
			DeleteGO(enemy);
		}
	}

	/**MAPが置いた宝箱を消す*/
	for (int i = 0;i < m_treasureChest.size();i++) {
		TreasureChest* chest = m_treasureChest[i].Get();
		if (chest != nullptr) {
			DeleteGO(chest);
		}
	}

	for (int i = 0;i < m_floorTorches.size();i++) {
			FloorTorch* floorTorch= m_floorTorches[i].Get();
		if (floorTorch!= nullptr) {
			DeleteGO(floorTorch);
		}
	}
}

void Map::Update() 
{
	for (int i = 0;i < m_wallPosition.size();i++) 
	{
		//インスタンシングで、933かい指令を出さないといけないところを1回にまとめている
		m_mapWallRender.UpdateInstancingData(i, m_wallPosition[i], m_wallRotation[i], Vector3::One);
	}
}

void Map::Render(RenderContext& rc) 
{
	m_mapFloorModelRender.Draw(rc);
	m_mapCeilingModelRender.Draw(rc);
	m_mapWallRender.Draw(rc);
}

void Map::PlaceFloorTorch(const Vector3& position)
{
	FloorTorch* floorTorch = NewGO<FloorTorch>(0, "floorTorch");
	GOHandle<FloorTorch> floorTorchHandle;
	floorTorchHandle.Reset(floorTorch);
	m_floorTorches.push_back(floorTorchHandle);
	floorTorch->SetPosition(position);
}