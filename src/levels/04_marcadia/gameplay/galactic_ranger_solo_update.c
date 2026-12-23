#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

/* localdecomp:start func_L04_003CD2C0 */
#include "vu0.h"

extern s32 galactic_ranger_solo_prelude(u8 *a0);
extern void galactic_ranger_solo_remove(u8 *arg0, s32 arg1);
extern void galactic_ranger_solo_timers_tick(u8 *);
extern void galactic_ranger_solo_set_sequence(u8 *, s32, s32, s32);
extern void galactic_ranger_solo_hover(u8 *, u8 *);
extern void galactic_ranger_solo_jets_draw();
extern void moby_killed_default(void *a0);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 timer_tick(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 walker_turn_towards(u8 *, f32);
extern void walker_set_params(u8 *, f32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 enemy_knockback_update(u8 *, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void walker_step(u8 *, void *, f32);
extern f32 moby_anim_frame_number(u8 *);
extern void draw_callback_add(void *, void *);
extern void galactic_ranger_jets_smoke(u8 *, u8 *);
extern void walker_step_in_place(u8 *);
extern u8 hero_position[];
extern s32 hero_moby[];
extern u8 zero_vector[8];
extern f32 galactic_ranger_solo_runup_speed;
extern f32 galactic_ranger_solo_runup_accel;
__asm__(".extern D_L04_001DE9F0, 4");
__asm__(".extern D_L04_001DE9F4, 4");

/* Update of a two-part Galactic Ranger that acts on its own (legs, with the torso moby at pvar
   +0x300). The sub-state picks what to do next and the state runs it, including firing Ranger
   shots at its target, dying, and taking off and flying. */
void galactic_ranger_solo_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 point;
    vu0_v4 direction;
    vu0_v4 jittered_target;
    f32 f;
    s32 knockback;

    if (galactic_ranger_solo_prelude(moby) != 0) {
        galactic_ranger_solo_remove(moby, 1);
        return;
    }
    switch (moby[0x95]) {
    case 0:
        if (moby[0x20] != 0xC) {
            if ((moby_substate_entered(moby) != 0) || ((moby[0x20] == 2) && (moby[0x94] == 9))) {
                if ((moby[0x94] != 9) && (vec_distance_xy(moby + 0x10, hero_position) < *(f32 *)(pvars + 0x2E4))) {
                    moby_set_state(moby, 9, -1);
                } else {
                    *(s32 *)(pvars + 0x2F4) = rand_int(0, 0x2D);
                    moby_set_state(moby, 3, -1);
                }
            }
            if ((*(s16 *)(pvars + 0x234) == 1) && (timer_tick(pvars + 0x2F4) != 0)) {
                if (rand_below(5) != 0) {
                    moby_set_state(moby, 1, 1);
                } else {
                    moby_set_state(moby, 1, 2);
                }
            }
        }
        break;
    case 1:
        if (moby[0x20] != 0xC) {
            if ((moby_substate_entered(moby) != 0) || ((moby[0x20] == 2) && (moby[0x94] == 0xA) && (*(s32 *)(pvars + 0x2FC) <= 0))) {
                *(s32 *)(pvars + 0x2F4) = rand_int(0x3C, 0x78);
                *(s32 *)(pvars + 0x2F0) = rand_int(0x12C, 0x258);
                *(s32 *)(pvars + 0x2FC) = rand_int(2, 4);
                moby_set_state(moby, 5, -1);
            }
            if (moby[0x20] == 4) {
                if (*(s16 *)(pvars + 0x234) == 1) {
                    if (timer_tick(pvars + 0x2F4) != 0) {
                        moby_set_state(moby, 6, -1);
                    }
                } else {
                    if (timer_tick(pvars + 0x2F0) != 0) {
                        moby_set_state(moby, 1, 0);
                    }
                }
            } else if (moby[0x20] == 2) {
                if ((moby[0x94] == 4) || (moby[0x94] == 5)) {
                    moby_set_state(moby, 4, -1);
                } else if (moby[0x94] == 6) {
                    moby_set_state(moby, 7, -1);
                } else if (moby[0x94] == 7) {
                    moby_set_state(moby, 0xA, -1);
                } else if (moby[0x94] == 0xA) {
                    if (*(s16 *)(pvars + 0x234) == 1) {
                        *(s32 *)(pvars + 0x2FC) = *(s32 *)(pvars + 0x2FC) - 1;
                        moby_set_state(moby, 7, -1);
                    } else {
                        moby_set_state(moby, 1, 1);
                    }
                }
            }
        }
        break;
    case 2:
        if (moby[0x20] != 0xC) {
            if (moby_substate_entered(moby) != 0) {
                moby_set_state(moby, 7, -1);
            }
            if (moby[0x20] == 2) {
                if (moby[0x94] == 7) {
                    moby_set_state(moby, 8, -1);
                } else {
                    moby_set_state(moby, 1, 1);
                }
            }
        }
        break;
    }

    switch (moby[0x20]) {
    case 3:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0, 0, 8);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xC, 0, 2);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xB, 0, 2);
        }
        if (moby[0x60] & 2) {
            galactic_ranger_solo_set_sequence(moby, 0xC, 0, 2);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xD, 0, 2);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 6, 0, 7);
        }
        f = fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14));
        walker_turn_towards(moby, f);
        f = fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14));
        if (angle_between(*(f32 *)(moby + 0xF8), f) < 0.05235988f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 4, 0, 7);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 5, 0, 7);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 2, 0, 2);
        }
        if ((anim_frame_reached(*(u8 **)(pvars + 0x300), 0.5f) != 0) && (*(s32 *)(pvars + 0x230) != hero_moby[0])) {
            moby_point_position(*(u8 **)(pvars + 0x300), 0, &point);
            vec_sub_ab(&direction, pvars + 0x220, &point);
            if ((*(s16 *)(pvars + 0x30C) != 0) && (rand_below(0x64) < 0x1A)) {
                vec_sub_ab(&direction, pvars + 0x220, &point);
                galactic_ranger_shot_spawn(moby, &point, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, (f32)pvars[0x44], 0.65f);
            } else {
                jittered_target = *(vu0_v4 *)(pvars + 0x220);
                jittered_target.x += rand_range_signed(0.0f, 0.5f);
                jittered_target.y += rand_range_signed(0.0f, 0.5f);
                jittered_target.z += 1.0f;
                vec_sub_ab(&direction, &jittered_target, &point);
                galactic_ranger_shot_spawn(moby, &point, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
            }
            f = rand_range(8.0f, 10.0f);
            particle_spawn_ember(&point, zero_vector, 0x11, 0x50, 0xDD0040, 0, f * 0.25f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
            f = f * 0.15f;
            particle_spawn_ember(&point, zero_vector, 0x11, 0x50, 0xDDDDDD, 0, f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 12:
        knockback = enemy_knockback_update(moby, pvars + 0x160);
        if (*(s16 *)(pvars + 0x30E) == 0) {
            *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
        }
        if ((knockback & 1) || (*(f32 *)(pvars + 0x30) <= 0.0f)) {
            func_L01_00451FE0(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_L01_00451FE0(*(u8 **)(pvars + 0x300), 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_killed_default(moby);
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            galactic_ranger_solo_remove(moby, 1);
            return;
        }
        if (knockback & 2) {
            moby[0xBE] &= 0xFD;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 13:
        if ((*(s32 *)(pvars + 0x2F4) != 0) && (timer_tick(pvars + 0x2F4) != 0)) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, galactic_ranger_solo_runup_accel * 0.00040000002f, galactic_ranger_solo_runup_speed * 0.020000001f, 0.010053097f, 0.25132743f);
            *(s32 *)(pvars + 0xA8) |= 1;
            galactic_ranger_solo_set_sequence(moby, 7, rand_int(0, 6), 8);
        }
        direction.x = fast_cos(*(f32 *)(pvars + 0x314));
        direction.y = fast_sin(*(f32 *)(pvars + 0x314));
        direction.z = 0.0f;
        vec_scale(&point, &direction, 10.0f);
        vec_add_ab(&point, &point, moby + 0x10);
        walker_step(moby, &point, *(f32 *)(pvars + 0x314));
        if (*(f32 *)(pvars + 0x310) < direction.x * *(f32 *)(moby + 0x10) + direction.y * *(f32 *)(moby + 0x14)) {
            if (30.0f < *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x100)) {
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            *(f32 *)(pvars + 0x314) += rand_range(-0.08726646f, 0.08726646f);
            *(f32 *)(pvars + 0x110) = fast_cos(*(f32 *)(pvars + 0x314)) * 0.20000002f;
            *(f32 *)(pvars + 0x114) = fast_sin(*(f32 *)(pvars + 0x314)) * 0.20000002f;
            *(f32 *)(pvars + 0x118) = 0.16000001f;
            *(s32 *)(pvars + 0x100) = 0;
            *(s32 *)(pvars + 0xF8) = 0;
            qzero(pvars + 0xC0);
            *(s32 *)(pvars + 0xFC) = 0;
            *(s32 *)(pvars + 0x148) = -1;
            galactic_ranger_solo_set_sequence(moby, 0xE, 2, 8);
        }
        galactic_ranger_solo_hover(moby, pvars);
        if (moby[0x60] & 2) {
            *(s32 *)(pvars + 0x2F4) = 0;
            galactic_ranger_solo_set_sequence(moby, 0xF, 0, 4);
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 16:
        galactic_ranger_solo_hover(moby, pvars);
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            if (timer_tick(pvars + 0x2F4) != 0) {
                moby_set_state(moby, 0x11, -1);
            }
        } else {
            if (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x100) < 32.0f) {
                *(s32 *)(pvars + 0x2F4) = rand_int(1, 0x1E);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x2F4) = 0;
            galactic_ranger_solo_set_sequence(moby, 0x10, 0, 4);
        }
        galactic_ranger_solo_hover(moby, pvars);
        if (moby[0x43] == 0x10) {
            if (8.0f < moby_anim_frame_number(moby)) {
                draw_callback_add(galactic_ranger_solo_jets_draw, moby);
                *(s32 *)(pvars + 0x2F4) += 1;
            }
        }
        galactic_ranger_jets_smoke(moby, pvars);
        if (moby[0x60] & 2) {
            galactic_ranger_solo_set_sequence(moby, 0x11, 0, 4);
            moby_set_state(moby, 0x12, -1);
        }
        break;
    case 18:
        galactic_ranger_solo_hover(moby, pvars);
        draw_callback_add(galactic_ranger_solo_jets_draw, moby);
        galactic_ranger_jets_smoke(moby, pvars);
        if (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x100) < 0.5f) {
            moby_set_state(moby, 0x13, -1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x2F4) = 0;
            *(s32 *)(pvars + 0xA8) &= ~1;
            galactic_ranger_solo_set_sequence(moby, 0x12, 0, 4);
        }
        walker_step_in_place(moby);
        draw_callback_add(galactic_ranger_solo_jets_draw, moby);
        *(s32 *)(pvars + 0x2F4) += 1;
        galactic_ranger_jets_smoke(moby, pvars);
        if (moby[0x60] & 2) {
            galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
            moby_set_state(moby, 3, 0);
        }
        break;
    }
    galactic_ranger_solo_timers_tick(moby);
}
/* localdecomp:end func_L04_003CD2C0 */

/* localdecomp:start func_L04_003CE120 */
extern s32 galactic_ranger_solo_init(u8 *a0);
extern s32 galactic_ranger_solo_take_damage(u8 *a0, u8 *a1, s32 a2);
extern void enemy_group_alert_same_class(void *a0);
extern void moby_killed_default(void *a0);
extern void moby_attach_to_joint(void *a0, void *a1, s32 a2, s32 a3);
extern f32 vec_distance_squared(void *a0, void *a1);
extern void moby_ground_probe(void *a0);
extern s32 point_in_cuboid(void *a0, s32 a1, s32 a2);
extern void enemy_roster_add(void *a0, s32 a1);
extern void enemy_find_target(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, f32 f1, f32 f2, f32 f3);
extern u8 camera_transform_marcadia[];
__asm__(".extern D_L04_001E2840, 16");
extern u8 hero_position[];
__asm__(".extern D_001A4C60, 16");

/* The common first part of the ranger's frame: initializes it, handles hits, keeps the torso
   attached, notes whether the hero is in its two cuboids, joins the enemy roster and looks for a
   target. Returns 1 when the ranger is gone and the update should stop. */
s32 galactic_ranger_solo_prelude(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *torso;
    f32 distance;

    if (moby[0x20] == 0) {
        if (galactic_ranger_solo_init(moby) != 0) {
            return 1;
        }
    }
    if (galactic_ranger_solo_take_damage(moby, pvars + 0x160, 0) != 0) {
        enemy_group_alert_same_class(moby);
    }
    if (pvars[0x5E] != 0) {
        moby_killed_default(moby);
        return 1;
    }
    if (*(u8 **)(pvars + 0x300) != 0) {
        torso = *(u8 **)(pvars + 0x300);
        *(long *)(torso + 0x38) = *(long *)(moby + 0x38);
        moby_attach_to_joint(moby, *(u8 **)(pvars + 0x300), 0, 0);
        torso = *(u8 **)(pvars + 0x300);
        if (torso[0x31] != 0) {
            distance = vec_distance_squared(camera_transform_marcadia, torso + 0x10);
            if (distance < 576.0f) {
                moby_ground_probe(*(u8 **)(pvars + 0x300));
                (*(u8 **)(pvars + 0x300))[0x6F] = 0x16;
            }
        }
    }
    if (moby[0x31] != 0) {
        distance = vec_distance_squared(camera_transform_marcadia, moby + 0x10);
        if (distance < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    *(s16 *)(pvars + 0x30C) = (*(s32 *)(pvars + 0x304) != -1) && (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x304), 0) != 0);
    *(s16 *)(pvars + 0x30E) = (*(s32 *)(pvars + 0x308) != -1) && (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x308), 0) != 0);
    enemy_roster_add(moby, 1);
    if (moby[0x20] == 0) {
        enemy_find_target(moby, *(s32 *)(pvars + 0x2E8), 0, 0, 1, 1, 3, 0, 0, 0, *(f32 *)(pvars + 0x2EC), 10.0f, 1.0f);
    } else {
        enemy_find_target(moby, *(s32 *)(pvars + 0x2E0), 0, 0, 1, 1, 3, 0, 0, 0, *(f32 *)(pvars + 0x2E4), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L04_003CE120 */

/* localdecomp:start func_L04_003CE348 */
typedef int u128_3CE348 __attribute__((mode(TI)));

typedef struct GalacticRangerSoloVars {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x2];
    u8 f38;
    u8 f39;
    u8 pad3A[0x6];
    f32 f40;
    u8 f44;
    u8 pad45[0x13];
    u8 f58;
    u8 pad59[0x1];
    u8 f5A;
    u8 pad5B[0x15];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0xCC];
    u8 f170;
    u8 f171;
    u8 f172;
    u8 pad173[0x3];
    u8 f176;
    u8 pad177[0x19];
    f32 f190;
    f32 f194;
    s16 f198;
    u8 pad19A[0x2];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 f1D8;
    u8 f1D9;
    u8 f1DA;
    u8 f1DB;
    u8 pad1DC[0x64];
    s32 f240;
    u8 pad244[0xA];
    u8 f24E;
    u8 f24F;
    u8 pad250[0x80];
    u128_3CE348 f2D0;
    u8 pad2E0[0x10];
    s32 f2F0;
    s32 f2F4;
    s32 f2F8;
    u8 pad2FC[0x4];
    void * f300;
    s32 f304;
    s32 f308;
    s16 f30C;
    s16 f30E;
} GalacticRangerSoloVars;

