#include "stdafx.h"
#include "Torch.h"
#include "Magic.h"
#include "SoundManager.h"


namespace
{
	/** TODO: jsonなどで設定できるようにしたい */

	/** たいまつの色 */
	static const Vector3 POINT_LIGHT_COLOR = Vector3(1.8f, 0.5f, 0.0f);
	/** たいまつの範囲 */
	static constexpr float POINT_LIGHT_RANGE = 1000.0f;
	/** たいまつの影響度(1なら線形補完的に影響度が変わる) */
	static constexpr float POINT_LIGHT_AFFECT_POW_PARAMETER = 0.7;


	/** 炎のエフェクトの番号（FloorTorch と同じ番号） */
	static constexpr int FLAME_EFFECT_NUMBER = static_cast<int>(EnMagicType::Max) * 2;
	static constexpr float FLAME_EFFECT_SCALE = 1.3f;
	/** 炎の根もとの位置（手の骨 hand_L から見た位置） */
	static const Vector3 FLAME_ROOT_POSITION = Vector3(12.22f, -19.91f, -20.61f);
	/** 柄を握っている所（手の骨 hand_L から見た位置）。たいまつはここを中心に揺れる */
	static const Vector3 GRIP_POSITION = Vector3(-1.76f, 2.17f, -2.15f);

	/** 揺れのばねの強さ（大きいほど早く戻る） */
	static constexpr float SWAY_SPRING = 250.0f;//TODO(仕様未定)
	/** 揺れの止まりやすさ（大きいほど早く揺れがおさまる） */
	static constexpr float SWAY_DAMPING = 14.0f;//TODO(仕様未定)
	/** 棒の先が、揺れていないときの位置から離れてよい長さ（棒の長さは約 32 なので、6 で約 11 度） */
	static constexpr float SWAY_MAX_DISTANCE = 6.0f;//TODO(仕様未定)

	/** 歩く・走るときに、棒の先を左右に振る幅 */
	static constexpr float SWAY_STEP_WIDTH = 1.25f;//TODO(仕様未定)
	/** 左右に振る速さ（動く速さにこれを掛ける。走り 480 で 1 秒に 1.5 往復くらい） */
	static constexpr float SWAY_STEP_RATE = 0.0196f;//TODO(仕様未定)
	/** 歩きの速さ。揺れ方はこの速さのときを基準にして、走るときも同じくらいの揺れ方にする */
	static constexpr float SWAY_WALK_SPEED = 240.0f;//TODO(仕様未定)
	/** これより遅いときは、止まっているとして振らない */
	static constexpr float SWAY_MIN_SPEED = 100.0f;//TODO(仕様未定)

	/** 走るときに、手の回転をゆっくり追いかける速さ（1 秒あたり。小さいほど手首の回りが和らぐ） */
	static constexpr float RUN_SMOOTH_SPEED = 3.0f;//TODO(仕様未定)
	/** 歩き・走りが切りかわるときに、回転を混ぜかえる速さ（1 秒あたり。4 なら 0.25 秒で切りかわる） */
	static constexpr float RUN_BLEND_SPEED = 4.0f;//TODO(仕様未定)

	/** 光の揺らぎの大きさ（0.15 なら、明るさが 0.85 倍〜1.15 倍の間で変わる） */
	static constexpr float FLICKER_WIDTH = 0.15f;//TODO(仕様未定)
	/** 3つの sin 波の速さ（1秒に進む角度。ラジアン）。遅い波・中くらいの波・速い波 */
	static constexpr float FLICKER_SPEED_1 = 3.1f;//TODO(仕様未定)
	static constexpr float FLICKER_SPEED_2 = 7.7f;//TODO(仕様未定)
	static constexpr float FLICKER_SPEED_3 = 17.3f;//TODO(仕様未定)
	/** 3つの sin 波の強さ。足すと 1 になるので、合わせた波は -1〜1 に収まる */
	static constexpr float FLICKER_WEIGHT_1 = 0.5f;//TODO(仕様未定)
	static constexpr float FLICKER_WEIGHT_2 = 0.3f;//TODO(仕様未定)
	static constexpr float FLICKER_WEIGHT_3 = 0.2f;//TODO(仕様未定)
	/** 2つ目と3つ目の波の始まりをずらす角度（3つの山が同時に来ないように） */
	static constexpr float FLICKER_SHIFT_2 = 1.3f;
	static constexpr float FLICKER_SHIFT_3 = 4.1f;
}


