#pragma once

class Map;
class Player;

/**
 * デバッグGUI：遊んで確かめるためのパネル
 * F1 → メニューの Game → PlayTest で開く
 * 敵をみんな止める・動かす、魔法をプレイヤーの向いている方へ撃つ・カメラの向きへ撃つ、を切り替える
 * Game がメンバ変数で持ち、Start で Init を呼ぶ（Game が消えるとパネルの登録も消える）
 */
class DebugPlayTestPanel
{
public:
	/**パネルを登録する。敵を止めてもらう Map と、魔法の向きを変える Player を受け取る*/
	void Init(Map* map, Player* player);

private:
	/**パネルの中身を描く（ImGui はここの中だけで使う）*/
	void Draw();

	Map* m_map = nullptr;
	Player* m_player = nullptr;

	/**敵の動き（ラジオボタンの状態）。0 = いつもどおり、1 = 止める、2 = 攻撃だけ*/
	int m_enemyMode = 0;

	/**魔法をプレイヤーの向きへ撃つか（チェックボックスの状態）*/
	bool m_isShotToPlayerForward = false;

	/**エンジンのパネル。消えると登録も自動で消える*/
	DebugGuiPanel m_panel;
};