extern void *moby_spawn(s32 a0, s32 a1);
extern s32 moby_follow_parent(void *a0, u8 *a1);
extern void (**class_vtable_get_kind0(s32 a0, s32 a1))(u8 *);
extern void moby_remove(u8 *a0);
extern void galactic_ranger_solo_set_sequence(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);

/* Initializes the ranger: home position, hit and walker settings, default health and the torso
   moby (class 0x19C1). Then either hands it to class 0x19E1's handler or starts it in state 3.
   Returns 0. */
s32 galactic_ranger_solo_init(u8 *moby) {
    GalacticRangerSoloVars *pvars = *(GalacticRangerSoloVars **)(moby + 0x68);
    s16 health;
    u128_3CE348 position;
    void *torso;
    void (**handlers)(u8 *);

    position = *(u128_3CE348 *)(moby + 0x10);
    pvars->f198 = 0;
    pvars->f2D0 = position;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    health = pvars->f34;
    pvars->f1A8 = 255;
    pvars->f190 = 0.5f;
    pvars->f1D8 = 2;
    pvars->f1DA = 0;
    pvars->f1DB = 255;
    pvars->f176 = 255;
    pvars->f171 = 255;
    pvars->f170 = 12;
    pvars->f194 = 0.5f;
    pvars->f19C = 0.15f;
    pvars->f1D7 = 1;
    pvars->f1D9 = 2;
    pvars->f172 = 255;
    pvars->f70 = 0.75f;
    pvars->f74 = 0.2f;
    pvars->f78 = 1.0f;
    pvars->f7C = 1.75f;
    pvars->f80 = 1.3089969f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->f58 = 20;
    pvars->f5A = 14;

    if (health == 0 || pvars->f30 <= 0.0f) {
        pvars->f34 = 10;
        pvars->f30 = 10.0f;
    }
    if (pvars->f44 == 0) {
        pvars->f44 = 1;
    }
    pvars->f40 = 2.0f;
    pvars->f38 = 1;
    pvars->f39 = 1;
    if (pvars->f300 == 0) {
        torso = moby_spawn(0x19C1, 0x80);
        pvars->f300 = torso;
        moby_follow_parent(torso, moby);
    }

    pvars->f30C = (pvars->f304 == -1);
    pvars->f30E = (pvars->f308 == -1);
    pvars->f2F0 = 0;
    pvars->f2F4 = 0;
    pvars->f2F8 = 0;
    if (pvars->f240 > 0) {
        handlers = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->f240 = -1;
        galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
        pvars->f24E = 11;
        pvars->f24F = 4;
        (*handlers)(moby);
        if (pvars->f300 != 0) {
            moby_remove(pvars->f300);
            pvars->f300 = 0;
        }
    } else {
        moby_set_state(moby, 3, 0);
        galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
    }
    return 0;
}
/* localdecomp:end func_L04_003CE348 */

/* localdecomp:start func_L04_003CE5A8 */
extern void moby_remove(u8 *a0);
extern void (**class_vtable_get_kind0(s32 a0, s32 a1))(u8 *);

/* Removes the ranger and its torso. If pvar +0x240 is set it is handed to class 0x19E1's
   handlers instead (the second one only when arg1 is non-zero). */
void galactic_ranger_solo_remove(u8 *moby, s32 notify) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    void (**handlers)(u8 *);

    if (*(u32 *)(pvars + 0x300) != 0) {
        moby_remove(*(u8 **)(pvars + 0x300));
        *(u32 *)(pvars + 0x300) = 0;
    }
    if (*(u32 *)(pvars + 0x240) != 0) {
        handlers = class_vtable_get_kind0(6625, 108);
        (*handlers)(moby);
        if (notify != 0) {
            handlers[1](moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003CE5A8 */
