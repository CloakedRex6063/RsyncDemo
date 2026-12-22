#pragma once
#include "common.h"
#include "smol_math.h"

enum class TextureType : u32 {
	None = 0,
	Noise2D,
	Text,
};

void GenerateText(const int2& res, const char* text, u8* out_tex_data);