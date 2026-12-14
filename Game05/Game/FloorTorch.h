#pragma once

class FloorTorch :public IGameObject
{
public:

	FloorTorch() {};
	~FloorTorch();

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetPosition(Vector3 position) { m_position = position; }

private:

	ModelRender m_torch;
	SPointLight* m_setTorchLight = nullptr;
	EffectEmitter* m_flameEffect = nullptr;
	Vector3 m_position;

	/**光の揺らぎに使う時間（秒）*/
	float m_flickerTime = 0.0f;

};

