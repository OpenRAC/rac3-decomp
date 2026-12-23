#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003C4F88 (src/levels/shared/L05_003C4F88.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C2EC0 */
extern u8 sound_slots_base_us[];
extern s32 has_varying_gravity_us;
extern u8 *areas_us;
extern u8 *cuboids_us;
extern u8 D_L05_001D66B0[8];
extern s32 machine_gun_enemy_pre_update_us(u8 *);
extern void machine_gun_enemy_die(u8 *);
extern void machine_gun_enemy_post_update_us(u8 *);
extern void machine_gun_enemy_turn_to_target(u8 *);
extern void machine_gun_enemy_fire_us(u8 *, void *, void *, f32, f32);
extern void func_003BD360(u8 *);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 enemy_knockback_update(u8 *, u8 *);
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(u8 *, s32);
extern void walker_turn_towards(u8 *, f32);
extern f32 func_00388A28(f32, f32);
extern void walker_gravity_move_to(u8 *, void *);
extern void walker_step_facing_point(u8 *, void *);
extern void walker_gravity_step(u8 *, void *, void *);
extern f32 func_00388800(void *, void *);
extern f32 func_003887C8(void *, void *);
extern f32 func_00389468(f32, f32);
extern void matrix_invert_rotation(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void moby_joint_point_local(u8 *, s32, void *);
extern s32 anim_frame_reached_us(u8 *, f32);
extern void func_003BDA38(u8 *, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
void machine_gun_enemy_update_us(u8 *a0) {
    u8 *s;
    struct { vu0_v4 v90, va0, vb0, vc0, vd0; } L;
    s32 f;
    s32 i;
    s32 id;
    u8 *snd;
    f32 d;
    f32 d1;
    f32 f20;
    f32 f21;
    s = *(u8 **)(a0 + 0x68);
    if (machine_gun_enemy_pre_update_us(a0)) {
        func_003BD360(a0);
        return;
    }
    switch (a0[0x95]) {
    case 0:
        if (moby_substate_entered(a0)) {
            *(s16 *)(s + 0x2F6) = func_0037E208(0, 0x1E);
        }
        if (*(s16 *)(s + 0x234) == 1 && func_003883C8(s + 0x2F6)) {
            moby_set_state(a0, 5, 2);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 10);
            }
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) {
                    if (a0[0x43] != 1) {
                        func_003BE4F0(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (*(s32 *)(s + 0x2FC) != -1) {
                moby_set_state(a0, 4, -1);
            }
        } else if (*(s32 *)(s + 0x2F8) != 0 && func_003883C8(s + 0x2F6)) {
            moby_set_state(a0, 5, 2);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 10);
            }
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) {
                    if (a0[0x43] != 1) {
                        func_003BE4F0(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (*(s32 *)(s + 0x2FC) != -1) {
                moby_set_state(a0, 4, -1);
            }
            *(s32 *)(s + 0x2F8) = 0;
            if (*(s32 *)(s + 0x2F0) < 300) {
                *(s32 *)(s + 0x2F0) = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (*(s16 *)(s + 0x234) == 1) {
            moby_set_state(a0, 5, 2);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 10);
            }
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) {
                    if (a0[0x43] != 1) {
                        func_003BE4F0(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (*(s32 *)(s + 0x2FC) != -1) {
                moby_set_state(a0, 4, -1);
            }
        } else if (*(s32 *)(s + 0x2F0) == 0) {
            moby_set_state(a0, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(a0)) {
            if (*(s32 *)(s + 0x424) != 0) {
                teleport_fade_start(a0, a0 + 0x10, a0 + 0xF0, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                *(s32 *)(s + 0x424) = 0;
            }
        }
        if (*(s16 *)(s + 0x234) != 1 && moby_substate_entered(a0) == 0) {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, 10);
            }
            moby_set_state(a0, 3, 1);
            *(s32 *)(s + 0x2F0) = func_0037E208(0x244, 0x258);
        }
        break;
    case 3:
        if (moby_substate_entered(a0)) {
            *(s32 *)(s + 0x2FC) = -1;
        }
        f = enemy_knockback_update(a0, s + 0x160);
        if ((f & 1) || *(f32 *)(s + 0x30) <= 0.0f) {
            machine_gun_enemy_die(a0);
            func_00388830(&L.va0, a0 + 0xE0, 3.0f);
            vec_add_ba(&L.v90, a0 + 0x10, &L.va0);
            func_L01_0032FE90(&L.v90, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 1, 0, 1,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
            func_0039FE80(5, 0, a0);
            id = *(s32 *)(s + 0x420);
            if (id != -1) {
                snd = sound_slots_base_us + id * 0x80;
                if (*(u8 **)(snd + 0xDC) == a0 && snd[0xD0] != 0) {
                    func_0039FB08(id);
                }
            }
            *(s32 *)(s + 0x420) = -1;
            func_003BD360(a0);
            return;
        }
        if (f & 2) {
            if (*(s16 *)(s + 0x234) == 1) {
                moby_set_state(a0, 5, 2);
                if (*(s32 *)(s + 0x408) != -1) {
                    u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                    if (*(s16 *)(e + 0x32) != 0) {
                        if (a0[0x43] != 1) {
                            func_003BE4F0(a0, 1, 0, 10);
                        }
                        moby_set_state(a0, 6, -1);
                    }
                }
            } else {
                moby_set_state(a0, 3, 1);
                *(s32 *)(s + 0x2F0) = func_0037E208(0x244, 0x258);
            }
        }
        break;
    }
    switch (a0[0x20]) {
    case 4:
        if (moby_state_entered(a0)) {
            s32 g = has_varying_gravity_us;
            *(s32 *)(s + 0xA8) |= 0x400;
            if (g != 0) {
                *(s32 *)(s + 0xA8) |= 0x10;
            }
            walker_set_params(a0, *(f32 *)(s + 0x404) * 2.5f * 0.000277777785f, *(f32 *)(s + 0x404) * 0.0166666675f,
                              0.00698131742f, 0.209439531f);
        }
        if (walker_follow_path_by_index(a0, *(s32 *)(s + 0x2FC))) {
            s32 g = has_varying_gravity_us;
            *(s32 *)(s + 0x2FC) = -1;
            *(s32 *)(s + 0xA8) &= ~0x400;
            if (g != 0) {
                *(s32 *)(s + 0xA8) &= ~0x10;
            }
            qzero(s + 0x110);
            moby_set_state(a0, 5, -1);
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) {
                    if (a0[0x43] != 1) {
                        func_003BE4F0(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
        } else {
            walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
        }
        break;
    case 5:
        if (*(s16 *)(s + 0x428) == 0) {
            if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, s + 0x220);
            } else {
                walker_step_facing_point(a0, s + 0x220);
            }
        }
        if (func_00388800(a0 + 0x10, s + 0x220) < 25.0f || *(s16 *)(s + 0x428) != 0) {
            moby_set_state(a0, 7, -1);
            if (a0[0x43] != 3) {
                func_003BE4F0(a0, 3, 0, 10);
            }
        }
        break;
    case 7:
        if (*(s16 *)(s + 0x428) != 0) {
            machine_gun_enemy_turn_to_target(a0);
        } else if (has_varying_gravity_us != 0) {
            vec_sub_ab(&L.v90, s + 0x220, a0 + 0x10);
            walker_gravity_step(a0, a0 + 0x10, &L.v90);
        } else {
            walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
        }
        if (a0[0x60] & 2) {
            if (a0[0x43] != 4) {
                func_003BE4F0(a0, 4, 0, 10);
            }
            moby_set_state(a0, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(a0)) {
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) { u8 *e2;
                    *(vu0_q *)(s + 0x410) =
                        *(vu0_q *)(cuboids_us + (**(s32 **)(areas_us + *(s32 *)(s + 0x408) * 0x30 + 0x40) << 7) + 0x30);
                    for (i = 0; i < *(s16 *)((e2 = areas_us + *(s32 *)(s + 0x408) * 0x30) + 0x32); i++) {
                        u8 *w = cuboids_us +
                                (*(s32 *)(*(u8 **)(areas_us + *(s32 *)(s + 0x408) * 0x30 + 0x40) + i * 4) << 7);
                        f20 = func_00388800(w + 0x30, s + 0x220);
                        if ((func_00388800(s + 0x410, s + 0x220) < f20 || func_00388800(a0 + 0x10, s + 0x410) < 2.0f) &&
                            2.0f < func_00388800(a0 + 0x10, w + 0x30)) {
                            *(vu0_q *)(s + 0x410) = *(vu0_q *)(w + 0x30);
                        }
                    }
                }
            }
        }
        if (has_varying_gravity_us != 0) {
            if (func_003887C8(a0 + 0x10, s + 0x410) < 3.0f) {
                if (has_varying_gravity_us == 0) {
                    walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                        *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
                    if (!(func_00389468(*(f32 *)(a0 + 0xF8), func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                                           *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14))) < 0.27925268f)) {
                        break;
                    }
                } else {
                    vec_sub_ab(&L.v90, s + 0x220, a0 + 0x10);
                    walker_gravity_step(a0, a0 + 0x10, &L.v90);
                    moby_set_state(a0, 7, -1);
                    if (a0[0x43] != 3) {
                        func_003BE4F0(a0, 3, 0, 10);
                    }
                    break;
                }
                moby_set_state(a0, 7, -1);

                if (a0[0x43] != 3) {
                    func_003BE4F0(a0, 3, 0, 10);
                }
            } else if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, s + 0x410);
            } else {
                walker_step_facing_point(a0, s + 0x410);
                walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                    *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
            }
        } else {
            if (func_00388800(a0 + 0x10, s + 0x410) < 1.0f) {
                if (has_varying_gravity_us != 0) {
                    vec_sub_ab(&L.v90, s + 0x220, a0 + 0x10);
                    walker_gravity_step(a0, a0 + 0x10, &L.v90);
                    moby_set_state(a0, 7, -1);
                    if (a0[0x43] != 3) {
                        func_003BE4F0(a0, 3, 0, 10);
                    }
                    break;
                } else {

                    walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                        *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
                    if (!(func_00389468(*(f32 *)(a0 + 0xF8), func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                                           *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14))) < 0.27925268f)) {
                        break;
                    }
                }
                moby_set_state(a0, 7, -1);
                if (a0[0x43] != 3) {
                    func_003BE4F0(a0, 3, 0, 10);
                }
            } else if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, s + 0x410);
            } else {
                walker_step_facing_point(a0, s + 0x410);
                walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                    *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
            }
        }
        break;
    case 8:
        if (has_varying_gravity_us == 0) {
            matrix_invert_rotation(&L.vb0, a0 + 0xC0);
            vec_sub_ab(&L.v90, s + 0x220, a0 + 0x10);
            func_003888C8(&L.v90, &L.v90, &L.vb0);
            moby_joint_point_local(a0, 0, &L.va0);
            *(f32 *)(s + 0x364) = -func_00388A28(func_00388800(&L.va0, &L.v90), L.v90.z - L.va0.z);
            moby_joint_point_local(a0, 1, &L.va0);
            *(f32 *)(s + 0x3E4) = -func_00388A28(func_00388800(&L.va0, &L.v90), L.v90.z - L.va0.z);
        }
        if (*(s16 *)(s + 0x428) != 0) {
            machine_gun_enemy_turn_to_target(a0);
        } else {
            walker_turn_towards(a0, func_00388A28(*(f32 *)(s + 0x220) - *(f32 *)(a0 + 0x10),
                                                *(f32 *)(s + 0x224) - *(f32 *)(a0 + 0x14)));
        }
        if (has_varying_gravity_us != 0) {
            vec_sub_ab(&L.v90, s + 0x220, a0 + 0x10);
            walker_gravity_step(a0, a0 + 0x10, &L.v90);
        }
        if (*(u16 *)(a0 + 0x96) >= 241) {
            moby_set_state(a0, 9, -1);
            if (a0[0x43] != 5) {
                func_003BE4F0(a0, 5, 0, 10);
            }
        }
        if ((anim_frame_reached_us(a0, 2.0f) || anim_frame_reached_us(a0, 6.0f) || anim_frame_reached_us(a0, 10.0f) ||
             anim_frame_reached_us(a0, 14.0f) || anim_frame_reached_us(a0, 18.0f) || anim_frame_reached_us(a0, 22.0f) ||
             anim_frame_reached_us(a0, 26.0f)) &&
            a0[0x42] == 4) {
            func_003BDA38(a0, 2, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, s + 0x220, &L.v90);
            machine_gun_enemy_fire_us(a0, &L.v90, &L.va0, (f32)s[0x44], *(f32 *)(s + 0x40C));
            func_00388830(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 3, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 3, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        if ((anim_frame_reached_us(a0, 4.0f) || anim_frame_reached_us(a0, 8.0f) || anim_frame_reached_us(a0, 12.0f) ||
             anim_frame_reached_us(a0, 16.0f) || anim_frame_reached_us(a0, 20.0f) || anim_frame_reached_us(a0, 24.0f) ||
             anim_frame_reached_us(a0, 28.0f)) &&
            a0[0x42] == 4) {
            func_003BDA38(a0, 3, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, s + 0x220, &L.v90);
            machine_gun_enemy_fire_us(a0, &L.v90, &L.va0, (f32)s[0x44], *(f32 *)(s + 0x40C));
            func_00388830(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 3, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 3, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        break;
    case 9:
        if (a0[0x60] & 2) {
            *(s16 *)(s + 0x42A) = 0;
            moby_set_state(a0, 5, -1);
            if (a0[0x43] != 1) {
                func_003BE4F0(a0, 1, 0, 10);
            }
            if (*(s32 *)(s + 0x408) != -1) {
                u8 *e = areas_us + *(s32 *)(s + 0x408) * 0x30;
                if (*(s16 *)(e + 0x32) != 0) {
                    if (a0[0x43] != 1) {
                        func_003BE4F0(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    machine_gun_enemy_post_update_us(a0);
}
/* localdecomp:end func_L05_003C2EC0 */
