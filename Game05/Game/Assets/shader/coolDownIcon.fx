/*!
 * @brief	魔法のアイコンの円形クールダウンのシェーダー（sprite.fx を元にしている）
 *			待っている間はアイコンを白黒にして、12時から時計回りに色を戻す。
 *			まわりの薄い黄色い輪も、同じ速さで満ちる。打てるようになった瞬間に光る。
 *			説明は Game05/Docs/SHADER_GUIDE.md の「第2部」
 */

// エンジンが入れてくれる値（sprite.fx と同じ。並び順を変えてはいけない）
cbuffer cb : register(b0){
	float4x4 mvp;		// 絵を画面のどこに出すかを決める行列
	float4 mulColor;	// SetMulColor の色（このシェーダーでは使っていない）
};

// C++ の CoolDownIcon から渡す値（CoolDownIcon.h の CoolDownData と同じ並びにする）
cbuffer CoolDownCb : register(b1){
	float coolDownRate;	// クールダウンの進み具合（0 = 撃った直後、1 = 打てる）
	float flashTimer;	// 打てるようになってから何秒たったか
	float iconScale;	// 四角の大きさが、アイコンの大きさの何倍か
};

struct VSInput{
	float4 pos : POSITION;
	float2 uv  : TEXCOORD0;
};

struct PSInput{
	float4 pos : SV_POSITION;
	float2 uv  : TEXCOORD0;
};

Texture2D<float4> colorTexture : register(t0);	// 魔法のアイコンの絵
sampler Sampler : register(s0);

static const float PI = 3.14159265f;

// 白黒にするときの、赤・緑・青の混ぜ方（人の目は緑をいちばん明るく感じる）
static const float3 GRAY_WEIGHT = float3(0.299f, 0.587f, 0.114f);

// TODO(仕様未定) 白黒の明るさ・輪の色と太さと濃さ・光の強さと長さは、比較のデモに合わせた仮の値
static const float GRAY_BRIGHTNESS = 0.9f;					// 白黒の所の明るさ（1 で元のまま）
static const float3 RING_COLOR = float3(1.0f, 0.85f, 0.3f);	// 輪の色（黄色）
static const float RING_INNER = 0.40f;		// 輪の内がわ（四角の中心からの距離。0.5 で四角のふち）
static const float RING_OUTER = 0.45f;		// 輪の外がわ
static const float RING_ALPHA = 0.25f;		// 満ちた所の輪の濃さ（薄くしている）
static const float RING_BACK_ALPHA = 0.06f;	// まだ満ちていない所の輪の濃さ
static const float FLASH_TIME = 0.45f;		// 打てるようになったときに光っている秒数
static const float FLASH_POWER = 0.6f;		// そのときの光の強さ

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
	// 四角の真ん中から、この点までの向きと距離
	float2 fromCenter = In.uv - float2(0.5f, 0.5f);
	float dist = length(fromCenter);

	// この点が、12時から時計回りに何周目の所にあるか（0〜1）
	float angleRate = atan2(fromCenter.x, -fromCenter.y) / (PI * 2.0f);
	if (angleRate < 0.0f) {
		angleRate += 1.0f;
	}

	// 四角は輪のぶんアイコンより大きいので、アイコンの絵を読む場所を計算しなおす
	float2 iconUV = fromCenter * iconScale + float2(0.5f, 0.5f);

	float4 color = float4(0.0f, 0.0f, 0.0f, 0.0f);
	if (iconUV.x >= 0.0f && iconUV.x <= 1.0f && iconUV.y >= 0.0f && iconUV.y <= 1.0f) {
		color = colorTexture.Sample(Sampler, iconUV);
	}

	// まだ色が戻っていない所は白黒にする
	if (angleRate > coolDownRate) {
		float gray = dot(color.rgb, GRAY_WEIGHT) * GRAY_BRIGHTNESS;
		color.rgb = float3(gray, gray, gray);
	}

	// 輪の太さの中にある点は、輪の色にする
	if (dist >= RING_INNER && dist <= RING_OUTER) {
		float ringAlpha = RING_BACK_ALPHA;
		if (angleRate <= coolDownRate) {
			ringAlpha = RING_ALPHA;
		}
		color = float4(RING_COLOR, ringAlpha);
	}

	// 打てるようになった瞬間に、白っぽく光らせて、だんだん消す
	if (flashTimer < FLASH_TIME) {
		float flash = (1.0f - flashTimer / FLASH_TIME) * FLASH_POWER;
		color.rgb = saturate(color.rgb + float3(flash, flash, flash));
	}

	return color;
}
