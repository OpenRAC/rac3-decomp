#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void *func_003B42F8(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003B42C0();

/* localdecomp:start func_003B4258 */
/* Calls the source object's virtual method at vtable +0x1C with arg and 0. */
void func_003B4258(void *source, s32 arg) {
    void *vtable = *(void **)((u8 *)source + 0x4);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)vtable + 0x1C))(source, arg, 0);
}
/* localdecomp:end func_003B4258 */

/* localdecomp:start func_003B4280 */
extern s32 func_00396968(s32, s32);
/* Looks up a frame of a HUD icon and keeps its texture index in the image source. Returns
   whether it was found. */
s32 func_003B4280(u8 *source, s32 icon_id, s32 frame) {
    s32 texture = func_00396968(icon_id, frame);
    *(s32 *)(source + 8) = texture;
    return texture != 0;
}
/* localdecomp:end func_003B4280 */

/* localdecomp:start func_003B42B8 */
/* Returns the texture index held by an icon image source. */
s32 func_003B42B8(void *source) {
    return *(s32 *)((u8 *)source + 0x8);
}
/* localdecomp:end func_003B42B8 */

extern s32 D_001DA114;
extern s32 D_001DA108;
extern u8 *D_001DA10C[];
extern s32 D_001DA110[];
extern u8 D_001D8918[];
/* localdecomp:start func_003B42C0 */
extern s32 D_001DA114;
extern s32 D_001DA108;
extern u8 *D_001DA10C_003B42C0;
__asm__(".extern D_001DA10C_003B42C0, 16");
extern s32 D_001DA110_003B42C0;
__asm__(".extern D_001DA110_003B42C0, 16");
extern u8 D_001D8918_003B42C0[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B42C0, 16");
/* Returns the single icon image source, setting it up on first use. */
s32 *func_003B42C0(void) {
    if (!D_001DA114) {
        D_001DA10C_003B42C0 = D_001D8918_003B42C0;
        D_001DA108 = 1;
        D_001DA114 = 1;
        D_001DA110_003B42C0 = 0;
    }
    return &D_001DA108;
}
/* localdecomp:end func_003B42C0 */

/* localdecomp:start func_003B42F8 */
extern void **func_003B4438();
extern s32 D_001DA118;
extern u8 D_00240A20[];
/* Returns image loader index (of four), constructing them all on first use. */
void *func_003B42F8(s32 index) {
    s32 i; u8 *loader;
    if (D_001DA118 == 0) {
        loader = D_00240A20;
        i = 3;
        do { func_003B4438(loader); i--; loader += 0x20; } while (i != -1);
        D_001DA118 = 1;
    }
    return (index << 5) + D_00240A20;
}
/* localdecomp:end func_003B42F8 */
