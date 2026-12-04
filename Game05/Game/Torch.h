#pragma once


/**
 * たいまつ
 */
class Torch : public Noncopyable
{
private:
	SPointLight* m_pointLight = nullptr;


public:
	Torch();
	~Torch();

	void Update(const Vector3& position);
};

