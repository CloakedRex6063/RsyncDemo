#pragma once

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// always use arenas with static global memory
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

// example arena usage:
// static u8 some_scratch_mem[256 * 1024];
// Arena scratch_arena = { .memory = some_scratch_mem, .size = sizeof( some_scratch_mem ) };
// void Foo( Arena* arena ) {
//  	// at the beginning of the function we store the current point (marker) in the memory arena
//  	unsigned int marker = Arena_GetMarker( arena );
//  
//  	// now we do some allocations
//  	Triangle* temp_triangle = ( Triangle* )Arena_Alloc( arena, 100 * sizeof( Triangle ) );
//  	float3* some_positions = ( float3* )Arena_Alloc( arena, 32 * sizeof( float3 ) );
//  
//  	// do what you need with the allocated memory here...
//  	// ...
//  
//  	// now that we are done with the memory we allocated with the arena we can reset the arena back to where it was at the beginning of this function
//  	Arena_ResetToMarker( arena, marker );
// }
// Foo(scratch_arena);

struct Arena {
	unsigned char* memory = nullptr;
	unsigned int capacity = 0u;
	unsigned int offset = 0u;
};

__forceinline void* Arena_Alloc(Arena* arena, unsigned int size);
__forceinline void Arena_Reset(Arena* arena); // basically Arena_ResetToMarker(arena, 0) but if you really wanna nuke the entire arena sure
__forceinline unsigned int Arena_GetMarker(Arena* arena);
__forceinline void Arena_ResetToMarker(Arena* arena, unsigned int marker);
__forceinline unsigned int Arena_GetGlobalUsageCounter();