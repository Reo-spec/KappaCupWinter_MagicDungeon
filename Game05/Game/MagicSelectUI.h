#pragma once
/**前方宣言だけだとわからないことが出たためファイルを読みこむ*/
#include "Magic.h"
#include "CoolDownIcon.h"
class MagicManager;
class SoundManager;

class MagicSelectUI :public IGameObject
{
public:
	MagicSelectUI();
	~MagicSelectUI();

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	//回転操作を実際に行う関数
	void RotateRight();
	void RotateLeft();

	void SetMagicManager(MagicManager* magicManager) { m_magicManager = magicManager; }

	/**回すときの音を鳴らすため*/
	void SetSoundManager(SoundManager* soundManager) { m_soundManager = soundManager; }

	/**ポーズ中か（UIManager から）。ポーズ中は見えたまま、入力を受けない*/
	void SetPause(const bool isPause) { m_isPause = isPause; }

private:

	//UIの中心位置と半径の設定
	Vector3 m_centerPosition = Vector3(-700.0f, -300.0f,0.0f);
	float m_radius = 96.0f;

	//角度管理をする(ラジアン)
	float m_currentAngle = 1.5708f;
	float m_targetAngle = 1.5708f;

	SpriteRender m_baseSpriteRender;

	/**魔法の種類ごとのアイコンの絵にしている（円形クールダウンつき）*/
	CoolDownIcon m_magicIconSprites[static_cast<int>(EnMagicType::Max)];

	MagicManager* m_magicManager = nullptr;
	SoundManager* m_soundManager = nullptr;

	/**ポーズ中か*/
	bool m_isPause = false;

};

