#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 *func_003E6FC0();
extern s32 func_003E74D0();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
extern u8 D_001D9708[8];
void **func_003E7078(s32 *, s32);
extern void func_003EE290(T_E8 *a0);

typedef struct { s32 *arr[16]; s32 x40; s32 x44; } O_3E8AD0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E8AD0 *x2C; } T_3E8AD0;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } VT_3E8AD0;
extern u8 D_001D9708[8];
extern u8 D_001D9670_003EE3F0[8];
extern S_3E8AD0 D_001DA938_003EE3F0[];
extern s32 *func_003E6FC0();
extern s32 **func_003E7078_003EE3F0();
extern s32 func_003E74D0();
/* localdecomp:start func_003EE3F0 */
extern s32 func_003F2738();
/* Returns the GUI manager, setting it up through func_003E6FC0 first if it is not ready yet. */
static __inline__ S_3E8AD0 *get_003EE3F0(void) {
    S_3E8AD0 *manager = D_001DA938_003EE3F0;
    if (manager->f4 != 0) return manager;
    return (S_3E8AD0 *)func_003E6FC0(manager);
}
/* Destructor of a container: releases its layout object and children, frees the child block, and
   frees the container itself when bit 0 of flags is set. */
void func_003EE3F0(T_3E8AD0 *container, s32 flags) {
    O_3E8AD0 *block, *block_again;
    void **allocator;
    s32 **slot;
    container->f8 = D_001D9708;
    func_003EE290((T_E8 *)container);
    block = container->x2C;
    if (block->x44 != 0) func_003E74D0(block->x44);
    block->x44 = 0;
    block_again = container->x2C;
    if (block_again->x44 != 0) func_003E74D0(block_again->x44);
    block_again->x44 = 0;
    if (block_again != 0) {
        slot = block_again->arr + 16;
        while (block_again->arr != slot) {
            slot--;
            if (*slot) func_003E74D0(*slot);
            *slot = 0;
        }
    }
    allocator = func_003E7078((s32 *)get_003EE3F0(), 1);
    if (allocator != 0) {
        ((VT_3E8AD0 *)*allocator)->fC(allocator, container->x2C);
        container->x2C = 0;
    }
    container->f8 = D_001D9670_003EE3F0;
    if (flags & 1) func_003F2738(container);
}
/* localdecomp:end func_003EE3F0 */
