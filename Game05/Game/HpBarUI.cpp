#include "stdafx.h"
#include "DebugLoadTimePanel.h"
#include "HpBarUI.h"
#include "Player.h"

/**このクラスはプレイヤーのHPが表示される*/
namespace
{
	static const Vector3 HP_BAR_POSITION = Vector3(-900.0f, 480.0f, 0.0f);
	static const float HP_BAR_WIDTH = 400.0f;
	static const float HP_BAR_HEIGHT = 11.0f;
	static const Vector3 HP_BAR_FRAME_POSITION = Vector3(-956.0f, 480.0f, 0.0f);
	static const float HP_BAR_FRAME_WIDTH = 512.0f;
	static const float HP_BAR_FRAME_HEIGHT = 128.0f;
}

bool HpBarUI::Start() 
{
	g_loadTimePanel.Begin("  HpBarUI::Start");

	m_hpBarFrame.Init("Assets/sprite/hpBarFrame.dds", HP_BAR_FRAME_WIDTH, HP_BAR_FRAME_HEIGHT);
	m_hpBarFrame.SetPivot(Vector2(0.0f, 0.5f));
	m_hpBarFrame.SetPosition(HP_BAR_FRAME_POSITION);
	m_hpBarFrame.Update();

	/**枠と同じ場所・大きさで、光を重ねる*/
	m_hpBarGlow.Init(HP_BAR_FRAME_POSITION, HP_BAR_FRAME_WIDTH, HP_BAR_FRAME_HEIGHT);

	m_maxHpBar.Init(HP_BAR_WIDTH, HP_BAR_HEIGHT, Vector4(0.3f, 0.3f, 0.3f, 1.0f));
	m_maxHpBar.SetPosition(HP_BAR_POSITION);

	/**HPバーの色を緑にしている*/
	m_hpBar.Init(HP_BAR_WIDTH, HP_BAR_HEIGHT, Vector4(0.72f, 0.06f, 0.06f, 1.0f));

	m_hpBar.SetPosition(HP_BAR_POSITION);

	g_loadTimePanel.End("  HpBarUI::Start");
	return true;

}

void HpBarUI::Update()
{
	/**プレイヤーがいないフレームでも光が止まらないように、一番上で時間を進める*/
	m_hpBarGlow.Update();

	if (m_player == nullptr) {
		return;
	}

	int hp = m_player->GetHp();
	int maxHp = m_player->GetMaxHp();

	if (m_initialMaxHp == 0) {
		m_initialMaxHp = maxHp;
	}

	/**最大HPが0だと0で割ってしまうから何もしない*/
	if (m_initialMaxHp <= 0) {
		return;
	}

	//後ろの灰色：今の最大HP ÷ 最初の最大HP（死ぬたびに短くなる）
	float maxHpRatio = static_cast<float>(maxHp) / static_cast<float>(m_initialMaxHp);

	/**補完の割合を求めている*/
	float ratio = static_cast<float>(hp) / static_cast<float>(m_initialMaxHp);

	m_maxHpBar.SetRatio(maxHpRatio);
	m_hpBar.SetRatio(ratio);

	/**緑のバーと同じ割合を、光のシェーダーにも伝える*/
	m_hpBarGlow.SetHpRate(ratio);

}

void HpBarUI::Render(RenderContext& rc) 
{
	m_hpBarFrame.Draw(rc);
	/**枠のあと・バーの前に描く（枠より前だと、枠におおわれて光が消える）*/
	m_hpBarGlow.Draw(rc);
	m_maxHpBar.Render(rc);
	m_hpBar.Render(rc);
}
