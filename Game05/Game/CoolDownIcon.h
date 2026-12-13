#pragma once

/**円形クールダウンを出す魔法のアイコン。自分で作ったシェーダー（coolDownIcon.fx）で描く*/
class CoolDownIcon : public IRenderer
{
public:

	/**アイコンの絵とシェーダーを準備する*/
	void Init(const char* iconPath, float iconSize);

	/**置く場所を受け取る*/
	void SetPosition(const Vector3& position) { m_position = position; }

	/**クールダウンの進み具合（0 = 撃った直後、1 = 打てる）を受け取る*/
	void SetCoolDownRate(float coolDownRate);

	/**場所を反映して、光っている時間を進める*/
	void Update();

	/**描くものの一覧に入れる*/
	void Draw(RenderContext& rc);

private:

	/**エンジンが2Dを描くときに呼ぶ*/
	void OnRender2D(RenderContext& rc) override;

	/**シェーダーに渡す値。coolDownIcon.fx の CoolDownCb と同じ並びにする*/
	struct CoolDownData
	{
		float coolDownRate = 1.0f;
		float flashTimer = 100.0f;
		float iconScale = 1.0f;
	};

	Sprite m_sprite;
	CoolDownData m_coolDownData;
	Vector3 m_position;
};
