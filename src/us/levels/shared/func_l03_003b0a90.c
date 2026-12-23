#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003B2570 (src/levels/shared/L03_003B2570.c). */
/* localdecomp:start func_L03_003B0A90 */
typedef struct {
    u8 p0[0x128];
    s32 f128;
} S_003B2570;

extern s32 D_L03_001D6694;
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern u8 item_owned_22[];
__asm__(".extern D_00142CC2, 16");
extern s32 game_mode_in_cutscene(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_003BD360(s32);
extern s32 func_00388398(s32 *);
extern s32 moby_state_entered(u8 *);
extern s32 func_0037E208(s32, s32);
extern void crew_member2_attach(void *);

void func_L03_003B0A90(u8 *a) {
    S_003B2570 *s = *(S_003B2570 **)(a + 0x68);

    switch (a[0x20]) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 3, -1);
        } else {
            func_003BD360((s32)a);
            return;
        }
    case 3:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            s->f128 = func_0037E208(0x226, 0x352);
        }
        if (func_00388398(&s->f128) != 0) {
            s->f128 = func_0037E208(0x226, 0x352);
            if (a[0x43] != 1) {
                func_003BE4F0(a, 1, 0, 0x14);
            }
        } else if ((a[0x60] & 2) != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 0x14);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 2) {
                func_003BE4F0(a, 2, 0, 10);
            }
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 3) {
                func_003BE4F0(a, 3, 0, 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 4) {
                func_003BE4F0(a, 4, 0, 10);
            }
        }
        break;
    }
    if (D_L03_001D6694 == 2) {
        a[0x31] = 0;
        *(u16 *)(a + 0x34) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0 && item_owned_22[0] == 0) {
        a[0x31] = 1;
        *(u16 *)(a + 0x34) &= 0xFFFE;
    }
    crew_member2_attach(a);
}
/* localdecomp:end func_L03_003B0A90 */
