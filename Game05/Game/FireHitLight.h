#pragma once

/**
 * 炎の魔法が当たったあと、その場に少し残る光
 * 弾（AttackMagic）が持っていた光を受け取り、だんだん暗くしてから消す
 */
class FireHitLight :public IGameObject
{
public:

	FireHitLight() {};
	~FireHitLight();

	void Update()override;

	/**弾が持っていた光と、その色を受け取る（消すのはこのクラスがやる）*/
	void Init(SPointLight* pointLight, const Vector3& color);

private:

	SPointLight* m_pointLight = nullptr;

	/**受け取ったときの色（ここから暗くしていく）*/
	Vector3 m_color;

	/**受け取ってからの時間（秒）*/
	float m_timer = 0.0f;

};
