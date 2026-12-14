#pragma once

/**ゲームの場面*/
enum class EnScene : uint8_t
{
	Start,			/**スタート画面（一人称。たいまつと魔法だけ使える）*/
	CameraChange,	/**カメラが一人称から三人称に引いている間*/
	Play,			/**ゲーム*/
	Clear,			/**クリア画面（リザルト）。後ろのダンジョンは止める*/
};

/**スタート画面で向く方向（スタート通路の奥）。プレイヤーとカメラが使う*/
static const Vector3 START_SCENE_FORWARD = Vector3(0.0f, 0.0f, 1.0f);
