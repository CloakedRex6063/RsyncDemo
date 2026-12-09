#include "arena.h"

// SMOL_TODO: should this be shared across threads?
static unsigned int g_arena_use_counter = 0u;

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
	g_arena_use_counter++; // i trust that you actually use this damn function like in the example
	return arena->offset;
}

__forceinline void Arena_ResetToMarker(Arena* arena, unsigned int marker) {
	g_arena_use_counter--;
	arena->offset = marker;
}

__forceinline unsigned int Arena_GetGlobalUsageCounter() {
	return g_arena_use_counter;
}