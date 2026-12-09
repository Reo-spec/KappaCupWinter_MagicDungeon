#include "stdafx.h"
#include "DebugMagicPanel.h"
#include "MagicManager.h"

void DebugMagicPanel::Init(MagicManager* magicManager)
{
	m_magicManager = magicManager;

	m_panel.Register("Game", "Magic", [this]() {
		Draw();
	});
}

void DebugMagicPanel::Draw()
{
	if (m_magicManager == nullptr)
	{
		ImGui::Text("MagicManager is nullptr");
		return;
	}

	//EnMagicType の順番どおりに名前を並べる（種類を増やしたらここにも足す）
	//名前と EnMagicType の数が合わなくても、ゲームのビルドは止めない
	//名前が足りない種類は「Magic番号」で表示する
	const char* knownNames[] = { "Stone", "Fire", "Ice", "Thunder", "Heal" };
	const int knownNameCount = sizeof(knownNames) / sizeof(knownNames[0]);
	const char* magicNames[static_cast<int>(EnMagicType::Max)];
	char numberNames[static_cast<int>(EnMagicType::Max)][16];
	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		if (i < knownNameCount)
		{
			magicNames[i] = knownNames[i];
		}
		else
		{
			sprintf_s(numberNames[i], "Magic%d", i);
			magicNames[i] = numberNames[i];
		}
	}

	//今持っているかを、種類ごとにチェックボックスに映す
	bool isHave[static_cast<int>(EnMagicType::Max)];
	bool isRemoved = false;

	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		EnMagicType magicType = static_cast<EnMagicType>(i);
		isHave[i] = m_magicManager->CountMagic(magicType) > 0;

		//クリックされたときだけ true になる
		if (ImGui::Checkbox(magicNames[i], &isHave[i]))
		{
			if (isHave[i])
			{
				m_magicManager->AddMagic(magicType);
			}
			else
			{
				isRemoved = true;
			}
		}
	}

	//外したときは、MagicManager を作りたての状態に戻して、
	//チェックが入っている魔法だけを入れ直す（MagicManager に外す関数を作らずに済ませるため）
	//本体の場所は変わらないので、Player や UI が持っているポインタはそのまま使える
	//※持っている個数・スロットの並び・選んでいる番号・クールダウンも最初に戻る
	if (isRemoved)
	{
		*m_magicManager = MagicManager();
		for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
		{
			if (isHave[i])
			{
				m_magicManager->AddMagic(static_cast<EnMagicType>(i));
			}
		}
	}

	ImGui::Separator();

	//スロットの中身と、選んでいる番号
	for (int i = 0; i < 3; i++)
	{
		EnMagicType slotMagic = m_magicManager->GetNumberISlot(i);
		const char* slotName = "None";
		if (slotMagic != EnMagicType::None)
		{
			slotName = magicNames[static_cast<int>(slotMagic)];
		}
		const char* selectMark = (i == m_magicManager->GetSelectedSlot()) ? "<" : "";
		ImGui::Text("slot%d : %s %s", i, slotName, selectMark);
	}

	ImGui::Separator();

	//入れ替えの確認：今選んでいるスロットを変える
	ImGui::Text("Select slot");
	for (int i = 0; i < 3; i++)
	{
		char buttonName[32];
		sprintf_s(buttonName, "slot%d", i);
		ImGui::SameLine();
		if (ImGui::Button(buttonName))
		{
			m_magicManager->SetSelectedSlot(i);
		}
	}

	//入れ替えの確認：持っている魔法だけボタンを出し、押したら SelectNowMagic を呼ぶ
	ImGui::Text("SelectNowMagic");
	for (int i = 0; i < static_cast<int>(EnMagicType::Max); i++)
	{
		EnMagicType magicType = static_cast<EnMagicType>(i);
		if (m_magicManager->CountMagic(magicType) > 0)
		{
			char buttonName[32];
			sprintf_s(buttonName, "%s##swap", magicNames[i]);
			ImGui::SameLine();
			if (ImGui::Button(buttonName))
			{
				m_magicManager->SelectNowMagic(magicType);
			}
		}
	}

	//今選んでいるスロットを空にする（一覧に出る魔法を増やして、カーソルを確かめるため）
	if (ImGui::Button("Empty selected slot"))
	{
		m_magicManager->SelectNowMagic(EnMagicType::None);
	}
}
