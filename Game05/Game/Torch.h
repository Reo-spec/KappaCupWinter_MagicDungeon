#pragma once

class SoundManager;


/**
 * たいまつ
 */
class Torch : public Noncopyable
{
private:
	SPointLight* m_pointLight = nullptr;

	/**手に持つたいまつのモデル*/
	ModelRender m_handModel;

	/**たいまつの炎のエフェクト*/
	EffectEmitter* m_flameEffect = nullptr;

	/**揺れている棒の先（炎の根もと）の位置と速さ*/
	Vector3 m_tipPosition;
	Vector3 m_tipVelocity;

	/**1フレーム前の、揺れていないときの棒の先の位置*/
	Vector3 m_oldTargetPosition;

	/**歩く・走るときに、棒の先を左右に振るのに使う時間*/
	float m_stepTime = 0.0f;

	/**光の揺らぎに使う時間（秒）*/
	float m_flickerTime = 0.0f;

	/**手の回転を、ゆっくり追いかける回転（走るときに使う）*/
	Quaternion m_smoothRotation;

	/**走るときの回転をどれだけ混ぜるか（0 = 手の回転のまま、1 = ゆっくり追いかける回転）*/
	float m_runBlend = 0.0f;

	/**手に合わせるのが1回目か*/
	bool m_isFirstUpdateHand = true;

	/**持っている間くり返す、燃える音*/
	SoundSource* m_burnSound = nullptr;


public:
	/**火がつく音と燃える音を鳴らすため、音の係を受け取る*/
	Torch(SoundManager* soundManager);
	~Torch();

	void Update(const Vector3& position);

	/**手の骨に合わせて、モデルと炎を動かす*/
	void UpdateHand(Bone* handBone, bool isRun);

	void Draw(RenderContext& rc);

	/**ポーズ中は燃える音を止め、閉じたら続きから鳴らす*/
	void PauseSound();
	void ResumeSound();
};

