#include "common.h"

/* localdecomp:start func_L39_0055D598 */
extern s32 D_L39_00242914[];
extern u8 *D_L39_0024BF5C __attribute__((section(".data")));
extern u8 *D_L39_0024BF64 __attribute__((section(".data")));
extern f32 D_L39_0024B3C0;
__asm__(".extern D_L39_0024B3C0, 4");
extern u8 D_L39_0024B3B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3B8, 8");
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(void *);

typedef struct S_0055D598 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x32];
    u8 **f68;
    u8 pad6C[0xC];
    s32 f78;
} S_0055D598;

/* Spawns a marker moby (class 0x1935) for a hero, colored by his team, and returns it; returns 0
   for a local hero when D_L39_00242914 is 0, or when no moby is free. It also caches, once, a
   height 10 above the first moby of class 0x1C57. */
S_0055D598 *func_L39_0055D598(u8 *hero) {
    S_0055D598 *marker;
    if (D_L39_00242914[0] == 0 && hero[0x1A14] != 0) {
        return 0;
    }
    marker = (S_0055D598 *)func_003C24B0(0x1935, 0x80);
    if (marker != 0) {
        u8 **owner_slot = marker->f68;
        if (D_L39_0024B3C0 == 0.0f) {
            u8 *moby;
            for (moby = D_L39_0024BF5C; moby < D_L39_0024BF64; moby += 0x100) {
                if (*(s16 *)(moby + 0xAA) == 0x1C57) {
                    D_L39_0024B3C0 = *(f32 *)(moby + 0x18) + 10.0f;
                    break;
                }
            }
        }
        marker->f30 = 0xFF;
        marker->f31 = 1;
        marker->f34 |= 0x110;
        marker->f32 = 0;
        marker->f20 = 0;
        marker->f78 = ((s32 *)D_L39_0024B3B8)[*(s32 *)(hero + 0x2548)];
        *owner_slot = hero;
        marker->f34 |= 0x41;
        func_003C7C38(marker);
    }
    return marker;
}
/* localdecomp:end func_L39_0055D598 */
