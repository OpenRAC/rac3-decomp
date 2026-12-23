#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003B11C8 (src/levels/03_starship_phoenix/L03_003B11C8.c) */
/* localdecomp:start func_L03_003AF800 */
typedef struct {
    u8 p0[0x11C];
    s32 f11C;
    u8 p120[8];
    s32 f128;
} CrewMember3Vars;

extern s32 D_L03_001D6694_003AF800;
__asm__(".extern D_L03_001D6694_003AF800, 16");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 game_mode_in_cutscene();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BD360(void *);
extern s32 func_00388398(void *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 moby_state_entered(void *);
extern s32 func_0037E208(s32, s32);
extern void crew_member_look_at(void *);
extern void crew_member3_attach(void *);

/* Steps an idle moby: hides it while a flag is set, then cycles states with timer_tick and random
 * timers, blends animations with moby_anim_blend, and removes itself with moby_remove when its flag
 * is clear. */
void crew_member3_update_us(u8 *a) {
    CrewMember3Vars *s = *(CrewMember3Vars **)(a + 0x68);
    s32 v;
    unsigned long t;

    if (D_L03_001D6694_003AF800 == 2) {
        a[0x31] = 0;
        *(u16 *)(a + 0x34) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        t = D_00142C40[0];
        if (((t >> 1) & 1) == 0) {
            a[0x31] = 1;
            *(u16 *)(a + 0x34) &= 0xFFFE;
        }
    }
    switch (a[0x20]) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            *(f32 *)(a + 0x2C) = *(f32 *)(*(u8 **)(a + 0x24) + 0x24) * 1.25f;
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        } else {
            func_003BD360(a);
            return;
        }
    case 1:
        if (func_00388398(&s->f11C) != 0) {
            s->f11C = func_0037E250(1200.0f, 2400.0f);
            v = func_0037E1D8(3) == 0;
            if (a[0x43] != v) {
                func_003BE4F0(a, v, 0, 10);
            }
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        if ((a[0x60] & 2) != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            if (a[0x43] != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            s->f128 = func_0037E208(600, 800);
        }
        if (func_00388398(&s->f128) != 0) {
            s->f128 = func_0037E208(600, 800);
            if (a[0x43] != 1) {
                func_003BE4F0(a, 1, 0, 0x14);
            }
        }
        if ((a[0x60] & 2) != 0) {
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
    crew_member_look_at(a);
    crew_member3_attach(a);
}
/* localdecomp:end func_L03_003AF800 */
