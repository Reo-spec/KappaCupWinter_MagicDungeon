#include "stdafx.h"
#include "ResultUI.h"

namespace
{
	/**ダンジョンを暗くする黒い絵。画面いっぱいに広げ、半分くらい透かす*/
	static constexpr float SCREEN_WIDTH = 1920.0f;
	static constexpr float SCREEN_HEIGHT = 1080.0f;
	static constexpr float SHADE_ALPHA = 0.6f;//TODO(仕様未定)

	/**見出し「CLEAR」*/
	static constexpr float TITLE_WIDTH = 1024.0f;
	static constexpr float TITLE_HEIGHT = 256.0f;
	static const Vector3 TITLE_POSITION = Vector3(0.0f, 380.0f, 0.0f);//TODO(仕様未定)

	/**1 行ぶんの板（TIME・ENEMIES・DEATHS）。絵は 1024×256 を 7/8 に縮めて出す*/
	static constexpr float ROW_WIDTH = 896.0f;
	static constexpr float ROW_HEIGHT = 224.0f;
	static constexpr float ROW_X = -200.0f;//TODO(仕様未定)
	static constexpr float TIME_Y = 185.0f;//TODO(仕様未定)
	static constexpr float DEFEAT_Y = 20.0f;//TODO(仕様未定)
	static constexpr float DEATH_Y = -145.0f;//TODO(仕様未定)

	/**魔法の収集率の板（COLLECTION）。ほかの板より少し小さく、1024×256 を 3/4 に縮めて出す*/
	static constexpr float COLLECT_WIDTH = 768.0f;
	static constexpr float COLLECT_HEIGHT = 192.0f;
	static constexpr float COLLECT_Y = -300.0f;//TODO(仕様未定)
	/**収集率の数字（板が小さいので、数字も小さくする）*/
	static constexpr float COLLECT_DIGIT_WIDTH = 40.0f;
	static constexpr float COLLECT_DIGIT_HEIGHT = 80.0f;
	static constexpr float COLLECT_DIGIT_SPACE = 37.0f;
	/**いちばん右（「%」）の真ん中*/
	static constexpr float COLLECT_RIGHT_X = 100.0f;//TODO(仕様未定)

	/**数字（板の右側に、右はしをそろえて置く）*/
	static constexpr float DIGIT_WIDTH = 48.0f;
	static constexpr float DIGIT_HEIGHT = 96.0f;
	/**となりの数字との間（数字の真ん中どうしの長さ）*/
	static constexpr float DIGIT_SPACE = 44.0f;
	/**いちばん右の数字の真ん中*/
	static constexpr float NUMBER_RIGHT_X = 150.0f;//TODO(仕様未定)

	/**ランクのハンコ*/
	static constexpr float STAMP_SIZE = 384.0f;
	static const Vector3 STAMP_POSITION = Vector3(560.0f, -60.0f, 0.0f);//TODO(仕様未定)
	/**右に傾ける角度（度）。マイナスで時計回り。起動して向きを確かめる*/
	static constexpr float STAMP_ANGLE = -15.0f;//TODO(仕様未定)
	/**押し始めの大きさ（何倍か）*/
	static constexpr float STAMP_START_SCALE = 2.5f;//TODO(仕様未定)
	/**押し終わるまでの時間（秒）*/
	static constexpr float STAMP_TIME = 0.25f;//TODO(仕様未定)
	/**押し終わってから PRESS (A) を出すまでの時間（秒）*/
	static constexpr float STAMP_WAIT_TIME = 0.4f;//TODO(仕様未定)

	/**項目を 1 つずつ出す間（秒）*/
	static constexpr float STEP_INTERVAL = 0.6f;//TODO(仕様未定)

	/**全部出たあとに出す「PRESS (A)」（宝箱と同じ絵）*/
	static constexpr float PRESS_A_WIDTH = 512.0f;
	static constexpr float PRESS_A_HEIGHT = 128.0f;
	static const Vector3 PRESS_A_POSITION = Vector3(0.0f, -460.0f, 0.0f);//TODO(仕様未定)

	/**ロード中に出す「NOW LOADING」（右下）*/
	static constexpr float LOADING_WIDTH = 512.0f;
	static constexpr float LOADING_HEIGHT = 64.0f;
	static const Vector3 LOADING_POSITION = Vector3(700.0f, -490.0f, 0.0f);//TODO(仕様未定)

