#pragma once

#include "time/Stopwatch.h"

/**
 * デバッグGUI：ロードにかかった時間を測って、一覧で見せるパネル
 * F1 → メニューの Game → LoadTime で開く
 * 測りたい所の前で Begin("名前")、後で End("名前") を呼ぶ
 * 名前ごとに別のストップウォッチを使うので、測る範囲が入れ子になってもよい
 */
class DebugLoadTimePanel
{
public:
	/**パネルを登録する*/
	void Init();

	/**name の時間を測りはじめる*/
	void Begin(const char* name);

	/**
	 * name の時間を測りおわる（Begin と同じ名前を渡す）
	 * 2回目からは何もしない（もう一度 Begin を呼ぶまで）
	 */
	void End(const char* name);

	/**
	 * name の時間を、前の分に足していく形で測りはじめる
	 * 敵や宝箱のように何回も通る所で、合計の時間と回数を出したいときに使う
	 */
	void BeginSum(const char* name);

	/**BeginSum で測った時間を合計に足し、回数を1つ増やす*/
	void EndSum(const char* name);

	/**測った記録をぜんぶ消す*/
	void Clear();

private:
	/**パネルの中身を描く（ImGui はここの中だけで使う）*/
	void Draw();

	/**name の記録の番号を探す。見つからなければ -1*/
	int FindRecord(const char* name);

	/**name の記録の番号を探す。なければ新しく作る。もう入らなければ -1*/
	int FindOrAddRecord(const char* name);

	/**記録できる数の上限*/
	static const int RECORD_MAX = 64;

	/**記録1つぶん*/
	struct LoadTimeRecord
	{
		/**測ったものの名前*/
		char name[64];
		/**測るためのストップウォッチ*/
		Stopwatch stopwatch;
		/**かかった時間（ミリ秒）*/
		double millisecond;
		/**測りおわったか*/
		bool isEnd;
		/**測った回数（BeginSum のときに増える）*/
		int count;
	};

	/**記録の一覧（Begin を呼んだ順）*/
	LoadTimeRecord m_records[RECORD_MAX];

	/**今ある記録の数*/
	int m_recordCount = 0;

	/**エンジンのパネル。消えると登録も自動で消える*/
	DebugGuiPanel m_panel;
};

/**
 * ロード時間を測るパネルの本体（1つだけ）
 * ポインタをセッターで渡すルールの例外（R-10）：main.cpp のように渡す先がない所からも測りたいので、
 * エンジンの g_renderingEngine と同じくグローバルにしている。デバッグ用なので、ゲームの仕組みには使わない
 */
extern DebugLoadTimePanel g_loadTimePanel;
