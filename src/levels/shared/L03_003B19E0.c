#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B19E0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 story_flag_0b[];
extern u8 item_owned_1e_us[];
extern f32 D_L03_001DE940;
__asm__(".extern D_L03_001DE940, 4");
extern u8 D_L03_001DE950[8];
__asm__(".extern D_L03_001DE950, 8");
extern s32 game_mode_current_splitters;
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick(void *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(void *, s32, s32);
extern void func_L03_003B1D38(u8 *a0);

/* Update of an animated character: picks its starting place and state from two save flags, plays
   the sequence for each state with an occasional idle fidget, and hides it during cutscenes. */
void func_L03_003B19E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (story_flag_0b[0] != 0 && item_owned_1e_us[0] == 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_L03_001DE940;
            *(u128_t *)(moby + 0x10) = *(u128_t *)D_L03_001DE950;
            *(f32 *)(moby + 0xF8) = 2.5132742f;
            if (moby[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        } else {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_L03_001DE940;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            *(s32 *)(vars + 0x298) = (rand_int(0x226, 0x352) * 5 + 2) / 6;
        }
        if (timer_tick(vars + 0x298) != 0) {
            *(s32 *)(vars + 0x298) = (rand_int(0x226, 0x352) * 5 + 2) / 6;
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 0x11);
            }
        } else if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(vars + 0x298) = rand_int(0xA7, 0x14D);
        }
        if (timer_tick(vars + 0x298) != 0) {
            if (moby[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, 8);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    if (game_mode_current_splitters == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= ~1;
        }
        if ((u8)(moby[0x20] - 6) >= 2) {
            func_L03_003B1D38(moby);
        }
    }
}
/* localdecomp:end func_L03_003B19E0 */
