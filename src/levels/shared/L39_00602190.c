#include "common.h"

typedef struct {
    u8 *base;
    u32 capacity;
    u32 element_size;
    u32 used;
    s32 count;
    u32 free_list;
} Pool_00602190;

/* localdecomp:start func_L39_00602190 */
extern u8 D_L39_00245348[];
extern u8 D_L39_00245390[];
extern void func_118E98(u8 *a0, s32 a1, u8 *a2);

/* Returns a free element of the pool, taken from the free list first and then from unused space,
   and counts it; returns 0 and asserts when the pool is full. */
void *func_L39_00602190(Pool_00602190 *pool)
{
    u32 used, element_size;
    u32 *element;
    u8 *element_new;

    if (pool->free_list != 0)
    {
        element = (u32 *)pool->free_list;
        pool->free_list = element[0];
        pool->count = pool->count + 1;
        return element;
    }
    used = pool->used;
    element_size = pool->element_size;
    if (pool->capacity < used + element_size)
    {
        func_118E98(D_L39_00245348, 84, D_L39_00245390);
        return 0;
    }
    element_new = pool->base + used;
    pool->used = used + element_size;
    pool->count = pool->count + 1;
    return element_new;
}
/* localdecomp:end func_L39_00602190 */