Torch::Torch(SoundManager* soundManager)
{
	/** 火がつく音を 1 回鳴らし、持っている間は燃える音をくり返す */
	soundManager->PlaySE(EnSound::TorchFire);
	m_burnSound = soundManager->PlayLoopSE(EnSound::TorchBurn);

	m_pointLight = g_sceneLight->NewPointLight();
	m_pointLight ->SetColor(POINT_LIGHT_COLOR);
	m_pointLight ->SetRange(POINT_LIGHT_RANGE);
	m_pointLight ->SetAffectPowParam(POINT_LIGHT_AFFECT_POW_PARAMETER);

	/** 手の骨の向きをそのまま使うので、Y を上として読み込む */
	m_handModel.Init("Assets/modelData/torchHand.tkm", nullptr, 0, enModelUpAxisY);

	EffectEngine::GetInstance()->ResistEffect(FLAME_EFFECT_NUMBER, u"Assets/effect/torchFlame.efk");

	m_flameEffect = NewGO<EffectEmitter>(0);
	m_flameEffect->Init(FLAME_EFFECT_NUMBER);
	m_flameEffect->SetScale(Vector3(FLAME_EFFECT_SCALE, FLAME_EFFECT_SCALE, FLAME_EFFECT_SCALE));
	m_flameEffect->Play();
}


Torch::~Torch()
{
	if (g_sceneLight != nullptr && m_pointLight != nullptr) {
		g_sceneLight->DeletePointLight(m_pointLight);
		m_pointLight = nullptr;
	}

	if (m_flameEffect != nullptr) {
		m_flameEffect->Stop();
		m_flameEffect = nullptr;
	}

	/** 燃える音はくり返しなので、たいまつを消すときに止める */
	if (m_burnSound != nullptr) {
		DeleteGO(m_burnSound);
		m_burnSound = nullptr;
	}
}



void Torch::Update(const Vector3& position)
{
	/** 光の揺らぎ。速さのちがう sin 波を3つ足して、炎らしい不規則な明るさにする */
	m_flickerTime += g_gameTime->GetFrameDeltaTime();
	float wave = sinf(m_flickerTime * FLICKER_SPEED_1) * FLICKER_WEIGHT_1;
	wave += sinf(m_flickerTime * FLICKER_SPEED_2 + FLICKER_SHIFT_2) * FLICKER_WEIGHT_2;
	wave += sinf(m_flickerTime * FLICKER_SPEED_3 + FLICKER_SHIFT_3) * FLICKER_WEIGHT_3;

	/** 元の明るさを 1 として、揺らぎのぶんだけ明るくしたり暗くしたりする */
	float brightness = 1.0f + wave * FLICKER_WIDTH;
	m_pointLight->SetColor(POINT_LIGHT_COLOR * brightness);

	m_pointLight->SetPosition(position);
	m_pointLight->Update();
}


