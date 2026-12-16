#pragma once
#include "Magic.h"

/**音の種類。足すときは Max の前に足して、SoundManager のコンストラクタにファイルのパスを足す*/
enum class EnSound : uint8_t
{
	FireMagicLv1,
	IceMagicLv1,
	ThunderMagicLv1,
	HealMagicLv1,
	FireMagicLv2,
	IceMagicLv2,
	ThunderMagicLv2,
	IceHit,
	ThunderHit,
	MagicSelectSlot,
	MagicRotateUI,
	MenuSelect,
	MenuPressA,
	OpenChest,
	OpenChestLight,
	GetItem,
	CoolDownLvUp,
	PlayerLowHp,
	PlayerDie,
	CantAction,
	SetTorch,
	TorchFire,
	TorchBurn,
	Walk,
	Run,
	DungeonBGM,
	BattleBGM,
	ClearBGM,
	Max,
	None
};

/**
 * 音の係。全部の音のファイルをここで読み込み、ここで鳴らす
 * IGameObject ではない。Game がメンバで本体を持ち、SetSoundManager で配る（MagicManager と同じ）
 */
class SoundManager
{
public:
	SoundManager();
	~SoundManager();

	/**音のファイルをエンジンに登録する（Game::Start から呼ぶ）*/
	void ResistSounds();

	/**音を 1 回鳴らす（どこにいても同じ大きさ）。鳴り終わったらエンジンが消してくれる*/
	void PlaySE(const EnSound sound);

	/**音を 1 回鳴らす。聞く人（プレイヤー）から遠いほど小さくする*/
	void PlaySEAtPosition(const EnSound sound, const Vector3& position);

	/**音をくり返し鳴らす（どこにいても同じ大きさ）
	くり返しの音はエンジンが消してくれないので、止めるときは呼んだ側が DeleteGO する*/
	SoundSource* PlayLoopSE(const EnSound sound);

	/**音をくり返し鳴らす。聞く人から遠いほど小さくする（大きさは鳴らし始めたときのまま）
	止めるときは呼んだ側が DeleteGO する*/
	SoundSource* PlayLoopSEAtPosition(const EnSound sound, const Vector3& position);

	/**魔法を撃った音を鳴らす（種類とレベルから音を選ぶ。音がない魔法は鳴らさない）*/
	void PlayMagicSE(const EnMagicType magicType, const int level, const Vector3& position);

	/**魔法が当たった音を鳴らす（音がない魔法は鳴らさない）*/
	void PlayMagicHitSE(const EnMagicType magicType, const Vector3& position);

	/**ダンジョンの BGM（ふつうの曲と速い曲）を鳴らし始める。速い曲は音量 0 から*/
	void PlayDungeonBGM();

	/**敵に見つかっているかを教える（Game が毎フレーム）*/
	void SetEnemyFound(const bool isEnemyFound) { m_isEnemyFound = isEnemyFound; }

	/**ダンジョンの BGM をフェードアウトして、クリアの BGM にする*/
	void PlayClearBGM();

	/**BGM の音量を入れかえる（Game が毎フレーム呼ぶ）*/
	void UpdateBGM();

	/**聞く人の位置（Game が毎フレーム、プレイヤーの位置を渡す）*/
	void SetListenerPosition(const Vector3& position) { m_listenerPosition = position; }

	/**効果音全体の大きさ（0 〜 1）。メニューの音量の調節画面ができたら、そこから呼ぶ*/
	void SetSEVolume(const float volume) { m_seVolume = volume; }

	/**BGM 全体の大きさ（0 〜 1）。メニューの音量の調節画面ができたら、そこから呼ぶ*/
	void SetBGMVolume(const float volume) { m_bgmVolume = volume; }

private:

	/**この位置の音を、聞く人からの距離でどれだけの大きさにするか（1 = そのまま、0 = 聞こえない）*/
	float CalcDistanceRate(const Vector3& position)const;

	/**BGM を 1 曲、くり返し鳴らし始める*/
	SoundSource* PlayBGM(const EnSound sound, const float rate);

	/**BGM の音量を変える（rate：0 〜 1）*/
	void SetBGMRate(SoundSource* bgm, const EnSound sound, const float rate);

	/**ダンジョンの BGM で、速い曲をどれだけ鳴らすかを進める*/
	void UpdateBattleRate();

	/**クリアの BGM に変えるとき、ダンジョンの BGM を小さくしていく*/
	void UpdateClearFade();

	/**音の種類ごとのファイルのパス*/
	const char* m_filePath[static_cast<int>(EnSound::Max)];

	/**音の種類ごとの大きさ（ファイルによって大きさがちがうので、ここでそろえる）*/
	float m_volume[static_cast<int>(EnSound::Max)];

	/**[レベル - 1][魔法の種類] で、撃ったときの音*/
	EnSound m_magicSound[MAX_MAGIC_LEVEL][static_cast<int>(EnMagicType::Max)];

	/**魔法の種類ごとの、当たったときの音*/
	EnSound m_magicHitSound[static_cast<int>(EnMagicType::Max)];

	/**聞く人（プレイヤー）の位置*/
	Vector3 m_listenerPosition;

	/**効果音全体の大きさ*/
	float m_seVolume = 1.0f;

	/**BGM 全体の大きさ*/
	float m_bgmVolume = 1.0f;

	/**ダンジョンのふつうの曲（スタート画面から続けて鳴らす）*/
	SoundSource* m_dungeonBGM = nullptr;

	/**敵に見つかったときの速い曲*/
	SoundSource* m_battleBGM = nullptr;

	/**クリアの曲*/
	SoundSource* m_clearBGM = nullptr;

	/**敵に見つかっているか*/
	bool m_isEnemyFound = false;

	/**速い曲をどれだけ鳴らしているか（0 = ふつうの曲だけ、1 = 速い曲だけ）*/
	float m_battleRate = 0.0f;

	/**最後の敵がいなくなってから、ふつうの曲にもどし始めるまでの残りの時間*/
	float m_battleEndTimer = 0.0f;

	/**もどしている途中でまた見つかったときの、速い切りかえか*/
	bool m_isQuickFade = false;

	/**クリアの BGM に変えている途中か*/
	bool m_isClearFade = false;

	/**クリアの BGM に変えるとき、ダンジョンの BGM をどれだけ残しているか（1 → 0）*/
	float m_clearFadeRate = 1.0f;
};
