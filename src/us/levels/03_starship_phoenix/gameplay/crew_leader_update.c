#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003AF450 (src/levels/03_starship_phoenix/L03_003AF410.c) */
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern u8 story_flag_20[];
__asm__(".extern D_00142700, 16");
extern s32 game_mode_in_cutscene();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BD360(void *);
extern s32 func_00388398(void *);
extern s32 moby_state_entered(void *);
extern s32 func_0037E208(s32, s32);
extern void crew_hide_absent_members(void *);
extern void func_L03_003AE8E0_003ADB18(void *);
extern void crew_look_at(void *);
extern void crew_leader_follow_seat(void *);
extern s32 crew_leader_queued_animation(void *);

/* localdecomp:start func_L03_003ADB18 */
/* Per-frame update of an animated moby: hides it while `game_mode_in_cutscene` is true, otherwise runs a
 * state switch on byte +0x20 that picks animations with moby_anim_blend and random timers, then
 * calls three helpers. */
void crew_leader_update(u8 *a) {
    u8 *s = *(u8 **)(a + 0x68);
    s32 t;

    if (game_mode_in_cutscene() != 0) {
        a[0x31] = 0;
        *(u16 *)(a + 0x34) |= 1;
        return;
    }
    if (story_flag_20[0] == 0) {
        a[0x31] = 1;
        *(u16 *)(a + 0x34) &= 0xFFFE;
    }
    switch (a[0x20]) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        } else {
            func_003BD360(a);
            return;
        }
        crew_hide_absent_members(a);
        break;
    case 1:
        if (moby_state_entered(a) != 0) {
            *(s32 *)(s + 0x140) = 0;
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            *(s32 *)(s + 0x30C) = func_0037E208(0x226, 0x352);
        }
        if (func_00388398(s + 0x30C) != 0) {
            *(s32 *)(s + 0x30C) = func_0037E208(0x226, 0x352);
            if (a[0x43] != 1) {
                func_003BE4F0(a, 1, 0, 20);
            }
        }
        if ((a[0x60] & 2) != 0 && a[0x43] != 0) {
            func_003BE4F0(a, 0, 0, 20);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            *(s32 *)(s + 0x140) = 0;
            if (a[0x43] != 2) {
                func_003BE4F0(a, 2, 0, 10);
            }
        } else if ((a[0x60] & 2) != 0) {
            *(s32 *)(s + 0x140) = 1;
            moby_set_state(a, *(s32 *)(s + 0x13C), -1);
            t = a[0x43];
            if (t != crew_leader_queued_animation(a)) {
                func_003BE4F0(a, crew_leader_queued_animation(a), 0, 10);
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 3) {
                func_003BE4F0(a, 3, 0, 10);
            }
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 4) {
                func_003BE4F0(a, 4, 0, 10);
            }
        }
        if ((a[0x60] & 2) != 0) {
            if (a[0x43] != 7) {
                func_003BE4F0(a, 7, 0, 10);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 5) {
                func_003BE4F0(a, 5, 0, 10);
            }
        }
        if ((a[0x60] & 2) != 0) {
            if (a[0x43] != 7) {
                func_003BE4F0(a, 7, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 7) {
                func_003BE4F0(a, 7, 0, 10);
            }
        }
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 8) {
                func_003BE4F0(a, 8, 0, 10);
            }
            *(s32 *)(s + 0x140) = 0;
        } else if ((a[0x60] & 2) != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 2:
    default:
        break;
    }
    func_L03_003AE8E0_003ADB18(a);
    crew_look_at(a);
    crew_leader_follow_seat(a);
}
/* localdecomp:end func_L03_003ADB18 */
