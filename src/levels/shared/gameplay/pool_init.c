#include "common.h"

/* localdecomp:start func_L39_00602108 */
extern u8 D_L39_00245348[];
extern u8 D_L39_00245368[];
extern void func_118E98(u8 *a0, s32 a1, u8 *a2);

/* Initializes a pool of fixed-size elements over size bytes at memory: nothing used, empty free
   list. Asserts that an element is at least 4 bytes. */
void func_L39_00602108(s32 *pool, u32 element_size, s32 memory, s32 size)
{
    if (element_size < 4)
        func_118E98(D_L39_00245348, 38, D_L39_00245368);
    pool[1] = size;
    pool[2] = element_size;
    pool[4] = 0;
    pool[5] = 0;
    pool[3] = 0;
    pool[0] = memory;
}
/* localdecomp:end func_L39_00602108 */
