#include "stdafx.h"
#include "DebugClearPanel.h"
#include "PlayRecord.h"
#include "Game.h"

void DebugClearPanel::Init(PlayRecord* playRecord, Game* game)
{
	m_playRecord = playRecord;
	m_game = game;

	m_panel.Register("Game", "Clear", [this]() {
		Draw();
	});
}

void DebugClearPanel::Draw()
{
	if (m_playRecord == nullptr || m_game == nullptr)
	{
		ImGui::Text("PlayRecord or Game is nullptr");
		return;
	}

	//タイム（時:分:秒）。タイマーはゲームの場面（Play）の間だけ進む
	const int totalSeconds = static_cast<int>(m_playRecord->GetPlayTime());
	ImGui::Text("Time     %d:%02d:%02d  (%.2f sec)", totalSeconds / 3600, (totalSeconds / 60) % 60, totalSeconds % 60, m_playRecord->GetPlayTime());
	ImGui::Text("Defeat   %d", m_playRecord->GetDefeatCount());
	ImGui::Text("Death    %d", m_playRecord->GetDeathCount());
	//収集率は、クリアしたときに Game が数えて入れる（それまでは 0%）
	ImGui::Text("Collect  %d%%  (set at clear)", m_playRecord->GetCollectRate());

	//今のままクリアしたら、どのランクになるか
	const char* rankText = "C";
	switch (m_playRecord->GetRank())
	{
	case EnRank::S:
		rankText = "S";
		break;
	case EnRank::APlus:
		rankText = "A+";
		break;
	case EnRank::A:
		rankText = "A";
		break;
	case EnRank::BPlus:
		rankText = "B+";
		break;
	case EnRank::B:
		rankText = "B";
		break;
	case EnRank::CPlus:
		rankText = "C+";
		break;
	case EnRank::C:
		rankText = "C";
		break;
	}
	ImGui::Text("Rank     %s", rankText);

	ImGui::Separator();

	if (ImGui::Button("Defeat +1"))
	{
		m_playRecord->AddDefeatCount();
	}
	ImGui::SameLine();
	if (ImGui::Button("Defeat +5"))
	{
		for (int i = 0; i < 5; i++)
		{
			m_playRecord->AddDefeatCount();
		}
	}

	if (ImGui::Button("Time +10 sec"))
	{
		m_playRecord->AddPlayTime(10.0f);
	}
	ImGui::SameLine();
	if (ImGui::Button("Time +60 sec"))
	{
		m_playRecord->AddPlayTime(60.0f);
	}

	if (ImGui::Button("Death +1"))
	{
		m_playRecord->AddDeathCount();
	}

	ImGui::Separator();

	//ゴールに着いたのと同じことをする（ゲームの場面のときだけ）
	if (ImGui::Button("Go to clear screen"))
	{
		m_game->GoToClear();
	}
	ImGui::Text("Go to clear: Play scene only");
}
