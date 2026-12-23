#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003B4678();
extern void *func_003B46B0(s32);
extern void *func_003B46B0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4610 */
/* Calls the method at +0x1C of the object's vtable with `a` and 0. */
void func_003B4610(void *object, s32 a) {
    void *vtable = *(void **)((u8 *)object + 0x4);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)vtable + 0x1C))(object, a, 0);
}
/* localdecomp:end func_003B4610 */

/* localdecomp:start func_003B4638 */
extern s32 func_00396D48(s32, s32);
/* Looks up entry (key, n) with func_00396D48, stores it at +8 and returns whether it was found. */
s32 func_003B4638(u8 *object, s32 key, s32 n) {
    s32 entry = func_00396D48(key, n);
    *(s32 *)(object + 8) = entry;
    return entry != 0;
}
/* localdecomp:end func_003B4638 */

/* localdecomp:start func_003B4670 */
/* Returns the word at +8 of the object, the entry stored by func_003B4638. */
s32 func_003B4670(void *object) {
    return *(s32 *)((u8 *)object + 0x8);
}
/* localdecomp:end func_003B4670 */

extern s32 D_001DA114;
extern s32 D_001DA108;
extern u8 *D_001DA10C[];
extern s32 D_001DA110[];
extern u8 D_001D8918[];
/* localdecomp:start func_003B4678 */
extern s32 D_001DA114;
extern s32 D_001DA108;
extern u8 *D_001DA10C_003B4678;
__asm__(".extern D_001DA10C_003B4678, 16");
extern s32 D_001DA110_003B4678;
__asm__(".extern D_001DA110_003B4678, 16");
extern u8 D_001D8918_003B4678[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B4678, 16");
/* Returns a static three-word object (type 1, a vtable and 0), constructing it on first use. */
s32 *func_003B4678(void) {
    if (!D_001DA114) {
        D_001DA10C_003B4678 = D_001D8918_003B4678;
        D_001DA108 = 1;
        D_001DA114 = 1;
        D_001DA110_003B4678 = 0;
    }
    return &D_001DA108;
}
/* localdecomp:end func_003B4678 */

/* localdecomp:start func_003B46B0 */
extern void **func_003B47F0();
extern s32 D_001DA118;
extern u8 D_00240A20[];
/* Returns file loader `index` of four static ones, constructing them all on first use. */
void *func_003B46B0(s32 index) {
    s32 i; u8 *loader;
    if (D_001DA118 == 0) {
        loader = D_00240A20;
        i = 3;
        do { func_003B47F0(loader); i--; loader += 0x20; } while (i != -1);
        D_001DA118 = 1;
    }
    return (index << 5) + D_00240A20;
}
/* localdecomp:end func_003B46B0 */