	/**タイムの計算*/
	static constexpr int SECONDS_PER_MINUTE = 60;
	static constexpr int SECONDS_PER_HOUR = 3600;
	/**時は 1 けたなので、9:59:59 で止める*/
	static constexpr int TIME_MAX_SECONDS = 9 * SECONDS_PER_HOUR + 59 * SECONDS_PER_MINUTE + 59;

	/**倒した数・死んだ回数は 3 けた（999）で止める*/
	static constexpr int COUNT_MAX = 999;

	static const char* DIGIT_FILE_PATHS[10] =
	{
		"Assets/sprite/digit0.dds",
		"Assets/sprite/digit1.dds",
		"Assets/sprite/digit2.dds",
		"Assets/sprite/digit3.dds",
		"Assets/sprite/digit4.dds",
		"Assets/sprite/digit5.dds",
		"Assets/sprite/digit6.dds",
		"Assets/sprite/digit7.dds",
		"Assets/sprite/digit8.dds",
		"Assets/sprite/digit9.dds"
	};

	static const char* COLON_FILE_PATH = "Assets/sprite/digitColon.dds";
	static const char* PERCENT_FILE_PATH = "Assets/sprite/digitPercent.dds";
}

bool ResultUI::Start()
{
	m_shadeSprite.Init("Assets/sprite/resultShade.dds", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_shadeSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, SHADE_ALPHA));
	m_shadeSprite.Update();

	m_titleSprite.Init("Assets/sprite/resultTitle.dds", TITLE_WIDTH, TITLE_HEIGHT);
	m_titleSprite.SetPosition(TITLE_POSITION);
	m_titleSprite.Update();

	m_timeSprite.Init("Assets/sprite/resultTime.dds", ROW_WIDTH, ROW_HEIGHT);
	m_timeSprite.SetPosition(Vector3(ROW_X, TIME_Y, 0.0f));
	m_timeSprite.Update();

	m_defeatSprite.Init("Assets/sprite/resultEnemies.dds", ROW_WIDTH, ROW_HEIGHT);
	m_defeatSprite.SetPosition(Vector3(ROW_X, DEFEAT_Y, 0.0f));
	m_defeatSprite.Update();

	m_deathSprite.Init("Assets/sprite/resultDeaths.dds", ROW_WIDTH, ROW_HEIGHT);
	m_deathSprite.SetPosition(Vector3(ROW_X, DEATH_Y, 0.0f));
	m_deathSprite.Update();

	m_collectSprite.Init("Assets/sprite/resultCollection.dds", COLLECT_WIDTH, COLLECT_HEIGHT);
	m_collectSprite.SetPosition(Vector3(ROW_X, COLLECT_Y, 0.0f));
	m_collectSprite.Update();

	InitTimeDigits();
	m_defeatDigitCount = InitCountDigits(m_defeatDigits, m_playRecord.GetDefeatCount(), DEFEAT_Y);
	m_deathDigitCount = InitCountDigits(m_deathDigits, m_playRecord.GetDeathCount(), DEATH_Y);
	InitCollectDigits();

	/**ランクに合わせて、ハンコの絵を選ぶ*/
	const char* rankFilePath = "Assets/sprite/resultRankC.dds";
	switch (m_playRecord.GetRank())
	{
	case EnRank::S:
		rankFilePath = "Assets/sprite/resultRankS.dds";
		break;
	case EnRank::APlus:
		rankFilePath = "Assets/sprite/resultRankAPlus.dds";
		break;
	case EnRank::A:
		rankFilePath = "Assets/sprite/resultRankA.dds";
		break;
	case EnRank::BPlus:
		rankFilePath = "Assets/sprite/resultRankBPlus.dds";
		break;
	case EnRank::B:
		rankFilePath = "Assets/sprite/resultRankB.dds";
		break;
	case EnRank::CPlus:
		rankFilePath = "Assets/sprite/resultRankCPlus.dds";
		break;
	case EnRank::C:
		rankFilePath = "Assets/sprite/resultRankC.dds";
		break;
	}
	m_rankSprite.Init(rankFilePath, STAMP_SIZE, STAMP_SIZE);
	m_rankSprite.SetPosition(STAMP_POSITION);
	Quaternion stampRotation;
	stampRotation.SetRotationDegZ(STAMP_ANGLE);
	m_rankSprite.SetRotation(stampRotation);
	UpdateStamp();

	m_pressASprite.Init("Assets/sprite/pressA.dds", PRESS_A_WIDTH, PRESS_A_HEIGHT);
	m_pressASprite.SetPosition(PRESS_A_POSITION);
	m_pressASprite.Update();

	m_loadingSprite.Init("Assets/sprite/resultLoading.dds", LOADING_WIDTH, LOADING_HEIGHT);
	m_loadingSprite.SetPosition(LOADING_POSITION);
	m_loadingSprite.Update();

	return true;
}

