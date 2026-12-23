#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pool_init.h"

/* localdecomp:start func_L39_00602108 */
extern u8 pool_assert_file[];
extern u8 pool_init_element_size_assert_text[];
extern void assert_failed(u8 *a0, s32 a1, u8 *a2);

/* Initializes a pool of fixed-size elements over size bytes at memory: nothing used, empty free
   list. Asserts that an element is at least 4 bytes. */
void pool_init(s32 *pool, u32 element_size, s32 memory, s32 size)
{
    if (element_size < 4)
        assert_failed(pool_assert_file, 38, pool_init_element_size_assert_text);
    pool[1] = size;
    pool[2] = element_size;
    pool[4] = 0;
    pool[5] = 0;
    pool[3] = 0;
    pool[0] = memory;
}
/* localdecomp:end func_L39_00602108 */
