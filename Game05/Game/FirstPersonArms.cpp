#include "stdafx.h"
#include "FirstPersonArms.h"

namespace
{
	/**杖の骨から見た、杖の先の位置（魔法使いのモデルから測った値）*/
	static const Vector3 STAFF_TIP_POSITION = Vector3(-0.1f, 32.0f, 1.6f);
}

FirstPersonArms::FirstPersonArms()
{
	m_animationClip[0].Load("Assets/animData/wizard_fp.tka");
	m_animationClip[0].SetLoopFlag(true);

	/**魔法使いと同じく Z を上として読む（骨も魔法使いと同じ wizardArmsFP.tks）*/
	m_modelRender.Init("Assets/modelData/wizardArmsFP.tkm", m_animationClip, 1, enModelUpAxisZ);
	m_modelRender.PlayAnimation(0);

	m_torchHandBoneId = m_modelRender.FindBoneID(L"hand_L");
	m_staffBoneId = m_modelRender.FindBoneID(L"staff");
}

void FirstPersonArms::Update(const Vector3& position, const Quaternion& rotation)
{
	/**ずらす量を、魔法使いの向きに合わせて回す*/
	Vector3 offset = m_offset;
	rotation.Apply(offset);

	/**魔法使いの向きに、デバッグ GUI で決めた回転を足す*/
	Quaternion offsetRotation;
	offsetRotation.SetRotationDegY(m_rotationDeg.y);
	Quaternion rotationX;
	rotationX.SetRotationDegX(m_rotationDeg.x);
	offsetRotation.Multiply(rotationX, offsetRotation);
	Quaternion rotationZ;
	rotationZ.SetRotationDegZ(m_rotationDeg.z);
	offsetRotation.Multiply(rotationZ, offsetRotation);
	Quaternion finalRotation;
	finalRotation.Multiply(offsetRotation, rotation);

	m_modelRender.SetPosition(position + offset);
	m_modelRender.SetRotation(finalRotation);
	m_modelRender.SetScale(Vector3(m_scale, m_scale, m_scale));
	m_modelRender.Update();
}

void FirstPersonArms::Draw(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}

Vector3 FirstPersonArms::GetTorchHandPosition()const
{
	return GetBonePosition(m_torchHandBoneId);
}

Vector3 FirstPersonArms::GetStaffTipPosition()const
{
	/**杖の骨のワールド行列で、杖の先の位置を動かす*/
	Vector3 position = STAFF_TIP_POSITION;
	m_modelRender.GetBone(m_staffBoneId)->GetWorldMatrix().Apply(position);
	return position;
}

Vector3 FirstPersonArms::GetBonePosition(const int boneId)const
{
	/**骨のワールド行列で、骨の原点（0, 0, 0）を動かすと、骨のワールドの位置になる*/
	Vector3 position = Vector3::Zero;
	m_modelRender.GetBone(boneId)->GetWorldMatrix().Apply(position);
	return position;
}
