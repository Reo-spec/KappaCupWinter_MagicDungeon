#pragma once
#include "AttackValue.h"
#include "MagicInfluence.h"


/**
 * HPを持ち、ダメージや燃焼を受けるものの基底クラス
 * Player と敵はこのクラスを継承する
 */
class Character :public IGameObject
{
public:
	
	//基本ステータス
	struct BaseStatus
	{
		int hp = 0;
		
		int maxHp = 0;
	};

	
public:
	Character();
	virtual ~Character();

	void Update()override final;

	//描画処理。
	void Render(RenderContext& rc)override;

	//ダメージを受ける
	void Damage(const AttackValue damage);

	void Heal(const int heal);

	/**弾ではない魔法（敵の氷の範囲・雷のビーム）が当たったときに、効果とダメージを受ける*/
	void ReceiveMagic(const EnMagicType magicType, const int level, const AttackValue damage);

	Vector3 GetPosition()const { return m_position; }

	/**HPバーが取得する*/
	int GetHp()const { return m_baseStatus.hp; }
	int GetMaxHp()const { return m_baseStatus.maxHp; }


	bool IsFrozen()const { return m_magicInfluence.IsFrozen(); }

	/**ポーズ中か。ポーズ中は燃える・凍るのカウントも、動きも、アニメも止める*/
	void SetPause(const bool isPause) { m_isPause = isPause; }

protected:

	virtual void UpdateAction();

	/**モデルを更新したあと（骨が動いたあと）にする処理*/
	virtual void UpdateAfterModel() {}

	virtual void Die();

	void MoveAction();

	BaseStatus m_baseStatus;

	/**魔法が当たった後に続く効果*/
	MagicInfluence m_magicInfluence;

	Vector3 m_position;
	ModelRender m_modelRender;

	CharacterController m_characterController;  //キャラクターコントローラー。
	Vector3 m_moveSpeed;		//移動速度。
	Quaternion m_rotation;

	//魔法が当たったかの判定をする
	void CheckHitMagic(const char*magicName);

	/** 点滅を続ける残り時間 */
	float m_activeLimitTime = 0.0f;

	/**Renderがアクティブかどうかを判断している*/
	bool m_isActiveRender = true;

	/**前に入れ替えてからの時間*/
	float m_activeTime = 0.0f;

	/**魔法を撃って攻撃するか*/
	bool m_isMagicAttack = false;

	/**ポーズ中か*/
	bool m_isPause = false;

	float m_invincibleTimer = 0.0f;

private:

	void ChangeActiveRender();

};

