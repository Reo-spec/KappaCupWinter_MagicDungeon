#include "stdafx.h"
#include "DebugLoadTimePanel.h"

DebugLoadTimePanel g_loadTimePanel;

void DebugLoadTimePanel::Init()
{
	m_panel.Register("Game", "LoadTime", [this]() {
		Draw();
	});
}

void DebugLoadTimePanel::Begin(const char* name)
{
	//同じ名前でもう一度測るときは、前の記録を上書きする
	int index = FindOrAddRecord(name);
	if (index == -1)
	{
		return;
	}

	m_records[index].millisecond = 0.0;
	m_records[index].isEnd = false;
	m_records[index].count = 0;
	m_records[index].stopwatch.Start();
}

void DebugLoadTimePanel::End(const char* name)
{
	int index = FindRecord(name);
	if (index == -1)
	{
		return;
	}

	//Update のように毎フレーム呼ばれる所でも、最初の1回の時間だけを残す
	if (m_records[index].isEnd)
	{
		return;
	}

	m_records[index].stopwatch.Stop();
	m_records[index].millisecond = m_records[index].stopwatch.GetElapsedMillisecond();
	m_records[index].isEnd = true;
	m_records[index].count = 1;
}

void DebugLoadTimePanel::BeginSum(const char* name)
{
	//Begin とちがい、前の時間と回数は消さない
	int index = FindOrAddRecord(name);
	if (index == -1)
	{
		return;
	}

	m_records[index].stopwatch.Start();
}

void DebugLoadTimePanel::EndSum(const char* name)
{
	int index = FindRecord(name);
	if (index == -1)
	{
		return;
	}

	m_records[index].stopwatch.Stop();
	m_records[index].millisecond += m_records[index].stopwatch.GetElapsedMillisecond();
	m_records[index].isEnd = true;
	m_records[index].count++;
}

void DebugLoadTimePanel::Clear()
{
	m_recordCount = 0;
}

int DebugLoadTimePanel::FindRecord(const char* name)
{
	for (int i = 0; i < m_recordCount; i++)
	{
		if (strcmp(m_records[i].name, name) == 0)
		{
			return i;
		}
	}
	return -1;
}

int DebugLoadTimePanel::FindOrAddRecord(const char* name)
{
	int index = FindRecord(name);
	if (index != -1)
	{
		return index;
	}

	if (m_recordCount >= RECORD_MAX)
	{
		return -1;
	}

	index = m_recordCount;
	m_recordCount++;
	strcpy_s(m_records[index].name, name);
	m_records[index].millisecond = 0.0;
	m_records[index].isEnd = false;
	m_records[index].count = 0;
	return index;
}

void DebugLoadTimePanel::Draw()
{
	//いちばん時間がかかったものを目立たせるために、最大を先に探す
	double maxMillisecond = 0.0;
	for (int i = 0; i < m_recordCount; i++)
	{
		if (m_records[i].isEnd && m_records[i].millisecond > maxMillisecond)
		{
			maxMillisecond = m_records[i].millisecond;
		}
	}

	//今のフレームレート（1フレームにかかった時間から出す）
	float frameSecond = g_gameTime->GetFrameDeltaTime();
	float fps = 0.0f;
	if (frameSecond > 0.0f)
	{
		fps = 1.0f / frameSecond;
	}
	ImGui::Text("FPS : %.1f  (%.2f ms / frame)", fps, frameSecond * 1000.0f);

	//目標のフレームレート（エンジンの設定）で、1フレームに使える時間
	int maxFps = g_engine->GetFrameRateInfo().maxFPS;
	double oneFrameMillisecond = 1000.0 / maxFps;
	ImGui::Text("Target : %d FPS  (%.2f ms / frame)", maxFps, oneFrameMillisecond);

	ImGui::Text("count : %d", m_recordCount);
	ImGui::Separator();

	for (int i = 0; i < m_recordCount; i++)
	{
		if (m_records[i].isEnd == false)
		{
			ImGui::Text("%-32s : (not End)", m_records[i].name);
			continue;
		}

		//一番長いものとの比（バーの長さ）
		float rate = 0.0f;
		if (maxMillisecond > 0.0)
		{
			rate = static_cast<float>(m_records[i].millisecond / maxMillisecond);
		}

		//かかった時間が、目標のフレームレートで何フレームぶんか
		double frameCount = m_records[i].millisecond / oneFrameMillisecond;

		char barText[64];
		sprintf_s(barText, "%.1f ms  (%.1f frames)", m_records[i].millisecond, frameCount);

		//何回も測ったもの（BeginSum）は、回数と1回あたりの時間も出す
		if (m_records[i].count > 1)
		{
			sprintf_s(barText, "%.1f ms  (%.1f frames)  x%d  avg %.1f ms",
				m_records[i].millisecond, frameCount, m_records[i].count,
				m_records[i].millisecond / m_records[i].count);
		}
		ImGui::Text("%-32s", m_records[i].name);
		ImGui::SameLine();
		ImGui::ProgressBar(rate, ImVec2(400.0f, 0.0f), barText);
	}

	ImGui::Separator();

	if (ImGui::Button("Clear"))
	{
		Clear();
	}
}
