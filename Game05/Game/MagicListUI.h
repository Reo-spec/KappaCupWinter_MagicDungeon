#pragma once
#include "Magic.h"

class MagicManager;
class SoundManager;

class MagicListUI:public IGameObject
{
public:

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	/**一覧を開く・閉じる・カーソルを動かす・選ぶときの音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**ポーズ中か（UIManager から）。ポーズ中は見えたまま、入力を受けない*/
	void SetPause(const bool isPause) { m_isPause = isPause; }

private:

	/**Yボタン押したときに見える魔法かどうか*/
	bool IsShowMagic(EnMagicType magicType)const;

	MagicManager* m_magicManager = nullptr;
	SoundManager* m_soundManager = nullptr;

	SpriteRender m_magicListBg;

	SpriteRender m_magicIconSprites[static_cast<int>(EnMagicType::Max)];
	

	/**選択の時に使う変数達*/
	int m_cursorIndex = 0;

	EnMagicType m_cursorMagic = EnMagicType::None;

	SpriteRender m_redSelectCircle;

	/**ポーズ中か*/
	bool m_isPause = false;

};

