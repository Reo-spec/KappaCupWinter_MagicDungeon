#pragma once

/**
 * スタート画面（一人称）で見せる、魔法使いの腕
 * 魔法使いのモデルから腕だけを取り出したモデル（wizardArmsFP.tkm）に、
 * 一人称の構えと息のゆれのアニメーション（wizard_fp.tka）を流す
 * 骨は魔法使いと同じなので、左手の骨（hand_L）にたいまつを持たせられる。右手には杖を持ち、杖の先から魔法を撃つ
 * Player が持つ
 */
class FirstPersonArms : public Noncopyable
{
public:
	FirstPersonArms();

	/**
	 * 魔法使いの足もとの位置と向きに合わせて動かす
	 * 魔法使いの体と同じ場所に置けば、腕は目の前に来る（モデルがそう作ってある）
	 */
	void Update(const Vector3& position, const Quaternion& rotation);

	void Draw(RenderContext& rc);

	/**たいまつを持たせる左手の骨*/
	Bone* GetTorchHandBone()const { return m_modelRender.GetBone(m_torchHandBoneId); }

	/**左手（たいまつ）の、ワールドの位置*/
	Vector3 GetTorchHandPosition()const;
	/**杖の先（魔法を出す所）の、ワールドの位置*/
	Vector3 GetStaffTipPosition()const;

	/**デバッグ GUI で、ずらす量を変えるために使う（魔法使いから見た向き。x = 横、y = 上、z = 前）*/
	const Vector3& GetOffset()const { return m_offset; }
	void SetOffset(const Vector3& offset) { m_offset = offset; }
	/**回す角度（度）。x = 上下、y = 左右、z = かたむき*/
	const Vector3& GetRotationDeg()const { return m_rotationDeg; }
	void SetRotationDeg(const Vector3& rotationDeg) { m_rotationDeg = rotationDeg; }
	float GetScale()const { return m_scale; }
	void SetScale(const float scale) { m_scale = scale; }

private:

	/**骨のワールドの位置*/
	Vector3 GetBonePosition(const int boneId)const;

	ModelRender m_modelRender;
	AnimationClip m_animationClip[1];

	/**左手（たいまつ）と杖の骨の番号*/
	int m_torchHandBoneId = -1;
	int m_staffBoneId = -1;

	/**魔法使いの足もとから、ずらす量*/
	Vector3 m_offset = Vector3::Zero;
	/**回す角度（度）*/
	Vector3 m_rotationDeg = Vector3::Zero;
	/**大きさ*/
	float m_scale = 1.0f;
};
