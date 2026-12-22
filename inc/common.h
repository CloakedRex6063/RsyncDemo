#pragma once

#define S_INL __forceinline

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;

#define ALIN 0 // SMOL_TODO: allen add some cmake flag to enable this just for your macbook shit pls

#ifdef _DEBUG
#include "lean_windows.h"
#include "stdio.h"
static inline void DebugPrint(const char* format, ...)
{
    char buffer[1024];

    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    OutputDebugStringA(buffer);
}
#endif