#include "texture.h"
#include "lean_windows.h"
#include <wingdi.h>

// Credits: https://github.com/ConspiracyHu/apEx-public/blob/main/apEx/Phoenix/Texgen.cpp#L191

#define SCALE_X(v) (((v)*res.x)>>8)
#define WRAP_X(v) ((v)&(res.x-1))
#define SCALE_Y(v) (((v)*res.y)>>8)
#define WRAP_Y(v) ((v)&(res.y-1))

void GenerateText(const int2& res, const char* text, u8* out_tex_data) {
	static constexpr u32 FONT_SIZE = 32;
	static constexpr u32 TEXT_COLOR = 0xFFFFFF;
	static constexpr int2 TEXT_POS = int2{5, 5};

	HDC hdc = GetDC(0);
	HDC mdc = CreateCompatibleDC(hdc);
	HBITMAP bm = CreateCompatibleBitmap(hdc, res.x, res.y);

	HFONT hf = CreateFontA(FONT_SIZE, 0, 0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, DEFAULT_PITCH, "Arial");

	//RECT r = { 0, 0, res.x, res.y };

	HGDIOBJ bmOld = SelectObject(mdc, bm);
	HGDIOBJ fnOld = SelectObject(mdc, hf);
	SetBkMode(mdc, TRANSPARENT);
	SetTextColor(mdc, TEXT_COLOR);
	//SetTextCharacterExtra(mdc, SCALEX(t->CharSpace - 64));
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
	for (int y = 0; y < res.y; y++)
		((unsigned int*)(&out_tex_data[(WRAP_X(x + SCALE_X(TEXT_POS.x)) + WRAP_Y((res.y - y - 1) + SCALE_Y(TEXT_POS.y)) * res.x) * 4]))[0] = tmp[(x + y * res.x) * 4] * 0x01010101;

	delete[] tmp;

	SelectObject(mdc, fnOld);
	DeleteObject(hf);
	SelectObject(mdc, bmOld);
	DeleteObject(bm);
	DeleteDC(mdc);
}