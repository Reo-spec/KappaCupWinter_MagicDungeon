#pragma once
#include "Magic.h"

class MagicManager;

class MagicListUI:public IGameObject
{
public:

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

private:

	/**Yボタン押したときに見える魔法かどうか*/
	bool IsShowMagic(EnMagicType magicType)const;

	MagicManager* m_magicManager = nullptr;

	SpriteRender m_magicListBg;

	SpriteRender m_magicIconSprites[static_cast<int>(EnMagicType::Max)];
	

	/**選択の時に使う変数達*/
	int m_cursorIndex = 0;

	EnMagicType m_cursorMagic = EnMagicType::None;

	SpriteRender m_redSelectCircle;

};

