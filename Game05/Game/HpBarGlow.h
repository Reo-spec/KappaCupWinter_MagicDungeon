#pragma once

/**HPバーの枠のまわりの光。自分で作ったシェーダー（hpBarGlow.fx）で描く*/
class HpBarGlow : public IRenderer
{
public:

	/**光の絵とシェーダーを準備する*/
	void Init(const Vector3& position, float width, float height);

	/**HPの割合（0~1）を受け取る*/
	void SetHpRate(float hpRate) { m_glowData.hpRate = hpRate; }

	/**時間を進める*/
	void Update();

	/**描くものの一覧に入れる*/
	void Draw(RenderContext& rc);

private:

	/**エンジンが2Dを描くときに呼ぶ*/
	void OnRender2D(RenderContext& rc) override;

	/**シェーダーに渡す値。hpBarGlow.fx の GlowCb と同じ並びにする*/
	struct GlowData
	{
		float time = 0.0f;
		float hpRate = 1.0f;
	};

	Sprite m_sprite;
	GlowData m_glowData;
};
