#pragma once

class PlayRecord;
class Game;

/**
 * デバッグGUI：クリア画面の確認用パネル
 * F1 → メニューの Game → Clear で開く
 * タイム・倒した数・死んだ回数・今のランクを見る。数を足したり、すぐクリア画面へ行ったりできる
 * Game がメンバ変数で持ち、Start で Init を呼ぶ（Game が消えるとパネルの登録も消える）
 */
class DebugClearPanel
{
public:
	/**パネルを登録する。見る記録と、クリア画面へ行かせる Game を受け取る*/
	void Init(PlayRecord* playRecord, Game* game);

private:
	/**パネルの中身を描く（ImGui はここの中だけで使う）*/
	void Draw();

	/**見る記録（Game が持っている本体を指す）*/
	PlayRecord* m_playRecord = nullptr;

	Game* m_game = nullptr;

	/**エンジンのパネル。消えると登録も自動で消える*/
	DebugGuiPanel m_panel;
};
