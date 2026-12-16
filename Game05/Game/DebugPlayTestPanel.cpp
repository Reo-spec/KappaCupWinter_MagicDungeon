#include "stdafx.h"
#include "DebugPlayTestPanel.h"
#include "Map.h"
#include "Player.h"

void DebugPlayTestPanel::Init(Map* map, Player* player)
{
	m_map = map;
	m_player = player;

	m_panel.Register("Game", "PlayTest", [this]() {
		Draw();
	});
}

void DebugPlayTestPanel::Draw()
{
	if (m_map == nullptr || m_player == nullptr)
	{
		ImGui::Text("Map or Player is nullptr");
		return;
	}

	//選びなおしたときだけ、Map をとおして敵みんなに伝える（止めると攻撃だけは同時に入らない）
	ImGui::Text("Enemies");
	bool isChanged = false;
	if (ImGui::RadioButton("Normal", &m_enemyMode, 0))
	{
		isChanged = true;
	}
	ImGui::SameLine();
	if (ImGui::RadioButton("Stop", &m_enemyMode, 1))
	{
		isChanged = true;
	}
	ImGui::SameLine();
	if (ImGui::RadioButton("Attack only", &m_enemyMode, 2))
	{
		isChanged = true;
	}
	if (isChanged)
	{
		m_map->SetEnemyStop(m_enemyMode == 1);
		m_map->SetEnemyAttackOnly(m_enemyMode == 2);
	}
	ImGui::Text("Stop: no move, no attack, no animation (damage OK)");
	ImGui::Text("Attack only: no move, face player, attack as usual");

	ImGui::Separator();

	if (ImGui::Checkbox("Shot to player forward", &m_isShotToPlayerForward))
	{
		m_player->SetShotToPlayerForward(m_isShotToPlayerForward);
	}
	if (m_isShotToPlayerForward)
	{
		ImGui::Text("Magic direction: player forward");
	}
	else
	{
		ImGui::Text("Magic direction: camera forward");
	}
}
