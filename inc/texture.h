#pragma once
#include "common.h"
#include "smol_math.h"

enum class TextureType : u32 {
	None = 0,
	Noise2D,
	Text,
};

void GenerateText(const int2& res, const int2& pos, const u32 size, const char* text, u8* out_tex_data);
void GenerateWorley(const u32 res, u16* out_tex_data);
void GenerateErosion(const u32 res, u16* out_tex_data);
void GenerateWeather(const u32 res, u16* out_tex_data);