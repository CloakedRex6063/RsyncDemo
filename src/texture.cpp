#include "texture.h"
#include "lean_windows.h"
#include "wingdi.h"

// Credits: https://github.com/ConspiracyHu/apEx-public/blob/main/apEx/Phoenix/Texgen.cpp#L191

#define SCALE_X(v) (((v)*res.x)>>8)
#define WRAP_X(v) ((v)&(res.x-1))
#define SCALE_Y(v) (((v)*res.y)>>8)
#define WRAP_Y(v) ((v)&(res.y-1))

void GenerateText(const int2& res, const int2& pos, const u32 size, const char* text, u8* out_tex_data) {
	if(!out_tex_data) return;
	static constexpr u32 TEXT_COLOR = 0xFFFFFF;

	HDC hdc = GetDC(0);
	HDC mdc = CreateCompatibleDC(hdc);
	HBITMAP bm = CreateCompatibleBitmap(hdc, res.x, res.y);

	HFONT hf = CreateFontA(size, 0, 0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, DEFAULT_PITCH, "Arial");


	HGDIOBJ bmOld = SelectObject(mdc, bm);
	HGDIOBJ fnOld = SelectObject(mdc, hf);
	SetBkMode(mdc, TRANSPARENT);
	SetTextColor(mdc, TEXT_COLOR);
	//SetTextCharacterExtra(mdc, SCALE_X(72 - 64)); // <-- letter spacing
	int len = 0;
	while ((text)[len]) len++;
	TextOutA(mdc, 0, 0, text, len);

	BITMAPINFO bmi;
	bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
	bmi.bmiHeader.biWidth = res.x;
	bmi.bmiHeader.biHeight = res.y;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biCompression = BI_RGB;

	u8* tmp = new u8[res.x * res.y * 4]; // R8G8B8A8_UNORM
	GetDIBits(mdc, bm, 0, res.y, tmp, &bmi, DIB_RGB_COLORS);

	for (int x = 0; x < res.x; x++)
	for (int y = 0; y < res.y; y++) {
		u8 alpha = tmp[(x + y * res.x) * 4];
		((unsigned int*)(&out_tex_data[(WRAP_X(x + SCALE_X(pos.x)) + WRAP_Y((res.y - y - 1) + SCALE_Y(pos.y)) * res.x) * 4]))[0] = 0x00FFFFFF | ((u32)alpha << 24);
	}

	delete[] tmp;

	SelectObject(mdc, fnOld);
	DeleteObject(hf);
	SelectObject(mdc, bmOld);
	DeleteObject(bm);
	DeleteDC(mdc);
}

static S_INL void WriteTexelF16(u16* data, u32 idx, float4 v) {
	if(!data) return;
	data[idx * 4 + 0] = ConvertFloatToHalf(v.x);
	data[idx * 4 + 1] = ConvertFloatToHalf(v.y);
	data[idx * 4 + 2] = ConvertFloatToHalf(v.z);
	data[idx * 4 + 3] = ConvertFloatToHalf(v.w);
}

void GenerateWorley(const u32 res, u16* out_tex_data) {
	if(!out_tex_data) return;
	for(int u = 0; u < res; u++)
	for(int v = 0; v < res; v++)
	for(int w = 0; w < res; w++) {
		float3 uvw = float3((float)u / res,(float)v / res,(float)w / res);	
		float p = perlin_noise(uvw, 8.f, 4.f);
		float pw0 = worley_noise(uvw, 4.f * 2.f);
		float pw1 = worley_noise(uvw, 4.f * 8.f);
		float pw2 = worley_noise(uvw, 4.f * 14.f);
		float pwFBM = pw0 * .625f + pw1 * .25f + pw2 * .125f;
		float perlinWorley = remap(p, 0.f, 1.f, pwFBM, 1.f);
		// low-freq worley FBMs (GBA channels)
		float w0 = 1.f - worley_noise(uvw, 4.f);
		float w1 = 1.f - worley_noise(uvw, 8.f);
		float w2 = 1.f - worley_noise(uvw, 16.f);
		float w3 = 1.f - worley_noise(uvw, 32.f);
		float w4 = 1.f - worley_noise(uvw, 64.f);

		float wFBM0 = w1*.625f + w2*.25f + w3*.125f;
		float wFBM1 = w2*.625f + w3*.25f + w4*.125f;
		float wFBM2 = w3*.75f  + w4*.25f;  // 2 octaves only

		float4 r = float4(saturate(perlinWorley), saturate(wFBM0), saturate(wFBM1), saturate(wFBM2));
		u32 idx = u + v * res + w * res * res;
		WriteTexelF16(out_tex_data, idx, r);
	}
}

void GenerateErosion(const u32 res, u16* out_tex_data) {
	if(!out_tex_data) return;
	for(int u = 0; u < res; u++)
	for(int v = 0; v < res; v++)
	for(int w = 0; w < res; w++) {
		float3 uvw = float3((float)u / res,(float)v / res,(float)w / res);
		float w0 = 1.f - worley_noise(uvw, 2.f);
		float w1 = 1.f - worley_noise(uvw, 4.f);
		float w2 = 1.f - worley_noise(uvw, 8.f);
		float w3 = 1.f - worley_noise(uvw, 16.f);
		float4 r = float4(saturate(w0*.625f + w1*.25f + w2*.125f), saturate(w1*.625f + w2*.25f + w3*.125f),saturate(w2*.75f + w3*.25f),1.f);
		u32 idx = u + v * res + w * res * res;
		WriteTexelF16(out_tex_data, idx, r);
	}
}

void GenerateWeather(const u32 res, u16* out_tex_data) {
	if(!out_tex_data) return;
	for(int u = 0; u < res; u++)
	for(int v = 0; v < res; v++) {
		float2 uvw = float2((float)u / res, (float)v / res);
		float coverage = perlin_noise(float3(uvw, 0.f), 4.f, 6.f);
		coverage = saturate(coverage * 2.f - .4f);  // controls how much sky is cloudy
    
		float cloudType = saturate(perlin_noise(float3(uvw + float2(.3f, .7f), 0.f), 2.f, 4.f) * 2.f - .3f);
		float4 r = float4(coverage, cloudType, 0.f, 1.f);
		u32 idx = u + v * res;
		WriteTexelF16(out_tex_data, idx, r);
	}
}