void ResultUI::InitTimeDigits()
{
	int totalSeconds = static_cast<int>(m_playRecord.GetPlayTime());
	if (totalSeconds > TIME_MAX_SECONDS)
	{
		totalSeconds = TIME_MAX_SECONDS;
	}

	const int hours = totalSeconds / SECONDS_PER_HOUR;
	const int minutes = (totalSeconds / SECONDS_PER_MINUTE) % SECONDS_PER_MINUTE;
	const int seconds = totalSeconds % SECONDS_PER_MINUTE;

	/**左から「時 : 分 分 : 秒 秒」*/
	const char* filePaths[TIME_CHAR_COUNT] =
	{
		DIGIT_FILE_PATHS[hours],
		COLON_FILE_PATH,
		DIGIT_FILE_PATHS[minutes / 10],
		DIGIT_FILE_PATHS[minutes % 10],
		COLON_FILE_PATH,
		DIGIT_FILE_PATHS[seconds / 10],
		DIGIT_FILE_PATHS[seconds % 10]
	};

	for (int i = 0; i < TIME_CHAR_COUNT; i++)
	{
		/**いちばん右（i = 6）が NUMBER_RIGHT_X に来るように並べる*/
		const float x = NUMBER_RIGHT_X - (TIME_CHAR_COUNT - 1 - i) * DIGIT_SPACE;
		m_timeDigits[i].Init(filePaths[i], DIGIT_WIDTH, DIGIT_HEIGHT);
		m_timeDigits[i].SetPosition(Vector3(x, TIME_Y, 0.0f));
		m_timeDigits[i].Update();
	}
}

int ResultUI::InitCountDigits(SpriteRender* digits, const int count, const float y)
{
	int number = count;
	if (number > COUNT_MAX)
	{
		number = COUNT_MAX;
	}

	/**上のけたの 0 は出さない（25 を 025 と出さない）*/
	int digitCount = 1;
	if (number >= 10)
	{
		digitCount = 2;
	}
	if (number >= 100)
	{
		digitCount = 3;
	}

	/**digits[0] が 1 のけた。右から順に置く*/
	for (int i = 0; i < digitCount; i++)
	{
		const int digit = number % 10;
		number = number / 10;

		const float x = NUMBER_RIGHT_X - i * DIGIT_SPACE;
		digits[i].Init(DIGIT_FILE_PATHS[digit], DIGIT_WIDTH, DIGIT_HEIGHT);
		digits[i].SetPosition(Vector3(x, y, 0.0f));
		digits[i].Update();
	}

	return digitCount;
}

void ResultUI::InitCollectDigits()
{
	/**いちばん右に「%」*/
	m_percentSprite.Init(PERCENT_FILE_PATH, COLLECT_DIGIT_WIDTH, COLLECT_DIGIT_HEIGHT);
	m_percentSprite.SetPosition(Vector3(COLLECT_RIGHT_X, COLLECT_Y, 0.0f));
	m_percentSprite.Update();

	/**収集率は 0〜100 なので、いちばん多くて 3 けた*/
	int number = m_playRecord.GetCollectRate();

	m_collectDigitCount = 1;
	if (number >= 10)
	{
		m_collectDigitCount = 2;
	}
	if (number >= 100)
	{
		m_collectDigitCount = 3;
	}

	/**m_collectDigits[0] が 1 のけた。「%」の左から、右から順に置く*/
	for (int i = 0; i < m_collectDigitCount; i++)
	{
		const int digit = number % 10;
		number = number / 10;

		const float x = COLLECT_RIGHT_X - (i + 1) * COLLECT_DIGIT_SPACE;
		m_collectDigits[i].Init(DIGIT_FILE_PATHS[digit], COLLECT_DIGIT_WIDTH, COLLECT_DIGIT_HEIGHT);
		m_collectDigits[i].SetPosition(Vector3(x, COLLECT_Y, 0.0f));
		m_collectDigits[i].Update();
	}
}

