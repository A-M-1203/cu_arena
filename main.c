#define CU_ARENA_IMPLEMENTATION
#include "cu_arena.h"

int main()
{
    cu_u8 *arena_memory = (cu_u8*)malloc(1024);
    cu_arena arena = cu_arena_create(arena_memory, 1024);
    cu_arena_allocate(&arena, 10);
    for (int i = 0; i < 10; i++)
    {
        arena.memory[i] = i;
    }

    for (int i = 0; i < 10; i++)
    {
        printf("%d ", arena.memory[i]);
    }

    cu_arena_destroy(&arena);
}