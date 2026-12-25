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

	/**三人称のとき、注視点はプレイヤーの足もとからこの高さ*/
	static constexpr float TARGET_HEIGHT = 80.0f;

	/**一人称のときの目の位置（プレイヤーの足もとから。魔法使いのモデルの顔の前。一人称の腕のモデル（AssetSource/wizard/fp/build_arms_fp.py の EYE）と合わせる）*/
	static constexpr float FIRST_PERSON_EYE_HEIGHT = 116.0f;
	static constexpr float FIRST_PERSON_EYE_FORWARD = 4.0f;
	/**一人称のとき、目から正面のこの長さ先を見る*/
	static constexpr float FIRST_PERSON_LOOK_LENGTH = 100.0f;

	/**カメラが一人称から三人称に引くまでの時間（秒）*/
	static constexpr float CAMERA_CHANGE_TIME = 5.0f;//TODO(仕様未定)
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
	if (m_scene == EnScene::Start)
	{
		UpdateFirstPerson();
		return;
	}

	if (m_scene == EnScene::CameraChange)
	{
		UpdateCameraChange();
		return;
	}

	/**クリア画面とポーズ中は、今の向きのまま止める*/
	if (m_scene == EnScene::Clear || m_scene == EnScene::Pause)
	{
		return;
	}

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
	qRot.SetRotationDeg(Vector3::AxisY, 2.5f * x);
	qRot.Apply(m_toCameraPos);

	/**左右の入力の向きを覚える*/
	Vector3 toCameraPosAfterY = m_toCameraPos;

	//X軸周りの回転。
	Vector3 axisX;
	axisX.Cross(Vector3::AxisY, m_toCameraPos);
	axisX.Normalize();
	qRot.SetRotationDeg(axisX, 2.5f * y);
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

float GameCamera::GetCameraChangeRate()const
{
	float rate = m_cameraChangeTimer / CAMERA_CHANGE_TIME;
	if (rate > 1.0f)
	{
		rate = 1.0f;
	}
	return rate;
}

bool GameCamera::IsCameraChangeEnd()const
{
	return m_cameraChangeTimer >= CAMERA_CHANGE_TIME;
}

void GameCamera::CalcFirstPerson(Vector3& position, Vector3& target)const
{
	position = m_player->GetPosition();
	position.y += FIRST_PERSON_EYE_HEIGHT;
	position += START_SCENE_FORWARD * FIRST_PERSON_EYE_FORWARD;

	target = position + START_SCENE_FORWARD * FIRST_PERSON_LOOK_LENGTH;
}

void GameCamera::UpdateFirstPerson()
{
	Vector3 position;
	Vector3 target;
	CalcFirstPerson(position, target);

	m_springCamera.SetTarget(target);
	m_springCamera.SetPosition(position);
	/**ばねで遅れないよう、毎フレームその場所に置く*/
	m_springCamera.Refresh();
	m_springCamera.Update();
}

void GameCamera::UpdateCameraChange()
{
	m_cameraChangeTimer += g_gameTime->GetFrameDeltaTime();

	/**一人称の視点と注視点*/
	Vector3 firstPosition;
	Vector3 firstTarget;
	CalcFirstPerson(firstPosition, firstTarget);

	/**三人称の視点と注視点（ゲームが始まったときと同じ場所）*/
	Vector3 thirdTarget = m_player->GetPosition();
	thirdTarget.y += TARGET_HEIGHT;
	const Vector3 thirdPosition = thirdTarget + m_toCameraPos;

	/**始めと終わりをゆっくりにする（0〜1 を S 字の 0〜1 に変える）*/
	float rate = GetCameraChangeRate();
	rate = rate * rate * (3.0f - 2.0f * rate);

	Vector3 position;
	position.Lerp(rate, firstPosition, thirdPosition);
	Vector3 target;
	target.Lerp(rate, firstTarget, thirdTarget);

	m_springCamera.SetTarget(target);
	m_springCamera.SetPosition(position);
	m_springCamera.Refresh();
	m_springCamera.Update();

	/**ゲームが始まったとき、ばねカメラがワープとまちがえないようにする*/
	m_oldTarget = thirdTarget;
}
