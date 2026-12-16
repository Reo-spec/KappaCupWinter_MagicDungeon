#pragma once
#include "Magic.h"

class SoundManager;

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

	/**敵を倒したごほうびで、クールダウンが短くなった魔法のログを光らせて出す（例：炎の魔法のクールダウンが短くなった）*/
	void AddCoolDownLog(const EnMagicType magicType);

	/**ごほうびで選ばれた魔法が、もう縮みきっていたときのログを出す（光らせない。例：この魔法はこれ以上強くならない：炎）*/
	void AddCoolDownMaxLog(const EnMagicType magicType);

	/**アイテムのログを出すときの音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

private:

	/**新しいログをいちばん上に出す。前のログは1つずつ下へずらす。isGlow が true のログは光らせる*/
	void AddLog(const wchar_t* text, const bool isGlow);

	/**一度に出せるログの数*/
	static constexpr int LOG_MAX = 3;

	/**ログの文字（0 がいちばん上で、いちばん新しい）*/
	FontRender m_logFonts[LOG_MAX];

	/**ログを出してからの時間*/
	float m_logTimers[LOG_MAX];

	/**ログの今の高さ（下へすべらせるために、少しずつ動かす）*/
	float m_logPositionY[LOG_MAX];

	/**光らせるログか（クールダウンが短くなったログ）*/
	bool m_isGlowLog[LOG_MAX];

	/**今出ているログの数*/
	int m_logCount = 0;

	SoundManager* m_soundManager = nullptr;

};
