#pragma once
#include "Magic.h"

class MagicManager
{
public:
	
	MagicManager();
	~MagicManager() {}

	/**魔法のエフェクトを読み込む。エフェクトの絵（テクスチャ）は 1 フレーム目が始まってからでないと読めないので、
	コンストラクタではなく Game::Start から呼ぶ*/
	void ResistEffects();

	void AddMagic(EnMagicType magicType);

	int CountMagic(EnMagicType magicType)const;


	/**指定した番号(0~2)のスロットに入っている魔法に返す*/
	EnMagicType GetNumberISlot(int slotNumber)const { return m_magicSlot[slotNumber]; }
	/**下で指定した魔法の、指定したレベル（1 か 2）の基本ステ‐タスを返す*/
	AttackMagicStatus GetBaseStatus(EnMagicType magicType, int level)const { return m_baseStatus[level - 1][static_cast<int>(magicType)]; }
	/**指定した魔法のモデルパスを返す*/
	const char* GetModelPath(EnMagicType magicType)const { return m_modelPath[static_cast<int>(magicType)]; }

	const char* GetIconPath(EnMagicType magicType)const { return m_iconPath[static_cast<int>(magicType)]; }

	/**今の魔法を取得している*/
	EnMagicType GetMagicType()const { return m_magicSlot[m_selectedSlot]; }

	/**UIに今選んでるスロットの番号を渡している*/
	int GetSelectedSlot()const { return m_selectedSlot; }

	void SetSelectedSlot(int selectedSlot) { m_selectedSlot = selectedSlot; }

	bool IsMagicListOpen()const { return m_isMagicListOpen; }

	void SetMagicListOpen(bool isMagicListOpen) { m_isMagicListOpen = isMagicListOpen; }

	/**魔法の残りのクールダウンを減らす*/
	void CoolDownLimit();

	/**撃てるかどうかを確認している*/
	bool IsReady(EnMagicType magicType)const;

	/**魔法を使っているかどうかの判定*/
	void UseMagic(EnMagicType magicType);

	void SelectNowMagic(const EnMagicType magicType);

	/**魔法を１つでも持っているかを教えてくれる関数、汎用性が高い*/
	bool HasAnyMagic()const;

	/**スロットに魔法が入っているかを判断する*/
	bool IsThisSlot(const EnMagicType magicType)const;


	/**魔法を管理するクラスに松明をいれるのは不本意だが、
	時間の都合上もともと松明が欲しいところに共通しているこのクラスにのっかることにする
	ここはあとで修正する*/

	void AddTorch(int torchCount) { m_torchCount += torchCount; m_hasTorch = true; }

	/**松明の本数を返す*/
	int GetTorchCount()const { return m_torchCount; }

	bool HasTorch()const { return m_hasTorch; }

	void UseTorch();

	/**回復のステータスをとってくる*/
	HealMagicStatus GetHealStatus()const { return m_healStatus; }

	/**クールダウンがどこまで進んだかをカウントする*/
	float GetCoolDownRate(EnMagicType magicType)const;

	/**敵を倒したごほうびで、指定した魔法のクールダウンを縮める（KillReward が呼ぶ）。
	縮めるのは 1 つの魔法につき 1 秒まで。それを超えた分はむだになる*/
	void ReduceCoolDown(const EnMagicType magicType, const float reduceTime);

	/**その魔法のクールダウンが、もう 1 秒縮みきっているか*/
	bool IsCoolDownReduceMax(const EnMagicType magicType)const;

private:
	/**手に入れた魔法を全て覚えておくための一覧*/
	std::vector<EnMagicType> m_magicTypes;

	/**撃つための3つのスロット*/
	EnMagicType m_magicSlot[3];

	/**魔法ごとの基本ステータスを箱に格納物
	[レベル - 1][魔法の種類] の表。[0] が Lv1、[1] が Lv2*/
	AttackMagicStatus m_baseStatus[MAX_MAGIC_LEVEL][static_cast<int>(EnMagicType::Max)];

	const char* m_modelPath[static_cast<int>(EnMagicType::Max)];

	const char* m_iconPath[static_cast<int>(EnMagicType::Max)];

	/**魔法のエフェクトごとのパスを渡している
	2バイトで渡す文字列の型*/
	const char16_t* m_effectPath[MAX_MAGIC_LEVEL][static_cast<int>(EnMagicType::Max)];
	const char16_t* m_hitEffectPath[MAX_MAGIC_LEVEL][static_cast<int>(EnMagicType::Max)];


	float m_coolDownTimer[static_cast<int>(EnMagicType::Max)] ;

	/**敵を倒したごほうびで縮めたクールダウンの秒数（種類ごと）。
	m_baseStatus は敵にもコピーして渡す表なので書きかえず、プレイヤーの分はここで別に覚えておく*/
	float m_coolDownReduceTime[static_cast<int>(EnMagicType::Max)];

	/**現在設定しているSlotを記憶している*/
	int m_selectedSlot = 0;

	bool m_isMagicListOpen = false;

	/**あとで切り分ける松明のコード*/
	int m_torchCount = 0;

	bool m_hasTorch = false;

	HealMagicStatus m_healStatus;

};

