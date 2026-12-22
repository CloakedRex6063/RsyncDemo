// Credits:
// https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/
// https://github.com/ConspiracyHu/apEx-public/blob/main/apEx/LibCTiny/libcminimal.cpp

#include "common.h"
#include "lean_windows.h"
//#include "math.h"

#pragma warning( disable : 4725 )

#if !ALIN
extern "C" typedef void(__cdecl* _PVFV)();

#pragma section(".CRT$XCA", read, write)
#pragma data_seg(".CRT$XCA")        // start of ctor section
_PVFV __xc_a[] = { 0 };

#pragma section(".CRT$XCZ", read, write)
#pragma data_seg(".CRT$XCZ")        // end of ctor section
_PVFV __xc_z[] = { 0 };

#pragma data_seg()
#pragma comment(linker, "/merge:.CRT=.rdata")
#endif // !ALIN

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

#ifndef _DEBUG
__declspec(noinline) void* __cdecl malloc(unsigned int s)
{
	return new unsigned char[s];
}

__declspec(noinline) void __cdecl free(void* p)
{
	delete p;
}
#endif

extern "C"
{
#if !ALIN
	__forceinline void _initterm(_PVFV* pfbegin, _PVFV* pfend)
	{
		while (pfbegin < pfend)
		{
			if (*pfbegin != 0)
				(**pfbegin)();
			++pfbegin;
		}
	}
#endif // !ALIN
	int _fltused = 0;

	long holdrand = 1L;
#ifndef _DEBUG
	void __cdecl srand(unsigned int seed) {
		holdrand = seed;
	}

	int __cdecl rand() {
		return(((holdrand = holdrand * 214013L + 2531011L) >> 16) & 0x7fff);
	}

    __declspec(naked) unsigned __int64 __cdecl _ftoul2_legacy()
    {
        __asm
        {
            sub esp, 8

            fistp qword ptr [esp]

            mov eax, dword ptr [esp]
            mov edx, dword ptr [esp + 4]

            add esp, 8
            ret
        }
    }
#endif

	//__declspec(naked) float __cdecl pow()
	//{
	//	_asm {
	//		fld qword ptr[esp + 4]
	//		fld qword ptr[esp + 12]
	//		push eax
	//		fxch    st(1)
	//		ftst             // <--- CHECK FOR MOTHERFUCKING (0 ^ x)!!!!
	//		fstsw ax
	//		sahf
	//		jnz notzero
	//		fstp st(1)
	//		pop eax
	//		ret
	//		notzero :
	//		fyl2x
	//			fld st(0)
	//			frndint
	//			fxch
	//			fsub st(0), st(1)
	//			f2xm1
	//			fld1
	//			faddp st(1), st(0)
	//			fscale
	//			fstp st(1)
	//			pop eax
	//			ret
	//	};
	//};

	void WinMainCRTStartup()
	{
#if !ALIN
		_initterm(__xc_a, __xc_z);
#endif // !ALIN
		WinMain(GetModuleHandle(0), 0, 0, 0);
		ExitProcess(0);
	}
}