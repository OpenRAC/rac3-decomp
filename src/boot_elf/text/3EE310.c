#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003EE310();
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E8838;
extern S_003E8838 D_001DA938_003EE158[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EE310 */
typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } O_3E89F0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E89F0 *x2C; } T_3E89F0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3E89F0;
extern u8 D_001D9708[8];
extern O_3E8420 *func_003EDD40(O_3E8420 *);
extern void *func_003E6FC0();
extern s32 func_003E7078(void *, s32);
extern void func_003EE518(void *p, s32, s32);
/* Constructs a container element: a base element with an empty 16-slot child block, the whole of
   its rectangle as inner rectangle, and clipping off. Returns it. */
s32 func_003EE310(T_3E89F0 *container) {
    /* func_003F2740 is operator new, which gcc treats as malloc: naming it
     * malloc lets the object's stores move past p->x2C, as in retail. */
    extern void *malloc(s32, s32) __asm__("func_003F2740");
    S_003E8838 *q;
    void **allocator;
    O_3E89F0 *block;
    s32 i;
    s32 **slot;
    func_003EDD40((O_3E8420 *)container);
    container->f8 = &D_001D9708;
    if (D_001DA938_003EE158->x4 != 0) q = D_001DA938_003EE158;
    else q = (S_003E8838 *)func_003E6FC0(D_001DA938_003EE158);
    allocator = (void **)func_003E7078(q, 1);
    if (allocator != 0) {
        block = (O_3E89F0 *)malloc(0x60, ((VT_3E89F0 *)*allocator)->f8(allocator, 0x60));
        slot = block->arr;
        i = 15;
        do { *slot++ = 0; } while (--i != -1);
        container->x2C = block;
        block->x40 = 0;
        block->x54 = 0;
        block->x5C = 1.0f;
        block->x50 = 0;
        block->x44 = 0;
        block->x58 = 1.0f;
        block->x48 = 0;
        func_003EE518(container, 1, 0);
    }
    return (s32)container;
}
/* localdecomp:end func_003EE310 */