void ResultUI::Update()
{
	/**ロード中は何も受けない*/
	if (m_isLoading)
	{
		return;
	}

	m_stepTimer += g_gameTime->GetFrameDeltaTime();

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		/**全部出ていたら次へ。まだなら残りを一気に出す*/
		if (m_step == EnResultStep::End)
		{
			m_isGoNext = true;
		}
		else
		{
			ShowAll();
		}
		return;
	}

	if (m_step == EnResultStep::Rank)
	{
		UpdateStamp();

		if (m_stepTimer >= STAMP_TIME + STAMP_WAIT_TIME)
		{
			GoNextStep();
		}
		return;
	}

	if (m_step != EnResultStep::End && m_stepTimer >= STEP_INTERVAL)
	{
		GoNextStep();
	}
}

void ResultUI::GoNextStep()
{
	switch (m_step)
	{
	case EnResultStep::Title:
		m_step = EnResultStep::Time;
		break;
	case EnResultStep::Time:
		m_step = EnResultStep::Defeat;
		break;
	case EnResultStep::Defeat:
		m_step = EnResultStep::Death;
		break;
	case EnResultStep::Death:
		m_step = EnResultStep::Collect;
		break;
	case EnResultStep::Collect:
		m_step = EnResultStep::Rank;
		break;
	case EnResultStep::Rank:
		m_step = EnResultStep::End;
		break;
	case EnResultStep::End:
		break;
	}

	m_stepTimer = 0.0f;
}

void ResultUI::ShowAll()
{
	m_step = EnResultStep::End;

	/**ハンコは押し終わった形にする*/
	m_stepTimer = STAMP_TIME;
	UpdateStamp();
}

void ResultUI::UpdateStamp()
{
	/**0 = 押し始め、1 = 押し終わり*/
	float rate = 0.0f;
	if (m_step == EnResultStep::Rank || m_step == EnResultStep::End)
	{
		rate = m_stepTimer / STAMP_TIME;
	}
	if (rate > 1.0f)
	{
		rate = 1.0f;
	}

	/**だんだん速く縮む（rate を 2 回かける）と、上から勢いよく押したように見える*/
	const float scale = STAMP_START_SCALE + (1.0f - STAMP_START_SCALE) * rate * rate;
	m_rankSprite.SetScale(Vector3(scale, scale, 1.0f));
	m_rankSprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, rate));
	m_rankSprite.Update();
}

bool ResultUI::IsShown(const EnResultStep step)const
{
	return static_cast<uint8_t>(m_step) >= static_cast<uint8_t>(step);
}

void ResultUI::Render(RenderContext& rc)
{
	m_shadeSprite.Draw(rc);
	m_titleSprite.Draw(rc);

	if (IsShown(EnResultStep::Time))
	{
		m_timeSprite.Draw(rc);
		for (int i = 0; i < TIME_CHAR_COUNT; i++)
		{
			m_timeDigits[i].Draw(rc);
		}
	}

	if (IsShown(EnResultStep::Defeat))
	{
		m_defeatSprite.Draw(rc);
		for (int i = 0; i < m_defeatDigitCount; i++)
		{
			m_defeatDigits[i].Draw(rc);
		}
	}

	if (IsShown(EnResultStep::Death))
	{
		m_deathSprite.Draw(rc);
		for (int i = 0; i < m_deathDigitCount; i++)
		{
			m_deathDigits[i].Draw(rc);
		}
	}

	if (IsShown(EnResultStep::Collect))
	{
		m_collectSprite.Draw(rc);
		for (int i = 0; i < m_collectDigitCount; i++)
		{
			m_collectDigits[i].Draw(rc);
		}
		m_percentSprite.Draw(rc);
	}

	if (IsShown(EnResultStep::Rank))
	{
		m_rankSprite.Draw(rc);
	}

	if (m_isLoading)
	{
		m_loadingSprite.Draw(rc);
		return;
	}

	if (m_step == EnResultStep::End)
	{
		m_pressASprite.Draw(rc);
	}
}