void Torch::UpdateHand(Bone* handBone, bool isRun)
{
	Vector3 position;
	Quaternion rotation;
	Vector3 scale;
	handBone->CalcWorldTRS(position, rotation, scale);

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	/**
	 * 走りのアニメは、腕を振るときに手首も大きく回る。
	 * そのままだと、握る所は大きく動くのに棒の先はほとんど動かず、先を中心に回って見える。
	 * そこで、手の回転をゆっくり追いかける回転を作り、走るときはそちらを使う。
	 * 細かい手首の回りが消えて、握る所といっしょに棒が運ばれ、握る所を中心に揺れて見える。
	 */
	if (m_isFirstUpdateHand) {
		m_smoothRotation = rotation;
	}
	float smoothRate = RUN_SMOOTH_SPEED * deltaTime;
	if (smoothRate > 1.0f) {
		smoothRate = 1.0f;
	}
	m_smoothRotation.Slerp(smoothRate, m_smoothRotation, rotation);

	/** 歩き・走りが切りかわったときに、向きが急に変わらないよう少しずつ混ぜる */
	if (isRun) {
		m_runBlend += RUN_BLEND_SPEED * deltaTime;
		if (m_runBlend > 1.0f) {
			m_runBlend = 1.0f;
		}
	}
	else {
		m_runBlend -= RUN_BLEND_SPEED * deltaTime;
		if (m_runBlend < 0.0f) {
			m_runBlend = 0.0f;
		}
	}
	Quaternion handRotation;
	handRotation.Slerp(m_runBlend, rotation, m_smoothRotation);

	/** 握る所は手の骨のとおりの場所に置く */
	Vector3 gripPosition = GRIP_POSITION;
	handBone->GetWorldMatrix().Apply(gripPosition);

	/** 向きは handRotation にして、握る所がずれないように、モデルの位置を決め直す */
	Vector3 gripOffset = GRIP_POSITION;
	gripOffset.x *= scale.x;
	gripOffset.y *= scale.y;
	gripOffset.z *= scale.z;
	handRotation.Apply(gripOffset);
	position = gripPosition - gripOffset;
	rotation = handRotation;

	/** 揺れていないときの棒の先の位置 */
	Vector3 targetPosition = FLAME_ROOT_POSITION;
	targetPosition.x *= scale.x;
	targetPosition.y *= scale.y;
	targetPosition.z *= scale.z;
	handRotation.Apply(targetPosition);
	targetPosition += position;

	Vector3 restDirection = targetPosition - gripPosition;
	float length = restDirection.Length();
	restDirection.Normalize();

	if (m_isFirstUpdateHand || deltaTime <= 0.0f) {
		m_tipPosition = targetPosition;
		m_tipVelocity = Vector3::Zero;
		m_oldTargetPosition = targetPosition;
		m_isFirstUpdateHand = false;
	}
	else {
		/** 揺れていないときの棒の先の速さ（手といっしょに動く速さ） */
		Vector3 targetVelocity = (targetPosition - m_oldTargetPosition) / deltaTime;
		m_oldTargetPosition = targetPosition;

		/** 歩く・走るときは、足の運びに合わせて引っぱる先を左右に振る */
		Vector3 swayTarget = targetPosition;
		Vector3 moveVelocity = targetVelocity;
		moveVelocity.y = 0.0f;
		float moveSpeed = moveVelocity.Length();
		if (moveSpeed > SWAY_MIN_SPEED) {
			m_stepTime += moveSpeed * SWAY_STEP_RATE * deltaTime;

			moveVelocity.Normalize();
			Vector3 side = Cross(Vector3::AxisY, moveVelocity);

			/** 振る幅は歩きのときでいちばん大きくし、走ってもそれ以上大きくしない */
			float power = moveSpeed / SWAY_WALK_SPEED;
			if (power > 1.0f) {
				power = 1.0f;
			}
			swayTarget += side * sinf(m_stepTime) * SWAY_STEP_WIDTH * power;
		}

		/** ばね：棒の先を、引っぱる先へ引っぱる。手といっしょに動く分は止めない */
		Vector3 force = (swayTarget - m_tipPosition) * SWAY_SPRING - (m_tipVelocity - targetVelocity) * SWAY_DAMPING;
		m_tipVelocity += force * deltaTime;
		m_tipPosition += m_tipVelocity * deltaTime;

		/** 揺れすぎないようにする */
		Vector3 diff = m_tipPosition - targetPosition;
		if (diff.Length() > SWAY_MAX_DISTANCE) {
			diff.Normalize();
			m_tipPosition = targetPosition + diff * SWAY_MAX_DISTANCE;
		}
	}

	/** 棒の長さは変えないので、握る所から同じ長さの所に置き直す */
	Vector3 swayDirection = m_tipPosition - gripPosition;
	swayDirection.Normalize();
	m_tipPosition = gripPosition + swayDirection * length;

	/** 揺れていない向きから揺れた向きへの回転 */
	Quaternion swayRotation = Quaternion::Identity;
	Vector3 axis = Cross(restDirection, swayDirection);
	float sinAngle = axis.Length();
	if (sinAngle > 0.0001f) {
		axis.Normalize();
		float angle = atan2f(sinAngle, Dot(restDirection, swayDirection));
		swayRotation.SetRotation(axis, angle);
	}

	/** モデルを、握る所を中心に揺れた分だけ回す */
	Vector3 gripToBone = position - gripPosition;
	swayRotation.Apply(gripToBone);
	position = gripPosition + gripToBone;
	rotation.Multiply(rotation, swayRotation);

	m_handModel.SetPosition(position);
	m_handModel.SetRotation(rotation);
	m_handModel.SetScale(scale);
	m_handModel.Update();

	/** 炎は揺れた棒の先から出す */
	m_flameEffect->SetPosition(m_tipPosition);
}


void Torch::Draw(RenderContext& rc)
{
	m_handModel.Draw(rc);
}

void Torch::PauseSound()
{
	if (m_burnSound != nullptr) {
		m_burnSound->Pause();
	}
}

void Torch::ResumeSound()
{
	if (m_burnSound != nullptr) {
		m_burnSound->Play(true);
	}
}

