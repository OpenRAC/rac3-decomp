#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003CF7B0 (src/levels/03_starship_phoenix/L03_003CF7B0.c): 83 -> 100; 125 -> 150; 250 -> 300 */
#include "vu0.h"

/* localdecomp:start func_L03_003CD780 */
extern u8 item_owned_1e_us[];
extern s32 D_L03_001D6694_003CD780;
extern s32 hero_state_us[];
extern u8 hero_position_us[];
extern void func_003BD360(void *);
extern void phoenix_path_walker_init_us(u8 *);
extern void phoenix_path_walker_take_hit(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern s32 func_00388398(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 func_00388730(void *, void *);
extern void walker_follow_spline_index(void *, s32);
extern f32 func_00388A28(f32, f32);
extern void walker_turn_towards(void *, f32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void skill_point_award(s32);
extern void func_003BF4F8(void *, void *);
extern void walker_step_in_place(void *);

/* Per-frame update for a moby with a state machine: removes itself when a global flag is clear,
 * toggles visibility, then switches on its state to wander, turn toward the hero and play
 * animations. */
void phoenix_path_walker_update_us(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x68);
    s32 st;
    f32 d[4];
    s32 t;
    if (item_owned_1e_us[0] == 0) {
        func_003BD360(a0);
        return;
    }
    if (D_L03_001D6694_003CD780 == 2 || hero_state_us[0] == 0x65) {
        a0[0x31] = 0;
        *(u16 *)(a0 + 0x34) |= 1;
    } else {
        a0[0x31] = 1;
        *(u16 *)(a0 + 0x34) &= ~1;
    }
    st = a0[0x20];
    switch (st) {
    case 0:
        phoenix_path_walker_init_us(a0);
        moby_set_state(a0, 1, -1);
        if (a0[0x43] != 2) {
            func_003BE4F0(a0, 2, 0, 10);
        }
        break;
    case 1:
        if (moby_state_entered(a0) != 0) {
            walker_set_spline_index(a0, *(s32 *)(q + 0x2A0), 1, -1);
        }
        if (func_00388398(q + 0x2C8) != 0) {
            if (points_within_radius(5.0f, a0 + 0x10, hero_position_us) != 0) {
                vec_sub_ba(d, hero_position_us, a0 + 0x10);
                if (func_00388730(d, q + 0xD0) > 0.0f) {
                    t = -*(s32 *)(q + 0x2CC);
                    *(s32 *)(q + 0x2CC) = t;
                    walker_set_spline_index(a0, *(s32 *)(q + 0x2A0), (t == 1) ? 1 : -1, -1);
                }
                *(s32 *)(q + 0x2C8) = 0x64;
            }
        }
        if (*(s32 *)(q + 0x2C8) != 0) {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 10);
            }
        } else {
            if (a0[0x43] != 2) {
                func_003BE4F0(a0, 2, 0, 10);
            }
        }
        walker_follow_spline_index(a0, *(s32 *)(q + 0x2A0));
        walker_turn_towards(a0, func_00388A28(*(f32 *)(q + 0xD0), *(f32 *)(q + 0xD4)));
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            a0[0xBC] = 0;
            *(s32 *)(q + 0x2D0) = (*(s32 *)(q + 0x2D4) != 0) ? 0x12C : 0x96;
            if (a0[0x43] != 3) {
                func_003BE4F0(a0, 3, 0, 10);
            }
            *(s32 *)(q + 0x2D8) = *(s32 *)(q + 0x2D8) + 1;
            if (*(s32 *)(q + 0x2D8) < 6) {
                func_L01_0044EBF8(a0, 1, 0.0f);
            }
            if (*(s32 *)(q + 0x2D4) != 0) {
                skill_point_award(5);
            }
            q[0x297] = 0xFF;
            func_003BF4F8(a0, q + 0x290);
        }
        if (a0[0x60] & 2) {
            if (a0[0xBC] == 0 && *(s32 *)(q + 0x2D4) != 0) {
                a0[0xBC] = 1;
                if (a0[0x43] != 1) {
                    func_003BE4F0(a0, 1, 0, 10);
                }
            } else {
                moby_set_state(a0, 1, -1);
            }
        }
        walker_step_in_place(a0);
        break;
    }
    phoenix_path_walker_take_hit(a0);
}
/* localdecomp:end func_L03_003CD780 */
