#pragma once

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// always use arenas with static global memory
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

// example arena usage:
// static u8 some_scratch_mem[256 * 1024];
// Arena scratch_arena = { .memory = some_scratch_mem, .size = sizeof( some_scratch_mem ) };
// void Foo( Arena* arena ) {
//  	// do some allocations
//  	Triangle* temp_triangle = ( Triangle* )Arena_Alloc( arena, 100 * sizeof( Triangle ) );
//  	float3* some_positions = ( float3* )Arena_Alloc( arena, 32 * sizeof( float3 ) );
//  
//  	// do what you need with the allocated memory here...
//  	// ...
//  
// }
// Foo(scratch_arena);

struct Arena {
	unsigned char* memory = nullptr;
	unsigned int capacity = 0u;
	unsigned int offset = 0u;
};

void* Arena_Alloc(Arena* arena, unsigned int size);
void Arena_Reset(Arena* arena); // basically Arena_ResetToMarker(arena, 0) but if you really wanna nuke the entire arena sure
unsigned int Arena_GetMarker(Arena* arena);
void Arena_ResetToMarker(Arena* arena, unsigned int marker);
