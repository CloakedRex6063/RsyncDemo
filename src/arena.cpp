#include "arena.h"

void* Arena_Alloc(Arena* arena, unsigned int size) {
	// try to round up to *16
	size = (size + 15) & ~15;
	
	// we ran out of memory in the arena :(
	if (arena->offset + size > arena->capacity) return nullptr;

	void* p = arena->memory + arena->offset;
	arena->offset += size;

	return p;
}

void Arena_Reset(Arena* arena) {
	arena->offset = 0u;
}

unsigned int Arena_GetMarker(Arena* arena) {
	//g_arena_use_counter++;
	return arena->offset;
}

void Arena_ResetToMarker(Arena* arena, unsigned int marker) {
	//g_arena_use_counter--;
	arena->offset = marker;
}