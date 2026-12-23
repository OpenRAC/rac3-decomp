#include "common.h"

/* localdecomp:start func_L39_005F0790 */
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } E_005F0790;
typedef struct { s16 count; u16 flags; u8 pad[0xC]; E_005F0790 items[1]; } S_005F0790;
typedef struct { u8 p0[8]; s32 w8; } Cfg_005F0790;
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern u32 *D_L39_0024CAD0;
extern u32 *D_L39_0024CAD0_b;
extern Cfg_005F0790 D_001FC450;
extern u8 D_L39_001A4290[];
extern void func_003CED08(void *, s32, u8 *);
extern void func_003CE780(void);
extern s32 func_003CE828(u8 *, u8 *, s32);
extern void func_003CE920(s32, u8 *, u8 *, u8 *);
extern void func_003A9440(s32, unsigned long);

/* Draws a batch of models like the other batch drawer, with a different setup packet and
   per-item emitter, then restores the GS test and depth buffer registers. */
void func_L39_005F0790(S_005F0790 *batch) {
    s32 i;
    E_005F0790 *items;
    E_005F0790 *item;
    u8 *culled;
    if (batch->count != 0) {
        items = batch->items;
        func_003CED08(items, batch->count, (u8 *)0x70003F00); /* scratchpad */
        func_003CE780();
        D_L39_0024CAD0[0] = 0x30000007;
        D_L39_0024CAD0[1] = (u32)D_L39_001A4290;
        D_L39_0024CAD0[2] = 0;
        D_L39_0024CAD0[3] = 0x50000007;
        D_L39_0024CAD0_b = D_L39_0024CAD0 + 4;
        culled = (u8 *)0x70003F00; /* scratchpad */
        item = items;
        for (i = 0; i < batch->count; i++, item++, culled++) {
            if (*culled == 0) {
                u8 *a = item->base + item->h1C;
                u8 *c = item->base + item->h18;
                u8 *b = item->base + item->h1A;
                if (func_003CE828(c, (u8 *)0x70000000, item->h14) == 0) {
                    func_003CE920(batch->items[i].h16, a, b, (u8 *)0x70000000);
                }
            }
        }
        func_003A9440(0x47, 0x3180B);
        func_003A9440(0x4E, ((long)(D_001FC450.w8 >> 13) | 0x1000000) | (1L << 32));
    }
}
/* localdecomp:end func_L39_005F0790 */
