#pragma once

class FloorTorch :public IGameObject
{
public:

	FloorTorch() {};
	~FloorTorch();

	bool Start()override;
	void Render(RenderContext& rc)override;

	void SetPosition(Vector3 position) { m_position = position; }

private:

	ModelRender m_torch;
	SPointLight* m_setTorchLight = nullptr;
	Vector3 m_position;

};

