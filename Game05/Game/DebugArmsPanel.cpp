#include "stdafx.h"
#include "DebugArmsPanel.h"
#include "FirstPersonArms.h"

void DebugArmsPanel::Init(FirstPersonArms* arms)
{
	m_arms = arms;

	m_panel.Register("Game", "FirstPersonArms", [this]() {
		Draw();
	});
}

void DebugArmsPanel::Draw()
{
	if (m_arms == nullptr)
	{
		ImGui::Text("FirstPersonArms is nullptr");
		return;
	}

	ImGui::Text("Start screen only. Arms are drawn while lit (B: torch / ZR: magic).");

	//ずらす量（x = 横、y = 上、z = 前。魔法使いから見た向き）
	Vector3 offset = m_arms->GetOffset();
	float offsetValues[3] = { offset.x, offset.y, offset.z };
	if (ImGui::DragFloat3("Offset (side, up, forward)", offsetValues, 0.1f))
	{
		m_arms->SetOffset(Vector3(offsetValues[0], offsetValues[1], offsetValues[2]));
	}

	//回す角度（度）
	Vector3 rotationDeg = m_arms->GetRotationDeg();
	float rotationValues[3] = { rotationDeg.x, rotationDeg.y, rotationDeg.z };
	if (ImGui::DragFloat3("Rotation deg (pitch, yaw, roll)", rotationValues, 0.2f))
	{
		m_arms->SetRotationDeg(Vector3(rotationValues[0], rotationValues[1], rotationValues[2]));
	}

	//大きさ
	float scale = m_arms->GetScale();
	if (ImGui::DragFloat("Scale", &scale, 0.005f, 0.1f, 3.0f))
	{
		m_arms->SetScale(scale);
	}

	if (ImGui::Button("Reset"))
	{
		m_arms->SetOffset(Vector3::Zero);
		m_arms->SetRotationDeg(Vector3::Zero);
		m_arms->SetScale(1.0f);
	}

	//決めた値を書き写すための表示
	ImGui::Separator();
	ImGui::Text("offset   = (%.2f, %.2f, %.2f)", offsetValues[0], offsetValues[1], offsetValues[2]);
	ImGui::Text("rotation = (%.2f, %.2f, %.2f)", rotationValues[0], rotationValues[1], rotationValues[2]);
	ImGui::Text("scale    = %.3f", scale);
}
