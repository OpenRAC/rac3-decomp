#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003B19E0 (src/levels/shared/L03_003B19E0.c). */
/* localdecomp:start func_L03_003AFF78 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 story_flag_0b_us[];
extern u8 item_owned_1e_us[];
extern f32 D_L03_001DE980;
__asm__(".extern D_L03_001DE980, 4");
extern u128_t D_L03_001DE990 __attribute__((section(".sdata")));
/* Ps2EeAs uses a gp-relative address for this vector in retail. */
__asm__(".extern D_L03_001DE990, 8");
extern s32 D_L03_001D6694;
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 func_0037E208(s32, s32);
extern s32 func_00388398(s32 *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(u8 *, s32, s32);
extern void func_L03_003B02A8(u8 *a0);

void func_L03_003AFF78(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);

    switch (m[0x20]) {
    case 0:
        if (story_flag_0b_us[0] != 0 && item_owned_1e_us[0] == 0) {
            *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * D_L03_001DE980;
            *(u128_t *)(m + 0x10) = D_L03_001DE990;
            *(f32 *)(m + 0xF8) = 2.5132742f;
            if (m[0x43] != 6) {
                func_003BE4F0(m, 6, 0, 10);
            }
            moby_set_state(m, 6, -1);
        } else {
            *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * D_L03_001DE980;
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            *(s32 *)(v + 0x298) = func_0037E208(0x226, 0x352);
        }
        if (func_00388398((s32 *)(v + 0x298)) != 0) {
            *(s32 *)(v + 0x298) = func_0037E208(0x226, 0x352);
            if (m[0x43] != 2) {
                func_003BE4F0(m, 2, 0, 0x14);
            }
        } else if ((m[0x60] & 2) != 0) {
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 0x14);
            }
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 4) {
                func_003BE4F0(m, 4, 0, 10);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 5) {
                func_003BE4F0(m, 5, 0, 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            *(s32 *)(v + 0x298) = func_0037E208(0xC8, 0x190);
        }
        if (func_00388398((s32 *)(v + 0x298)) != 0) {
            if (m[0x43] != 7) {
                func_003BE4F0(m, 7, 0, 10);
            }
            moby_set_state(m, 7, -1);
        }
        break;
    case 7:
        if ((m[0x60] & 2) != 0) {
            if (m[0x43] != 6) {
                func_003BE4F0(m, 6, 0, 10);
            }
            moby_set_state(m, 6, -1);
        }
        break;
    }
    if (D_L03_001D6694 == 2) {
        m[0x31] = 0;
        *(u16 *)(m + 0x34) |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            m[0x31] = 1;
            *(u16 *)(m + 0x34) &= ~1;
        }
        if ((u8)(m[0x20] - 6) >= 2) {
            func_L03_003B02A8(m);
        }
    }
}
/* localdecomp:end func_L03_003AFF78 */
