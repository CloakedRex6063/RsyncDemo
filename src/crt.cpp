// Credits:
// https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/
// https://github.com/ConspiracyHu/apEx-public/blob/main/apEx/LibCTiny/libcminimal.cpp

#define NOGDICAPMASKS
#define NOSYSMETRICS
#define NOMENUS
#define NOATOM
#define NOCLIPBOARD
#define NOMB
#define NOMEMMGR
#define NOMETAFILE
#define NOMINMAX
#define NOOPENFILE
#define NOSCROLL
#define NOSERVICE
#define NOSOUND
#define NOTEXTMETRIC
#define NOWH
#define NOCOMM
#define NOKANJI
#define NOHELP
#define NOPROFILER
#define NODEFERWINDOWPOS
#define NOMCX
#define WIN32_LEAN_AND_MEAN
#include "windows.h"

#pragma warning( disable : 4725 )

extern "C" typedef void(__cdecl* _PVFV)();

#pragma section(".CRT$XCA", read, write)
#pragma data_seg(".CRT$XCA")        // start of ctor section
_PVFV __xc_a[] = { 0 };

#pragma section(".CRT$XCZ", read, write)
#pragma data_seg(".CRT$XCZ")        // end of ctor section
_PVFV __xc_z[] = { 0 };

#pragma data_seg()
#pragma comment(linker, "/merge:.CRT=.rdata")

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
	__forceinline void _initterm(_PVFV* pfbegin, _PVFV* pfend)
	{
		while (pfbegin < pfend)
		{
			if (*pfbegin != 0)
				(**pfbegin)();
			++pfbegin;
		}
	}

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
		_initterm(__xc_a, __xc_z);
		WinMain(GetModuleHandle(0), 0, 0, 0);
		ExitProcess(0);
	}
}