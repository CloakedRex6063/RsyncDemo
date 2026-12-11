// Credits:
// https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/
// https://github.com/ConspiracyHu/apEx-public/blob/main/apEx/LibCTiny/libcminimal.cpp

#include "lean_windows.h"

#pragma warning( disable : 4725 )

__declspec(noinline) void* __cdecl operator new(unsigned int s)
{
	return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, s);
}
__declspec(noinline) void* __cdecl operator new[](unsigned int s)
{
	return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, s);
}

__declspec(noinline) void __cdecl operator delete(void* p)
{
	HeapFree(GetProcessHeap(), 0, p);
}

__declspec(noinline) void __cdecl operator delete(void* p, unsigned int)
{
	HeapFree(GetProcessHeap(), 0, p);
}

__declspec(noinline) void __cdecl operator delete[](void* p)
{
	HeapFree(GetProcessHeap(), 0, p);
}

extern "C"
{
	int _fltused = 0;

	long holdrand = 1L;
	void __cdecl srand(unsigned int seed) {
		holdrand = seed;
	}

	int __cdecl rand() {
		return(((holdrand = holdrand * 214013L + 2531011L) >> 16) & 0x7fff);
	}

	void WinMainCRTStartup()
	{
		WinMain(GetModuleHandle(0), 0, 0, 0);
		ExitProcess(0);
	}
}