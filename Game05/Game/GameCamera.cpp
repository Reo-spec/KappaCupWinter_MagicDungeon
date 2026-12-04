#include "stdafx.h"
#include "DebugLoadTimePanel.h"
#include "GameCamera.h"
#include "Player.h"

namespace
{
	/**１フレームでこれより動いたらワープしたとみなす位置*/
	static constexpr float WARP_DISTANCE = 1000.0f;//TODO(仕様未定)

	static constexpr float CAMERA_MIN_DIRECTION_Y = -0.18f;//TODO(仕様未定)
	static constexpr float CAMERA_MAX_DIRECTION_Y = 0.9f;//TODO(仕様未定)
}

GameCamera::GameCamera()
{
}

GameCamera::~GameCamera()
{
}

bool GameCamera::Start()
{
	g_loadTimePanel.Begin("  GameCamera::Start");
	//注視点から視点までのベクトルを設定。
	m_toCameraPos.Set(0.0f, 125.0f, -250.0f);
	//プレイヤーのインスタンスを探す。
	m_player = FindGO<Player>("player");

	//カメラのニアクリップとファークリップを設定する。
	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(15000.0f);

	//ばねカメラの初期化。
	m_springCamera.Init(
		*g_camera3D,		//ばねカメラの処理を行うカメラを指定する。
		1000.0f,			//カメラの移動速度の最大値。
		true,				//カメラと地形とのあたり判定を取るかどうかのフラグ。trueだとあたり判定を行う。
		5.0f				//カメラに設定される球体コリジョンの半径。第３引数がtrueの時に有効になる。
	);

	/**最初の注視点を覚えっておく*/
	m_oldTarget = m_player->GetPosition();
	m_oldTarget.y += 80.0f;

	g_loadTimePanel.End("  GameCamera::Start");
	return true;
}

void GameCamera::Update()
{

	//カメラを更新。
	//注視点を計算する。
	Vector3 target = m_player->GetPosition();
	//プレイヤの足元からちょっと上を注視点とする。
	target.y += 80.0f;
	
	/**プレイヤーがワープしたら*/
	Vector3 moveDiff = target - m_oldTarget;
	if (moveDiff.Length() >= WARP_DISTANCE) 
	{
		m_springCamera.Refresh();
	}

	m_oldTarget = target;

	Vector3 toCameraPosOld = m_toCameraPos;
	//パッドの入力を使ってカメラを回す。
	float x = g_pad[0]->GetRStickXF();
	float y = g_pad[0]->GetRStickYF();
	//Y軸周りの回転
	Quaternion qRot;
	qRot.SetRotationDeg(Vector3::AxisY, 3.0f * x);
	qRot.Apply(m_toCameraPos);

	/**左右の入力の向きを覚える*/
	Vector3 toCameraPosAfterY = m_toCameraPos;

	//X軸周りの回転。
	Vector3 axisX;
	axisX.Cross(Vector3::AxisY, m_toCameraPos);
	axisX.Normalize();
	qRot.SetRotationDeg(axisX, 3.0f * y);
	qRot.Apply(m_toCameraPos);
	//カメラの回転の上限をチェックする。
	//注視点から視点までのベクトルを正規化する。
	//正規化すると、ベクトルの大きさが１になる。
	//大きさが１になるということは、ベクトルから強さがなくなり、方向のみの情報となるということ。
	Vector3 toPosDir = m_toCameraPos;
	toPosDir.Normalize();
	if (toPosDir.y < CAMERA_MIN_DIRECTION_Y) {
		//カメラが下向きすぎ。
		m_toCameraPos = toCameraPosAfterY;
	}
	else if (toPosDir.y > CAMERA_MAX_DIRECTION_Y) {
		//カメラが上向きすぎ。
		m_toCameraPos = toCameraPosAfterY;
	}

	//視点を計算する。
	Vector3 pos = target + m_toCameraPos;
	//メインカメラに注視点と視点を設定する。
	m_springCamera.SetTarget(target);
	m_springCamera.SetPosition(pos);

	//カメラの更新。
	m_springCamera.Update();
}