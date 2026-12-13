/*!
 * @brief	HP バーの枠のまわりの光のシェーダー（sprite.fx を元にしている）
 *			HP が減るほど、光が赤くなり、脈打つのが速く・強くなる
 *			説明は Game05/Docs/SHADER_GUIDE.md
 */

// エンジンが入れてくれる値（sprite.fx と同じ。並び順を変えてはいけない）
cbuffer cb : register(b0){
	float4x4 mvp;		// 絵を画面のどこに出すかを決める行列
	float4 mulColor;	// SetMulColor の色（このシェーダーでは使っていない）
};

// C++ の HpBarGlow から渡す値（HpBarGlow.h の GlowData と同じ並びにする）
cbuffer GlowCb : register(b1){
	float time;			// 始まってから何秒たったか
	float hpRate;		// HP の割合（0〜1）
};

struct VSInput{
	float4 pos : POSITION;
	float2 uv  : TEXCOORD0;
};

struct PSInput{
	float4 pos : SV_POSITION;
	float2 uv  : TEXCOORD0;
};

Texture2D<float4> colorTexture : register(t0);	// 光の絵（hpBarFrameGlow.dds）
sampler Sampler : register(s0);

// TODO(仕様未定) 色・HP・速さ・強さは、比較のデモの値をそのまま使っている
static const float3 NORMAL_COLOR = float3(0.45f, 0.65f, 1.0f);	// ふだんの光の色（青白い）
static const float3 DANGER_COLOR = float3(1.0f, 0.15f, 0.1f);	// 危ないときの光の色（赤）
static const float DANGER_START_HP = 0.6f;		// この割合より HP が減ると、色が変わりはじめる
static const float DANGER_FULL_HP = 0.15f;		// この割合まで減ると、真っ赤になる
static const float BASE_SPEED = 2.0f;			// ふだんの脈打つ速さ
static const float DANGER_SPEED_RATE = 3.5f;	// 真っ赤のとき、速さを何倍にするか
static const float GLOW_MIN = 0.2f;				// いちばん暗いときの強さ
static const float GLOW_MAX = 0.7f;				// いちばん明るいときの強さ（ふだん）
static const float DANGER_POWER_RATE = 1.6f;	// 真っ赤のとき、明るさを何倍にするか

// 頂点シェーダー：四角の角を、画面のどこに置くかを決める（sprite.fx と同じ）
PSInput VSMain(VSInput In)
{
	PSInput psIn;
	psIn.pos = mul(mvp, In.pos);
	psIn.uv = In.uv;
	return psIn;
}

// ピクセルシェーダー：1つ1つの点を何色にするかを決める
float4 PSMain(PSInput In) : SV_Target0
{
	// 光の絵から、この点の色を読み取る（黒い所は 0、光る所は白）
	float4 glow = colorTexture.Sample(Sampler, In.uv);

	// 安全さ：HP が DANGER_START_HP 以上なら 1、DANGER_FULL_HP 以下なら 0、あいだはなめらかに変わる
	float safe = smoothstep(DANGER_FULL_HP, DANGER_START_HP, hpRate);

	// 安全さに合わせて、色・速さ・明るさの倍率を決める（safe が 0 なら危ない方、1 ならふだんの方）
	float3 color = lerp(DANGER_COLOR, NORMAL_COLOR, safe);
	float speed = BASE_SPEED * lerp(DANGER_SPEED_RATE, 1.0f, safe);
	float powerRate = lerp(DANGER_POWER_RATE, 1.0f, safe);

	// sin は -1〜1 をくり返すので、0〜1 にしてから、光の強さにする
	float wave = (sin(time * speed) + 1.0f) * 0.5f;
	float power = GLOW_MIN + (GLOW_MAX - GLOW_MIN) * powerRate * wave;

	// 加算で重ねるので、出した色がそのまま画面に足される
	return float4(glow.rgb * color * power, 1.0f);
}
