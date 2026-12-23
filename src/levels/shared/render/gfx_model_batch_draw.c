#include "common.h"

/* localdecomp:start func_L39_005F05E8 */
typedef struct E_005F05E8 {
    u8 pad[0x10];
    u8 *base;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
} E_005F05E8;

typedef struct S_005F05E8 {
    s16 count;
    u16 flags;
    u8 pad4[0xC];
    E_005F05E8 items[1];
} S_005F05E8;

extern u32 *D_L39_0024CAD0;
extern u8 D_L39_001A4300[];
extern u8 D_L39_001A4370[];
extern u32 D_L39_00245BB0;
extern void func_003CED08(void *, s32, u8 *);
extern void func_003CE780(void);
extern s32 func_003CE828(u8 *, u8 *, s32);
extern s32 func_003CEA20(s32, u8 *, u8 *, u8 *, s32);

/* Draws a batch of models: culls them all against the view into the scratchpad, then appends
   each visible one to the DMA list, choosing the setup packet from the batch flags. */
void func_L39_005F05E8(S_005F05E8 *batch) {
    E_005F05E8 *item;
    u8 *culled;
    s32 i;
    s32 previous;
    s32 drew_any;
    s32 alternate;

    if (batch->count != 0) {
        func_003CED08(batch->items, batch->count, (u8 *)0x70003F00); /* scratchpad */
        func_003CE780();
        culled = (u8 *)0x70003F00; /* scratchpad */
        alternate = (batch->flags >> 1) & 1;
        D_L39_0024CAD0[0] = 0x30000007;
        drew_any = 0;
        D_L39_0024CAD0[2] = 0;
        D_L39_0024CAD0[3] = 0x50000007;
        if (alternate != 0) {
            D_L39_0024CAD0[1] = (u32)D_L39_001A4370;
        } else {
            D_L39_0024CAD0[1] = (u32)D_L39_001A4300;
        }
        previous = -1;
        D_L39_0024CAD0 += 4;
        for (i = 0, item = batch->items; i < batch->count; i++, item++, culled++) {
            if (*culled == 0) {
                u8 *base = item->base;
                u8 *b = base + item->h1C;
                u8 *a = base + item->h18;
                u8 *c = base + item->h1A;

                if (func_003CE828(a, (u8 *)0x70000000, item->h14) == 0) {
                    drew_any = 1;
                    previous = func_003CEA20(item->h16, b, c, (u8 *)0x70000000, previous);
                }
            }
        }
        if (alternate != 0 && drew_any != 0) {
            D_L39_00245BB0 |= 4;
        }
    }
}
/* localdecomp:end func_L39_005F05E8 */
