#pragma once

class FirstPersonArms;

/**
 * デバッグGUI：スタート画面の一人称の腕の、位置・向き・大きさを、ゲームを動かしたまま変えるパネル
 * F1 → メニューの Game → FirstPersonArms で開く
 * Game がメンバ変数で持ち、Start で Init を呼ぶ（Game が消えるとパネルの登録も消える）
 * 決めた値は、FirstPersonArms の m_offset・m_rotationDeg・m_scale の最初の値に書き写す
 */
class DebugArmsPanel
{
public:
	/**パネルを登録する。いじる腕を受け取る*/
	void Init(FirstPersonArms* arms);

private:
	/**パネルの中身を描く（ImGui はここの中だけで使う）*/
	void Draw();

	/**いじる腕（Player が持っている本体を指す）*/
	FirstPersonArms* m_arms = nullptr;

	/**エンジンのパネル。消えると登録も自動で消える*/
	DebugGuiPanel m_panel;
};
