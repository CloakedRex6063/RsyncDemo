#include "arena.h"

__forceinline void* Arena_Alloc(Arena* arena, unsigned int size) {
	// try to round up to *16
	size = (size + 15) & ~15;
	
	if (arena->offset + size > arena->capacity) return nullptr;

	void* p = arena->memory + arena->offset;
	arena->offset += size;

	return p;
}

__forceinline void Arena_Reset(Arena* arena) {
	arena->offset = 0u;
}

__forceinline unsigned int Arena_GetMarker(Arena* arena) {
	return arena->offset;
}

__forceinline void Arena_ResetToMarker(Arena* arena, unsigned int marker) {
	arena->offset = marker;
}