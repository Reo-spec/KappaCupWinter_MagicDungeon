#pragma once

/**
 * 敵を倒したごほうびでクールダウンが短くなったときに、画面全体を「ふわっ」と光らせる
 * 画面のふちの金の光と、上がっていく光の粒の 2 枚の絵を重ねて、1 秒で消す
 */
class RewardGlowUI:public IGameObject
{
public:

	RewardGlowUI() {}
	~RewardGlowUI() {}

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	/**「ふわっ」を最初から出す（KillReward が呼ぶ）*/
	void Play();

private:

	/**画面のふちの金の光*/
	SpriteRender m_edgeSpriteRender;

	/**光の粒（少しずつ上へ動かす）*/
	SpriteRender m_sparkleSpriteRender;

	/**出しているか*/
	bool m_isPlaying = false;

	/**出してからの時間*/
	float m_timer = 0.0f;

};
