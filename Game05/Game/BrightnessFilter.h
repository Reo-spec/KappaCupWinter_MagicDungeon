#pragma once

/**
 * 画面の明るさを変える係。自分で作ったシェーダー（brightness.fx）で、3D の画面の絵を描き直す
 * HpBarGlow と同じ形（IGameObject ではなく IRenderer）。Game がメンバで持つ
 * Game の Render は UI より先に呼ばれるので、UI より先に描かれる。だから HP バーなどの UI は明るさが変わらない
 */
class BrightnessFilter : public IRenderer
{
public:

	/**3D の画面の絵とシェーダーを準備する*/
	void Init();

	/**明るさの値（0 〜 10）を受け取り、シェーダーで何乗するかに直す*/
	void SetBrightness(const int brightness);

	/**描くものの一覧に入れる（ありのままの明るさのときは入れない）*/
	void Draw(RenderContext& rc);

private:

	/**エンジンが2Dを描くときに呼ぶ*/
	void OnRender2D(RenderContext& rc) override;

	/**シェーダーに渡す値。brightness.fx の BrightnessCb と同じ並びにする*/
	struct BrightnessData
	{
		float gammaPower = 1.0f;
	};

	Sprite m_sprite;
	BrightnessData m_brightnessData;

	/**ありのままの明るさではないか（ありのままなら描かない）*/
	bool m_isChange = false;
};
