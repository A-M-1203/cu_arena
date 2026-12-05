#ifndef CU_ARENA_H_
#define CU_ARENA_H_

#include <stdio.h>
#include <stdlib.h>

#define CU_ARENA_ALIGNMENT sizeof(void*)

#define CU_KB(n) ((cu_u64)(n) << 10)
#define CU_MB(n) ((cu_u64)(n) << 20)
#define CU_GB(n) ((cu_u64)(n) << 30)

// Rounds n up to the first multiple of alignment (alignment must be a power of two)
#define CU_ARENA_ALIGN_UP(n, alignment) (((cu_u64)(n) + ((cu_u64)(alignment) - 1)) & (~((cu_u64)(alignment) - 1)))

typedef char               cu_i8 ;
typedef short              cu_i16;
typedef int                cu_i32;
typedef long long          cu_i64;

typedef unsigned char      cu_u8 ;
typedef unsigned short     cu_u16;
typedef unsigned int       cu_u32;
typedef unsigned long long cu_u64;

typedef struct
{
    cu_u8 *memory;
    cu_u64 current_size;
    cu_u64 max_size;
} cu_arena;

cu_arena cu_arena_create  (cu_u8    *memory, cu_u64 max_size);
void     cu_arena_destroy (cu_arena *arena);
void*    cu_arena_allocate(cu_arena *arena,  cu_u64 size);
void     cu_arena_free    (cu_arena *arena,  cu_u64 size);
void     cu_arena_reset   (cu_arena *arena);

#ifdef CU_ARENA_IMPLEMENTATION

cu_arena cu_arena_create(cu_u8 *memory, cu_u64 max_size)
{
    printf("Creating arena:\nmemory address: %p\ncurrent size: %lld\nmax size: %lld\n", memory, (cu_u64)0u, max_size);
    return (cu_arena) {
        .memory = memory,
        .current_size = 0,
        .max_size = max_size
    };
}

void cu_arena_destroy(cu_arena *arena)
{
    printf("Destroying arena:\nmemory address: %p\ncurrent size: %lld\nmax size: %lld\n", arena->memory, arena->current_size, arena->max_size);
    free(arena->memory);
    arena->current_size = 0;
}

void* cu_arena_allocate(cu_arena *arena, cu_u64 size)
{
    if (arena->memory == NULL)
    {
        return NULL;
    }

    size = CU_ARENA_ALIGN_UP(size, CU_ARENA_ALIGNMENT);
    cu_u64 new_size = arena->current_size + size;
    if (new_size >= arena->max_size)
    {
        return NULL;
    }

    void *address = arena->memory + arena->current_size;
    arena->current_size = new_size;
    printf("Allocated %lld bytes:\nmemory address: %p\ncurrent size: %lld\nmax size: %lld\n", size, arena->memory, arena->current_size, arena->max_size);
    return address;
}

void cu_arena_free(cu_arena *arena, cu_u64 size)
{
    size = CU_ARENA_ALIGN_UP(size, CU_ARENA_ALIGNMENT);
    if (arena->current_size < size)
    {
        arena->current_size = size;
    }

    arena->current_size -= size;
    printf("Freed %lld bytes:\nmemory address: %p\ncurrent size: %lld\nmax size: %lld\n", size, arena->memory, arena->current_size, arena->max_size);
}

void cu_arena_reset(cu_arena *arena)
{
    arena->current_size = 0;
    printf("Arena reset:\nmemory address: %p\ncurrent size: %lld\nmax size: %lld\n", arena->memory, arena->current_size, arena->max_size);
}

#endif // CU_ARENA_IMPLEMENTATION
#endif // CU_ARENA_H_