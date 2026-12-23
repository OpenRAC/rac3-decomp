#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/pool_l39_alloc.h"

typedef struct {
    u8 *base;
    u32 capacity;
    u32 element_size;
    u32 used;
    s32 count;
    u32 free_list;
} ElementPool;

/* localdecomp:start func_L39_00602190 */
extern u8 pool_assert_file[];
extern u8 D_L39_00245390[];
extern void assert_failed(u8 *a0, s32 a1, u8 *a2);

/* Returns a free element of the pool, taken from the free list first and then from unused space,
   and counts it; returns 0 and asserts when the pool is full. */
void *pool_l39_alloc(ElementPool *pool)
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
        assert_failed(pool_assert_file, 84, D_L39_00245390);
        return 0;
    }
    element_new = pool->base + used;
    pool->used = used + element_size;
    pool->count = pool->count + 1;
    return element_new;
}
/* localdecomp:end func_L39_00602190 */
