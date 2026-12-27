#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pool_init.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L39_00602108 */
extern u8 pool_assert_file[];
extern u8 pool_init_element_size_assert_text[];
extern void assert_failed(u8 *a0, s32 a1, u8 *a2);

/* Initializes a pool of fixed-size elements over size bytes at memory: nothing used, empty free
   list. Asserts that an element is at least 4 bytes. */
void pool_init(struct PoolRecord2 *pool, u32 element_size, s32 memory, s32 size)
{
    if (element_size < 4)
        assert_failed(pool_assert_file, 38, pool_init_element_size_assert_text);
    pool->size = size;
    pool->element_size = element_size;
    pool->unk_10 = 0;
    pool->unk_14 = 0;
    pool->unk_0C = 0;
    pool->memory = memory;
}
/* localdecomp:end func_L39_00602108 */
