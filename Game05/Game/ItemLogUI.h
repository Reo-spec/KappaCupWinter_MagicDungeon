#pragma once
#include "Magic.h"

/**宝箱を開けたときに、手に入れたものを画面の左はしにログで出す*/
class ItemLogUI:public IGameObject
{
public:

	ItemLogUI() {}
	~ItemLogUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**手に入れた魔法のログを出す（例：炎の魔法をゲットした）*/
	void AddMagicLog(const EnMagicType magicType);

	/**手に入れたたいまつのログを出す（例：たいまつ x20 をゲットした）*/
	void AddTorchLog(const int torchCount);

private:

	/**新しいログをいちばん上に出す。前のログは1つずつ下へずらす*/
	void AddLog(const wchar_t* text);

	/**一度に出せるログの数*/
	static constexpr int LOG_MAX = 3;

	/**ログの文字（0 がいちばん上で、いちばん新しい）*/
	FontRender m_logFonts[LOG_MAX];

	/**ログを出してからの時間*/
	float m_logTimers[LOG_MAX];

	/**ログの今の高さ（下へすべらせるために、少しずつ動かす）*/
	float m_logPositionY[LOG_MAX];

	/**今出ているログの数*/
	int m_logCount = 0;

};
