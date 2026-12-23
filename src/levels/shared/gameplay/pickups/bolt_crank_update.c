#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00313DD0 */
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void zero_qwords(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_float(void *, f32, f32);
extern s32 moby_is_class_500_to_540(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void (**class_vtable_get_kind0(s32, s32))();
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_end_current(s32, s32);
extern void checkpoint_save(void *, void *);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void divide_vector_xyz(void *, void *, f32);
extern void game_spring(void *, void *, f32, f32, f32, f32);
extern void StepAngleTowardTarget(void *, f32, s32, f32);
extern void hero_anim_set(s32, s32, f32);
extern s32 points_within_radius(void *, void *, f32);
extern s32 hero_change_state_marcadia(s32, s32);
extern void func_L04_003FDBF0(s32, f32, f32);
extern void moby_saved_value_store(void *, s32, void *, s32, void *);

typedef struct {
    u8 pad0000[0x80];
    f32 position[4];
    u8 pad0090[0x8];
    f32 yaw;
    u8 pad009C[0x54];
    u8 motionState[0xA0];
    u8 pad0190[0x10];
    f32 targetYaw;
    u8 pad01A4[0x14];
    s32 modeTimer;
    u8 pad01BC[0xC08 - 0x1BC];
    s32 animFlags;
    s32 animBusy;
    u8 pad0C10[0x1200 - 0xC10];
    s32 canInteract;
    u8 pad1204[0x121A - 0x1204];
    u8 interactBusy;
    u8 pad121B[0x1228 - 0x121B];
    s32 groundState;
    u8 pad122C[0x2260 - 0x122C];
    f32 stickY;
    f32 stickX;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *moby;
    s32 moveState;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 disabled;
} CrankPlayer;
extern CrankPlayer hero;
extern u8 hero_yaw[];
extern u8 help_slots[];
extern u8 moby_kill_counts[];
extern u8 progress_flags[];
extern s32 level_current;
extern s32 play_time_ticks;
extern u8 mirror_mode_enabled;
extern f32 bolt_crank_radius_speed;
extern u8 *moby_array_end;
extern u8 *cuboid_table;
extern s32 camera_current_object_marcadia[];
extern u8 camera_transform_marcadia[];
extern u8 *targetable_moby_list_marcadia[];
extern u8 D_L04_00235770[];
typedef struct { u8 pad[0x464]; u8 collected[0]; } CrankLevelState;
extern CrankLevelState D_L04_00236380;
__asm__(".extern D_L04_001DC550, 4");

/* The bolt crank's update (shared by levels 04, 16, 18, 22 and 29): rac2's matched
 * bolt_crank_update_pal (rac2 src/pal/levels/06_notak/L06_0041DED0-sw.c) is the same code, with rac3's
 * extra states 0, 6 and 7, the hero state at its rac3 offsets and the crank's variables 0x40 further on.
 * Case 3's player-motion step is per-instruction VU0 asm; its hero-position copy goes through a 128-bit
 * local. */
void bolt_crank_update(u8 *moby) {
    u8 *pvars = (*(u8 **)(moby + 0x68));

    if (pvars == 0) {
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.12566371f);
        return;
    }
    {
        u8 *h = (u8 *)&hero;
        if (*(s32 *)(h + 0x25C4) != 0x37 && moby[0x20] == 3) {
            moby_set_state(moby, 1, -1);
            if (camera_current_object_marcadia[0] != 0) {
                camera_end_current(0, 4);
            }
            return;
        }
    }
    switch (moby[0x20]) {
    case 0:
        moby_set_triggered(moby, 0);
        if (*(s32 *)(pvars + 0x30) > 0) {
            void (**vt)() = class_vtable_get_kind0(0x19E1, 0x6C);
            *(s32 *)(pvars + 0x30) = -1;
            pvars[0x3E] = 8;
            (*vt[0])(moby);
            return;
        }
        *(f32 *)(pvars + 0x7C) = *(f32 *)(moby + 0x18);
        qzero(pvars + 0x80);
        moby_set_state(moby, 1, -1);
        if (*(f32 *)(pvars + 0x40) == 1.0f) {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C) - 0.5f;
            moby_set_state(moby, 5, -1);
            if (*(s32 *)(pvars + 0x30) != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            return;
        }
        *(f32 *)(pvars + 0x40) = 0.0f;
        break;
    case 1:
        if (moby < moby_array_end && *(s32 *)(pvars + 0x30) == 0) {
            u16 id = *(u16 *)(moby + 0xB2);
            if (D_L04_00236380.collected[(s16)id] != 0) {
                goto open;
            }
            {
                s32 b = moby_kill_counts[((s16)id >> 1) + (level_current << 10)];
                if (id & 1) {
                    if ((b >> 4) & 7) {
                        goto open;
                    }
                } else if (b & 7) {
                open:
                    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - 0.5f;
                    moby_set_state(moby, 5, -1);
                    *(f32 *)(pvars + 0x40) = 1.0f;
                    if (*(s32 *)(pvars + 0x30) != 0) {
                        class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
                    } else {
                        moby_set_triggered(moby, 1);
                    }
                    return;
                }
            }
        }
        {
            if (vec_distance_xy(moby + 0x10, hero.position) < 3.0f && !hero.interactBusy && !hero.disabled &&
                angle_between(hero.yaw, fast_atan2(*(f32 *)(moby + 0x10) - hero.position[0], *(f32 *)(moby + 0x14) - hero.position[1])) < 19.198622f &&
                fabs_asm(hero.position[2] - 0.3f - *(f32 *)(moby + 0x18)) < 0.2f && hero.groundState == 9 && hero.canInteract != 0 &&
                pad_pressed_within(0x80, 0xA, 0, 0) != 0 && *(u32 *)(pvars + 0x54) >= 0x1A && *(f32 *)(moby + 0x18) == *(f32 *)(pvars + 0x7C) &&
                *(f32 *)(pvars + 0x40) < 1.0f) {
                s32 ok = 1;
                s32 i;
                u8 *o;
                *(u32 *)(pvars + 0x54) = 0;
                bolt_crank_radius_speed = 0.0f;
                i = 0;
                o = targetable_moby_list_marcadia[0];
                while (o != 0) {
                    if (moby_is_class_500_to_540(o) == 0) {
                        if ((*(u8 **)(o + 0x24)) == 0 || (*(u8 **)(o + 0x24))[0x46] != 0x16) {
                            if (points_within_radius(moby + 0x10, o + 0x10, 4.5f) != 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    i++;
                    o = targetable_moby_list_marcadia[i];
                }
                if (ok) {
                    hero_change_state_marcadia(0x37, 1);
                    camera_scripted_set(0, camera_transform_marcadia, camera_transform_marcadia + 0x10, 3, 0x96, 0);
                    camera_scripted_set_angles(0, cuboid_table + (*(s32 *)(pvars + 0x60) << 7) + 0x70);
                    camera_scripted_set_position(0, cuboid_table + (*(s32 *)(pvars + 0x60) << 7) + 0x30);
                    func_L04_003FDBF0(0, *(f32 *)(pvars + 0x68), *(f32 *)(pvars + 0x6C));
                    moby_set_state(moby, 3, -1);
                    *(f32 *)(pvars + 0x64) = 0.0f;
                    *(f32 *)(pvars + 0x58) = *(f32 *)(pvars + 0x40) * (*(f32 *)(pvars + 0x70) * 6.2831855f);
                    return;
                }
            } else if (*(f32 *)(pvars + 0x40) < 1.0f) {
                (*(u32 *)(pvars + 0x54))++;
                approach_float(pvars + 0x40, 0.0f, 0.02f);
                if (0.0f < *(f32 *)(pvars + 0x40)) {
                    *(f32 *)(moby + 0xF8) = angle_sub(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x70) * 6.2831855f / 50.0f);
                }
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.010000001f;
                if (*(f32 *)(pvars + 0x7C) <= *(f32 *)(moby + 0x18)) {
                    *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C);
                }
            } else if (*(s32 *)(pvars + 0x78) != 0) {
                if (moby < moby_array_end && *(s32 *)(pvars + 0x30) == 0 && *(s32 *)(pvars + 0x74) != -1 &&
                    !(progress_flags[moby[0xB0] + level_current * 16] & 0x80)) {
                    moby_saved_value_store(pvars + 0x40, 4, moby, 2, D_L04_00235770);
                    progress_flag_set(moby[0xB0]);
                    if (*(s32 *)(pvars + 0x74) != -1) {
                        u8 *c = cuboid_table + (*(s32 *)(pvars + 0x74) << 7);
                        checkpoint_save(c + 0x30, c + 0x70);
                    }
                }
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - 0.010000001f;
                if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x7C) - 0.5f) {
                    *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C) - 0.5f;
                }
            }
            {
            u8 *g = help_slots;
            if (*(u16 *)(g + 0x8A84) == 0 && vec_distance_squared(moby + 0x10, hero.position) < 9.0f) {
                u32 t = (play_time_ticks * 5 + 2) / 6;
                u32 cur = *(u32 *)(g + 0x22C);
                if (t - cur >= 0x385 || cur == 0) {
                    help_show(0xB8B, 0x2E);
                    return;
                }
                if (cur < t) {
                    *(u32 *)(g + 0x22C) = t;
                }
            }
            }
        }
        break;
    case 3: {
        u8 *ratchet = (u8 *)&hero;
        f32 mat[16] __attribute__((aligned(16)));
        vu0_v4 v40, v50, v60, v70, v80, v90, vA0;
        vu0_q vB0;
        f32 ang, ang2, z, d, t, groundHeight;

        *(vu0_q *)&v80 = 0;
        {
            u8 *c = camera_transform_marcadia;
            v80.z = *(f32 *)(c + 0x18);
        }
        *(vu0_q *)&v70 = *(vu0_q *)&v80;
        ang = fast_atan2(*(f32 *)(ratchet + 0x80) - *(f32 *)(moby + 0x10), *(f32 *)(ratchet + 0x84) - *(f32 *)(moby + 0x14));
        if ((pad_pressed_within(0x80, 6, 0, 0) != 0 && *(s32 *)(ratchet + 0x1B8) >= 0x33) || *(f32 *)(pvars + 0x40) == 1.0f) {
            hero_change_state_marcadia(0, 1);
            if (*(s32 *)(pvars + 0x78) != 0) {
                moby_set_state(moby, 1, -1);
            } else if (*(f32 *)(pvars + 0x40) == 1.0f) {
                {
                    u8 *g = help_slots;
                    if (*(u16 *)(g + 0x8A84) == 0) {
                        *(u16 *)(g + 0x8A84) = 1;
                    }
                }
                if (moby < moby_array_end && *(s32 *)(pvars + 0x30) == 0) {
                    u16 id;
                    moby_saved_value_store(pvars + 0x40, 4, moby, 2, D_L04_00235770);
                    moby_set_state(moby, 4, -1);
                    id = *(u16 *)(moby + 0xB2);
                    if (id & 1) {
                        u8 *p = &moby_kill_counts[((s16)id >> 1) + (level_current << 10)];
                        if (((*p >> 4) & 7) != 7) {
                            *p += 0x10;
                        }
                    } else {
                        u8 *p = &moby_kill_counts[((s16)id >> 1) + (level_current << 10)];
                        if ((*p & 7) != 7) {
                            *p += 1;
                        }
                    }
                    moby_play_sound(0, 0, moby);
                    if (*(s32 *)(pvars + 0x74) != -1 && !(progress_flags[moby[0xB0] + level_current * 16] & 0x80)) {
                        moby_saved_value_store(pvars + 0x40, 4, moby, 2, D_L04_00235770);
                        progress_flag_set(moby[0xB0]);
                        if (*(s32 *)(pvars + 0x74) != -1) {
                            u8 *c = cuboid_table + (*(s32 *)(pvars + 0x74) << 7);
                            checkpoint_save(c + 0x30, c + 0x70);
                        }
                    }
                } else {
                    moby_set_state(moby, 4, -1);
                    moby_play_sound(0, 0, moby);
                }
            }
            if (*(s32 *)(pvars + 0x90) != -1) {
                camera_end_current(0, 4);
                camera_scripted_set(0, camera_transform_marcadia, camera_transform_marcadia + 0x10, 2, 0x96, 0);
                camera_scripted_set_angles(0, cuboid_table + (*(s32 *)(pvars + 0x90) << 7) + 0x70);
                camera_scripted_set_position(0, cuboid_table + (*(s32 *)(pvars + 0x90) << 7) + 0x30);
                return;
            }
            camera_end_current(0, 4);
            return;
        }
        qzero(&v40);
        v40.x = -*(f32 *)(ratchet + 0x2260);
        v40.y = -*(f32 *)(ratchet + 0x2264);
        t = vec_length_xy(&v40);
        if (1.0f < t) {
            divide_vector_xyz(&v40, &v40, t);
        }
        matrix_from_angles(mat, &v70);
        vec4_transform(&v40, &v40, mat);
        v60.x = fast_cos(*(f32 *)(((*(u8 **)(ratchet + 0x25C0))) + 0xF8));
        v60.y = fast_sin(*(f32 *)(((*(u8 **)(ratchet + 0x25C0))) + 0xF8));
        v60.z = 0.0f;
        d = vec3_dot(pvars + 0x80, &v40) - *(f32 *)(pvars + 0x5C);
        if (d > 0.0022f) {
            d = 0.0022f;
        }
        if (d < -0.0022f) {
            d = -0.0022f;
        }
        *(vu0_q *)(pvars + 0x80) = *(vu0_q *)&v40;
        *(f32 *)(pvars + 0x5C) = *(f32 *)(pvars + 0x5C) + d;
        if (*(f32 *)(pvars + 0x5C) > 0.07400001f) {
            *(f32 *)(pvars + 0x5C) = 0.07400001f;
        }
        if (*(f32 *)(pvars + 0x5C) < 0.0f) {
            *(f32 *)(pvars + 0x5C) = 0.0f;
        }
        if (fabs_asm(*(f32 *)(pvars + 0x5C)) < 0.00055f) {
            *(f32 *)(pvars + 0x5C) = 0.0f;
        }
        vec_set_length(&v50, &v60, *(f32 *)(pvars + 0x5C));
        if ((*(s32 *)(ratchet + 0xC08) & 2) && (*(u8 **)(ratchet + 0x25C0))[0x43] == 0x3F) {
            hero_anim_set(0x3A, 0, 6.0f);
        }
        if ((*(u8 **)(ratchet + 0x25C0))[0x43] != 0x3F) {
            u8 *h1 = (u8 *)&hero;
            if (*(s32 *)(h1 + 0xC0C) == 0) {
                if ((*(u8 **)(h1 + 0x25C0))[0x42] == 0x3B && fabs_asm(*(f32 *)(pvars + 0x5C)) == 0.0f) {
                    hero_anim_set(0x3A, 0, 12.0f);
                } else {
                    u8 *h2 = (u8 *)&hero;
                    if ((*(u8 **)(h2 + 0x25C0))[0x42] == 0x3A) {
                        if (*(f32 *)(pvars + 0x5C) > 0.0f) {
                            hero_anim_set(0x3B, 0, 12.0f);
                        }
                    } else {
                        u8 *h2b = (u8 *)&hero;
                        if ((*(u8 **)(h2b + 0x25C0))[0x42] == 0x3B && *(f32 *)(pvars + 0x5C) > 0.044400007f) {
                            hero_anim_set(0x3C, 0, 12.0f);
                        } else {
                            u8 *h3 = (u8 *)&hero;
                            if ((*(u8 **)(h3 + 0x25C0))[0x42] == 0x3C && *(f32 *)(pvars + 0x5C) < 0.029600004f) {
                                hero_anim_set(0x3B, 0, 13.0f);
                            }
                        }
                    }
                }
            }
        }
        z = hero.position[2];
        vec_add_ba(hero.position, hero.position, &v50);
        ang2 = fast_atan2(hero.position[0] - *(f32 *)(moby + 0x10), hero.position[1] - *(f32 *)(moby + 0x14));
        v50.x = fast_cos(ang2) * 1.05f;
        v50.y = fast_sin(ang2) * 1.05f;
        *(s32 *)&v50.z = 0;
        {
            vu0_q c, x, y;
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)hero.position));
            __asm__("sqc2 %1, %0" : "=m"(vB0) : "j"(c));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&v50));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(v80) : "j"(x));
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(v80));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(vB0));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&v90) : "j"(c));
        }
        *(s32 *)&v90.z = 0;
        vA0.x = -vec_length_xy(&v90);
        game_spring(&vA0, &bolt_crank_radius_speed, 0.0f, 0.0216f, 0.43200004f, 0.14000002f);
        vec_set_length(&v90, &v90, bolt_crank_radius_speed);
        vec_add_ab(hero.position, hero.position, &v90);
        hero.position[2] = z;
        if (mirror_mode_enabled) {
            hero.targetYaw = angle_add(-1.5707964f, ang2);
        } else {
            hero.targetYaw = angle_add(1.5707964f, ang2);
        }
        {
        f32 *playerYaw = (f32 *)hero_yaw;
        CrankPlayer *player = (CrankPlayer *)((u8 *)playerYaw - 0x98);
        StepAngleTowardTarget(playerYaw, player->targetYaw, 0, 0.12566371f);
        *(f32 *)(pvars + 0x64) = *(f32 *)(pvars + 0x64) + 0.00392f;
        player->position[2] -= *(f32 *)(pvars + 0x64) - 2.0f;
        groundHeight = raycast_down_height_front(player->position, 0, 0, 0.5f);
        player->position[2] -= 2.0f;
        if (player->position[2] < groundHeight) {
            player->position[2] = groundHeight;
            *(s32 *)(pvars + 0x64) = 0;
        }
        if (player->moby[0x43] != 0x3F) {
            f32 a = angle_add(0.2617994f, ang2);
            StepAngleTowardTarget(moby + 0xF8, a, 0, 0.06283186f);
            if (angle_sub(*(f32 *)(moby + 0xF8), a) > 1.0471976f) {
                *(f32 *)(moby + 0xF8) = angle_sub(*(f32 *)(moby + 0xF8), 1.0471976f);
            } else if (angle_sub(*(f32 *)(moby + 0xF8), a) < -1.0471976f) {
                *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 1.0471976f);
            }
        }
        }
        *(f32 *)(pvars + 0x58) = *(f32 *)(pvars + 0x58) + angle_between(ang2, ang);
        *(f32 *)(pvars + 0x40) = *(f32 *)(pvars + 0x58) / (*(f32 *)(pvars + 0x70) * 6.2831855f);
        if (1.0f < *(f32 *)(pvars + 0x40)) {
            *(f32 *)(pvars + 0x40) = 1.0f;
        }
        if (*(f32 *)(pvars + 0x40) < 0.0f) {
            *(f32 *)(pvars + 0x40) = 0.0f;
        }
        zero_qwords(hero.motionState, 0xA0);
        return;
    }
    case 4:
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - 0.010000001f;
        if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x7C) - 0.5f) {
            if (*(s32 *)(pvars + 0x90) != -1) {
                camera_end_current(0, 4);
            }
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C) - 0.5f;
            moby_set_state(moby, 5, -1);
            *(f32 *)(pvars + 0x40) = 1.0f;
            if (*(s32 *)(pvars + 0x30) != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            return;
        }
        break;
    case 5:
        *(f32 *)(pvars + 0x40) = 1.0f;
        if (*(s32 *)(pvars + 0x30) != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
        } else {
            moby_set_triggered(moby, 1);
        }
        return;
    case 6:
        *(f32 *)(pvars + 0x40) = 0.0f;
        if (*(s32 *)(pvars + 0x30) != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 0);
        } else {
            moby_set_triggered(moby, 0);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C) - 0.5f;
        break;
    case 7:
        if (*(f32 *)(moby + 0x18) == *(f32 *)(pvars + 0x7C) - 0.5f) {
            moby_play_sound(0, 0, moby);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.010000001f;
        if (*(f32 *)(pvars + 0x7C) <= *(f32 *)(moby + 0x18)) {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x7C);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L04_00313DD0 */

/* localdecomp:start func_L04_00314F58 */
/* Returns the crank's progress (pvar +0x40). */
f32 bolt_crank_progress(void *crank) {
    return (*(f32 *)((u8 *)((*(void **)((u8 *)crank + 0x68))) + 0x40));
}
/* localdecomp:end func_L04_00314F58 */

/* localdecomp:start func_L04_00314F68 */
/* Copies state from another moby's pvars: progress from its +0x60, clamped to at least 0, and
   the word at +0x60 from its +0x20. */
void func_L04_00314F68(u8 *moby, u8 *source) {
    u8 *source_pvars = *(u8 **)(source + 104);
    float progress = *(float *)(source_pvars + 96);
    u8 *pvars = *(u8 **)(moby + 104);
    if (0.0f <= progress) *(float *)(pvars + 64) = progress;
    else *(float *)(pvars + 64) = 0.0f;
    *(s32 *)(pvars + 96) = *(s32 *)(source_pvars + 32);
}
/* localdecomp:end func_L04_00314F68 */

/* localdecomp:start func_L04_00314FA0 */
extern void (**class_vtable_get_kind0())(int);

/* Calls the first handler of moby class 6625, the class the bolt crank also calls, with the
   given moby. */
void func_L04_00314FA0(int moby) {
    (*class_vtable_get_kind0(6625, 108))(moby);
}
/* localdecomp:end func_L04_00314FA0 */
