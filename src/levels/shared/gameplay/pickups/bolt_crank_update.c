#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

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
extern void camera_class5_set_floats(s32, f32, f32);
extern void moby_saved_value_store(void *, s32, void *, s32, void *);

extern struct Hero hero;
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
extern CrankLevelState D_L04_00236380;


typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40;
} BoltCrankProgressVars;


__asm__(".extern D_L04_001DC550, 4");

/* The bolt crank's update (shared by levels 04, 16, 18, 22 and 29): rac2's matched
 * bolt_crank_update_pal (rac2 src/pal/levels/06_notak/L06_0041DED0-sw.c) is the same code, with rac3's
 * extra states 0, 6 and 7, the hero state at its rac3 offsets and the crank's variables 0x40 further on.
 * Case 3's player-motion step is per-instruction VU0 asm; its hero-position copy goes through a 128-bit
 * local. */
void bolt_crank_update(struct Moby *moby) {
    struct BoltCrankVars *pvars = (moby->pvar);

    if (pvars == 0) {
        moby->rotation.z = angle_add(moby->rotation.z, 0.12566371f);
        return;
    }
    {
        struct Hero *h = &hero;
        if (h->state != 0x37 && moby->state == 3) {
            moby_set_state(moby, 1, -1);
            if (camera_current_object_marcadia[0] != 0) {
                camera_end_current(0, 4);
            }
            return;
        }
    }
    switch (moby->state) {
    case 0:
        moby_set_triggered(moby, 0);
        if (pvars->unk_30 > 0) {
            void (**vt)() = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->unk_30 = -1;
            pvars->unk_3E = 8;
            (*vt[0])(moby);
            return;
        }
        pvars->position_z = moby->position.z;
        qzero(&pvars->unk_80);
        moby_set_state(moby, 1, -1);
        if (pvars->progress == 1.0f) {
            moby->position.z = pvars->position_z - 0.5f;
            moby_set_state(moby, 5, -1);
            if (pvars->unk_30 != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            return;
        }
        pvars->progress = 0.0f;
        break;
    case 1:
        if (moby < moby_array_end && pvars->unk_30 == 0) {
            u16 id = moby->uid;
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
                    moby->position.z = moby->position.z - 0.5f;
                    moby_set_state(moby, 5, -1);
                    pvars->progress = 1.0f;
                    if (pvars->unk_30 != 0) {
                        class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
                    } else {
                        moby_set_triggered(moby, 1);
                    }
                    return;
                }
            }
        }
        {
            if (vec_distance_xy(&moby->position, &hero.pos.x) < 3.0f && !hero.item_slots[0].thrown && !hero.body_kind &&
                angle_between(hero.rot.z, fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y)) < 19.198622f &&
                fabs_asm(hero.pos.z - 0.3f - moby->position.z) < 0.2f && hero.item_slots[0].item == 9 && hero.item_slots[0].moby != 0 &&
                pad_pressed_within(0x80, 0xA, 0, 0) != 0 && pvars->counter >= 0x1A && moby->position.z == pvars->position_z &&
                pvars->progress < 1.0f) {
                s32 ok = 1;
                s32 i;
                struct Moby *o;
                pvars->counter = 0;
                bolt_crank_radius_speed = 0.0f;
                i = 0;
                o = targetable_moby_list_marcadia[0];
                while (o != 0) {
                    if (moby_is_class_500_to_540(o) == 0) {
                        if ((o->pclass) == 0 || (((u8 *)o->pclass))[0x46] != 0x16) {
                            if (points_within_radius(&moby->position, &o->position, 4.5f) != 0) {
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
                    camera_scripted_set_angles(0, cuboid_table + (pvars->cuboid_index << 7) + 0x70);
                    camera_scripted_set_position(0, cuboid_table + (pvars->cuboid_index << 7) + 0x30);
                    camera_class5_set_floats(0, pvars->unk_68, pvars->unk_6C);
                    moby_set_state(moby, 3, -1);
                    pvars->fall_speed = 0.0f;
                    pvars->unk_58 = pvars->progress * (pvars->unk_70 * 6.2831855f);
                    return;
                }
            } else if (pvars->progress < 1.0f) {
                (pvars->counter)++;
                approach_float(&pvars->progress, 0.0f, 0.02f);
                if (0.0f < pvars->progress) {
                    moby->rotation.z = angle_sub(moby->rotation.z, pvars->unk_70 * 6.2831855f / 50.0f);
                }
                moby->position.z = moby->position.z + 0.010000001f;
                if (pvars->position_z <= moby->position.z) {
                    moby->position.z = pvars->position_z;
                }
            } else if (pvars->unk_78 != 0) {
                if (moby < moby_array_end && pvars->unk_30 == 0 && pvars->cuboid_index2 != -1 &&
                    !(progress_flags[moby->mission + level_current * 16] & 0x80)) {
                    moby_saved_value_store(&pvars->progress, 4, moby, 2, D_L04_00235770);
                    progress_flag_set(moby->mission);
                    if (pvars->cuboid_index2 != -1) {
                        u8 *c = cuboid_table + (pvars->cuboid_index2 << 7);
                        checkpoint_save(c + 0x30, c + 0x70);
                    }
                }
                moby->position.z = moby->position.z - 0.010000001f;
                if (moby->position.z <= pvars->position_z - 0.5f) {
                    moby->position.z = pvars->position_z - 0.5f;
                }
            }
            {
            struct HelpSlot *g = help_slots;
            if (((BoltCrankUpdateDataView *)g)->unk_8A84 == 0 && vec_distance_squared(&moby->position, &hero.pos.x) < 9.0f) {
                u32 t = (play_time_ticks * 5 + 2) / 6;
                u32 cur = g->unk_22C;
                if (t - cur >= 0x385 || cur == 0) {
                    help_show(0xB8B, 0x2E);
                    return;
                }
                if (cur < t) {
                    g->unk_22C = t;
                }
            }
            }
        }
        break;
    case 3: {
        struct Hero *ratchet = &hero;
        f32 mat[16] __attribute__((aligned(16)));
        vu0_v4 v40, v50, v60, v70, v80, v90, vA0;
        vu0_q vB0;
        f32 ang, ang2, z, d, t, groundHeight;

        *(vu0_q *)&v80 = 0;
        {
            u8 *c = camera_transform_marcadia;
            v80.z = ((BoltCrankUpdateData *)c)->unk_18;
        }
        v70 = v80;
        ang = fast_atan2(ratchet->pos.x - moby->position.x, ratchet->pos.y - moby->position.y);
        if ((pad_pressed_within(0x80, 6, 0, 0) != 0 && ratchet->state_timer >= 0x33) || pvars->progress == 1.0f) {
            hero_change_state_marcadia(0, 1);
            if (pvars->unk_78 != 0) {
                moby_set_state(moby, 1, -1);
            } else if (pvars->progress == 1.0f) {
                {
                    struct HelpSlot *g = help_slots;
                    if (((BoltCrankUpdateDataView *)g)->unk_8A84 == 0) {
                        ((BoltCrankUpdateDataView *)g)->unk_8A84 = 1;
                    }
                }
                if (moby < moby_array_end && pvars->unk_30 == 0) {
                    u16 id;
                    moby_saved_value_store(&pvars->progress, 4, moby, 2, D_L04_00235770);
                    moby_set_state(moby, 4, -1);
                    id = moby->uid;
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
                    if (pvars->cuboid_index2 != -1 && !(progress_flags[moby->mission + level_current * 16] & 0x80)) {
                        moby_saved_value_store(&pvars->progress, 4, moby, 2, D_L04_00235770);
                        progress_flag_set(moby->mission);
                        if (pvars->cuboid_index2 != -1) {
                            u8 *c = cuboid_table + (pvars->cuboid_index2 << 7);
                            checkpoint_save(c + 0x30, c + 0x70);
                        }
                    }
                } else {
                    moby_set_state(moby, 4, -1);
                    moby_play_sound(0, 0, moby);
                }
            }
            if (pvars->cuboid_index3 != -1) {
                camera_end_current(0, 4);
                camera_scripted_set(0, camera_transform_marcadia, camera_transform_marcadia + 0x10, 2, 0x96, 0);
                camera_scripted_set_angles(0, cuboid_table + (pvars->cuboid_index3 << 7) + 0x70);
                camera_scripted_set_position(0, cuboid_table + (pvars->cuboid_index3 << 7) + 0x30);
                return;
            }
            camera_end_current(0, 4);
            return;
        }
        qzero(&v40);
        v40.x = -ratchet->stick_x;
        v40.y = -ratchet->stick_y;
        t = vec_length_xy(&v40);
        if (1.0f < t) {
            divide_vector_xyz(&v40, &v40, t);
        }
        matrix_from_angles(mat, &v70);
        vec4_transform(&v40, &v40, mat);
        v60.x = fast_cos(ratchet->body_moby->rotation.z);
        v60.y = fast_sin(ratchet->body_moby->rotation.z);
        v60.z = 0.0f;
        d = vec3_dot(&pvars->unk_80, &v40) - pvars->crank_speed;
        if (d > 0.0022f) {
            d = 0.0022f;
        }
        if (d < -0.0022f) {
            d = -0.0022f;
        }
        pvars->unk_80 = v40;
        pvars->crank_speed = pvars->crank_speed + d;
        if (pvars->crank_speed > 0.07400001f) {
            pvars->crank_speed = 0.07400001f;
        }
        if (pvars->crank_speed < 0.0f) {
            pvars->crank_speed = 0.0f;
        }
        if (fabs_asm(pvars->crank_speed) < 0.00055f) {
            pvars->crank_speed = 0.0f;
        }
        vec_set_length(&v50, &v60, pvars->crank_speed);
        if ((ratchet->anim_flags & 2) && ratchet->body_moby->cur_seq == 0x3F) {
            hero_anim_set(0x3A, 0, 6.0f);
        }
        if (ratchet->body_moby->cur_seq != 0x3F) {
            struct Hero *h1 = &hero;
            if (h1->anim_changing == 0) {
                if (h1->body_moby->prev_seq == 0x3B && fabs_asm(pvars->crank_speed) == 0.0f) {
                    hero_anim_set(0x3A, 0, 12.0f);
                } else {
                    struct Hero *h2 = &hero;
                    if (h2->body_moby->prev_seq == 0x3A) {
                        if (pvars->crank_speed > 0.0f) {
                            hero_anim_set(0x3B, 0, 12.0f);
                        }
                    } else {
                        struct Hero *h2b = &hero;
                        if (h2b->body_moby->prev_seq == 0x3B && pvars->crank_speed > 0.044400007f) {
                            hero_anim_set(0x3C, 0, 12.0f);
                        } else {
                            struct Hero *h3 = &hero;
                            if (h3->body_moby->prev_seq == 0x3C && pvars->crank_speed < 0.029600004f) {
                                hero_anim_set(0x3B, 0, 13.0f);
                            }
                        }
                    }
                }
            }
        }
        z = hero.pos.z;
        vec_add_ba(&hero.pos.x, &hero.pos.x, &v50);
        ang2 = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        v50.x = fast_cos(ang2) * 1.05f;
        v50.y = fast_sin(ang2) * 1.05f;
        *(s32 *)&v50.z = 0;
        {
            vu0_q c, x, y;
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&hero.pos));
            __asm__("sqc2 %1, %0" : "=m"(vB0) : "j"(c));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&moby->position));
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
        vec_add_ab(&hero.pos.x, &hero.pos.x, &v90);
        hero.pos.z = z;
        if (mirror_mode_enabled) {
            hero.move_angle = angle_add(-1.5707964f, ang2);
        } else {
            hero.move_angle = angle_add(1.5707964f, ang2);
        }
        {
        f32 *playerYaw = hero_yaw;
        BoltCrankUpdateCrankPlayer *player = ((u8 *)playerYaw - 0x98);
        StepAngleTowardTarget(playerYaw, player->targetYaw, 0, 0.12566371f);
        pvars->fall_speed = pvars->fall_speed + 0.00392f;
        player->position[2] -= pvars->fall_speed - 2.0f;
        groundHeight = raycast_down_height_front(player->position, 0, 0, 0.5f);
        player->position[2] -= 2.0f;
        if (player->position[2] < groundHeight) {
            player->position[2] = groundHeight;
            *(s32 *)&pvars->fall_speed = 0;
        }
        if (player->moby[0x43] != 0x3F) {
            f32 a = angle_add(0.2617994f, ang2);
            StepAngleTowardTarget(&moby->rotation.z, a, 0, 0.06283186f);
            if (angle_sub(moby->rotation.z, a) > 1.0471976f) {
                moby->rotation.z = angle_sub(moby->rotation.z, 1.0471976f);
            } else if (angle_sub(moby->rotation.z, a) < -1.0471976f) {
                moby->rotation.z = angle_add(moby->rotation.z, 1.0471976f);
            }
        }
        }
        pvars->unk_58 = pvars->unk_58 + angle_between(ang2, ang);
        pvars->progress = pvars->unk_58 / (pvars->unk_70 * 6.2831855f);
        if (1.0f < pvars->progress) {
            pvars->progress = 1.0f;
        }
        if (pvars->progress < 0.0f) {
            pvars->progress = 0.0f;
        }
        zero_qwords(&hero.intended_vel, 0xA0);
        return;
    }
    case 4:
        moby->position.z = moby->position.z - 0.010000001f;
        if (moby->position.z <= pvars->position_z - 0.5f) {
            if (pvars->cuboid_index3 != -1) {
                camera_end_current(0, 4);
            }
            moby->position.z = pvars->position_z - 0.5f;
            moby_set_state(moby, 5, -1);
            pvars->progress = 1.0f;
            if (pvars->unk_30 != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            return;
        }
        break;
    case 5:
        pvars->progress = 1.0f;
        if (pvars->unk_30 != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 1);
        } else {
            moby_set_triggered(moby, 1);
        }
        return;
    case 6:
        pvars->progress = 0.0f;
        if (pvars->unk_30 != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](moby, 0);
        } else {
            moby_set_triggered(moby, 0);
        }
        moby->position.z = pvars->position_z - 0.5f;
        break;
    case 7:
        if (moby->position.z == pvars->position_z - 0.5f) {
            moby_play_sound(0, 0, moby);
        }
        moby->position.z = moby->position.z + 0.010000001f;
        if (pvars->position_z <= moby->position.z) {
            moby->position.z = pvars->position_z;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L04_00313DD0 */

/* localdecomp:start func_L04_00314F58 */
/* Returns the crank's progress (pvar +0x40). */
f32 bolt_crank_progress(struct Moby *crank) {
    return (((BoltCrankProgressVars *)crank->pvar)->unk_40);
}
/* localdecomp:end func_L04_00314F58 */

/* localdecomp:start func_L04_00314F68 */
/*
 * Copies state from another moby's pvars: progress from its +0x60, clamped to at least 0, and the
 * word from its +0x20.
 */
void bolt_crank_copy_progress(struct Moby *moby, struct Moby *source) {
    struct BoltCrankCopyProgressSourcePvars *source_pvars = source->pvar;
    float progress = source_pvars->progress;
    struct ClassL04_00314f68Vars *pvars = moby->pvar;
    if (0.0f <= progress) pvars->progress = progress;
    else pvars->progress = 0.0f;
    pvars->unk_60 = source_pvars->unk_20;
}
/* localdecomp:end func_L04_00314F68 */

/* localdecomp:start func_L04_00314FA0 */
extern void (**class_vtable_get_kind0())(int);

/* Calls the first handler of moby class 6625, the class the bolt crank also calls, with the
   given moby. */
void bolt_crank_call_class_6625(int moby) {
    (*class_vtable_get_kind0(6625, 108))(moby);
}
/* localdecomp:end func_L04_00314FA0 */
