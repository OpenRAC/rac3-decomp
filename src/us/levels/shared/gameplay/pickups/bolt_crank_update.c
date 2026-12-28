#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_00313AE0 */
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void matrix_from_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void zero_qwords_us(void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 approach_float_us(void *, f32, f32);
extern s32 moby_is_class_500_to_540_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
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
extern s32 func_L04_00508950_00313AE0(s32, s32);
extern void camera_class5_set_floats(s32, f32, f32);
extern void moby_saved_value_store(void *, s32, void *, s32, void *);

extern struct Hero hero_us;
extern u8 hero_yaw_us[];
extern u8 help_slots_us[];
extern u8 moby_kill_counts_us[];
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern s32 play_time_ticks_us;
extern u8 mirror_mode_enabled_us;
extern f32 bolt_crank_radius_speed_us;
extern u8 *moby_array_end_marcadia_us;
extern u8 *cuboid_table_us;
extern s32 camera_current_object_marcadia_us[];
extern u8 camera_transform_marcadia_us[];
extern u8 *targetable_moby_list_marcadia_us[];
extern u8 D_L04_002357F0[];
extern CrankLevelState D_L04_00236400;


__asm__(".extern D_L04_001DC590, 4");

/* The bolt crank's update (shared by levels 04, 16, 18, 22 and 29): rac2's matched
 * bolt_crank_update_pal (rac2 src/pal/levels/06_notak/L06_0041DED0-sw.c) is the same code, with rac3's
 * extra states 0, 6 and 7, the hero state at its rac3 offsets and the crank's variables 0x40 further on.
 * Case 3's player-motion step is per-instruction VU0 asm; its hero-position copy goes through a 128-bit
 * local. */
void bolt_crank_update_us(struct Moby *m) {
    struct BoltCrankVars *pv = (m->pvar);

    if (pv == 0) {
        m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        return;
    }
    {
        struct Hero *h = &hero_us;
        if (h->state != 0x37 && m->state == 3) {
            moby_set_state(m, 1, -1);
            if (camera_current_object_marcadia_us[0] != 0) {
                camera_end_current(0, 4);
            }
            return;
        }
    }
    switch (m->state) {
    case 0:
        moby_set_triggered(m, 0);
        if (pv->unk_30 > 0) {
            void (**vt)() = class_vtable_get_kind0(0x19E1, 0x6C);
            pv->unk_30 = -1;
            pv->unk_3E = 8;
            (*vt[0])(m);
            return;
        }
        pv->position_z = m->position.z;
        qzero(&pv->unk_80);
        moby_set_state(m, 1, -1);
        if (pv->progress == 1.0f) {
            m->position.z = pv->position_z - 0.5f;
            moby_set_state(m, 5, -1);
            if (pv->unk_30 != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](m, 1);
            } else {
                moby_set_triggered(m, 1);
            }
            return;
        }
        pv->progress = 0.0f;
        break;
    case 1:
        if (m < moby_array_end_marcadia_us && pv->unk_30 == 0) {
            u16 id = m->uid;
            if (D_L04_00236400.collected[(s16)id] != 0) {
                goto open;
            }
            {
                s32 b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
                if (id & 1) {
                    if ((b >> 4) & 7) {
                        goto open;
                    }
                } else if (b & 7) {
                open:
                    m->position.z = m->position.z - 0.5f;
                    moby_set_state(m, 5, -1);
                    pv->progress = 1.0f;
                    if (pv->unk_30 != 0) {
                        class_vtable_get_kind0(0x19E1, 0x6C)[2](m, 1);
                    } else {
                        moby_set_triggered(m, 1);
                    }
                    return;
                }
            }
        }
        {
            if (vec_distance_xy_us(&m->position, &hero_us.pos.x) < 3.0f && !hero_us.item_slots[0].thrown && !hero_us.body_kind &&
                angle_between_us(hero_us.rot.z, fast_atan2_us(m->position.x - hero_us.pos.x, m->position.y - hero_us.pos.y)) < DEG_TO_RAD(1100.0f) &&
                fabs_asm(hero_us.pos.z - 0.3f - m->position.z) < 0.2f && hero_us.item_slots[0].item == 9 && hero_us.item_slots[0].moby != 0 &&
                pad_pressed_within(0x80, 12, 0, 0) != 0 && pv->counter >= 31 && m->position.z == pv->position_z &&
                pv->progress < 1.0f) {
                s32 ok = 1;
                s32 i;
                struct Moby *o;
                pv->counter = 0;
                bolt_crank_radius_speed_us = 0.0f;
                i = 0;
                o = targetable_moby_list_marcadia_us[0];
                while (o != 0) {
                    if (moby_is_class_500_to_540_us(o) == 0) {
                        if ((o->pclass) == 0 || (((u8 *)o->pclass))[0x46] != 0x16) {
                            if (points_within_radius(&m->position, &o->position, 4.5f) != 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    i++;
                    o = targetable_moby_list_marcadia_us[i];
                }
                if (ok) {
                    func_L04_00508950_00313AE0(0x37, 1);
                    camera_scripted_set(0, camera_transform_marcadia_us, camera_transform_marcadia_us + 0x10, 3, 180, 0);
                    camera_scripted_set_angles(0, cuboid_table_us + (pv->cuboid_index << 7) + 0x70);
                    camera_scripted_set_position(0, cuboid_table_us + (pv->cuboid_index << 7) + 0x30);
                    camera_class5_set_floats(0, pv->unk_68, pv->unk_6C);
                    moby_set_state(m, 3, -1);
                    pv->fall_speed = 0.0f;
                    pv->unk_58 = pv->progress * (pv->unk_70 * 6.2831855f);
                    return;
                }
            } else if (pv->progress < 1.0f) {
                (pv->counter)++;
                approach_float_us(&pv->progress, 0.0f, NTSC_FRAME_TIME);
                if (0.0f < pv->progress) {
                    m->rotation.z = angle_sub_us(m->rotation.z, pv->unk_70 * 6.2831855f / 60.0f);
                }
                m->position.z = m->position.z + 0.00833333377f;
                if (pv->position_z <= m->position.z) {
                    m->position.z = pv->position_z;
                }
            } else if (pv->unk_78 != 0) {
                if (m < moby_array_end_marcadia_us && pv->unk_30 == 0 && pv->cuboid_index2 != -1 &&
                    !(progress_flags_us[m->mission + level_current_us * 16] & 0x80)) {
                    moby_saved_value_store(&pv->progress, 4, m, 2, D_L04_002357F0);
                    progress_flag_set(m->mission);
                    if (pv->cuboid_index2 != -1) {
                        u8 *c = cuboid_table_us + (pv->cuboid_index2 << 7);
                        checkpoint_save(c + 0x30, c + 0x70);
                    }
                }
                m->position.z = m->position.z - 0.00833333377f;
                if (m->position.z <= pv->position_z - 0.5f) {
                    m->position.z = pv->position_z - 0.5f;
                }
            }
            {
            struct HelpSlot *g = help_slots_us;
            if (((BoltCrankUpdateDataView *)g)->unk_8A84 == 0 && vec_distance_squared(&m->position, &hero_us.pos.x) < 9.0f) {
                u32 t = play_time_ticks_us;
                u32 cur = g->unk_22C;
                if (t - cur >= 1081 || cur == 0) {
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
        struct Hero *hero = &hero_us;
        f32 mat[16] __attribute__((aligned(16)));
        vu0_v4 v40, v50, v60, v70, v80, v90, vA0;
        vu0_q vB0;
        f32 ang, ang2, z, d, t, groundHeight;

        *(vu0_q *)&v80 = 0;
        {
            u8 *c = camera_transform_marcadia_us;
            v80.z = ((BoltCrankUpdateData *)c)->unk_18;
        }
        v70 = v80;
        ang = fast_atan2_us(hero->pos.x - m->position.x, hero->pos.y - m->position.y);
        if ((pad_pressed_within(0x80, 7, 0, 0) != 0 && hero->state_timer >= 61) || pv->progress == 1.0f) {
            func_L04_00508950_00313AE0(0, 1);
            if (pv->unk_78 != 0) {
                moby_set_state(m, 1, -1);
            } else if (pv->progress == 1.0f) {
                {
                    struct HelpSlot *g = help_slots_us;
                    if (((BoltCrankUpdateDataView *)g)->unk_8A84 == 0) {
                        ((BoltCrankUpdateDataView *)g)->unk_8A84 = 1;
                    }
                }
                if (m < moby_array_end_marcadia_us && pv->unk_30 == 0) {
                    u16 id;
                    moby_saved_value_store(&pv->progress, 4, m, 2, D_L04_002357F0);
                    moby_set_state(m, 4, -1);
                    id = m->uid;
                    if (id & 1) {
                        u8 *p = &moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
                        if (((*p >> 4) & 7) != 7) {
                            *p += 0x10;
                        }
                    } else {
                        u8 *p = &moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
                        if ((*p & 7) != 7) {
                            *p += 1;
                        }
                    }
                    moby_play_sound_us(0, 0, m);
                    if (pv->cuboid_index2 != -1 && !(progress_flags_us[m->mission + level_current_us * 16] & 0x80)) {
                        moby_saved_value_store(&pv->progress, 4, m, 2, D_L04_002357F0);
                        progress_flag_set(m->mission);
                        if (pv->cuboid_index2 != -1) {
                            u8 *c = cuboid_table_us + (pv->cuboid_index2 << 7);
                            checkpoint_save(c + 0x30, c + 0x70);
                        }
                    }
                } else {
                    moby_set_state(m, 4, -1);
                    moby_play_sound_us(0, 0, m);
                }
            }
            if (pv->cuboid_index3 != -1) {
                camera_end_current(0, 4);
                camera_scripted_set(0, camera_transform_marcadia_us, camera_transform_marcadia_us + 0x10, 2, 180, 0);
                camera_scripted_set_angles(0, cuboid_table_us + (pv->cuboid_index3 << 7) + 0x70);
                camera_scripted_set_position(0, cuboid_table_us + (pv->cuboid_index3 << 7) + 0x30);
                return;
            }
            camera_end_current(0, 4);
            return;
        }
        qzero(&v40);
        v40.x = -hero->stick_x;
        v40.y = -hero->stick_y;
        t = vec_length_xy_us(&v40);
        if (1.0f < t) {
            divide_vector_xyz(&v40, &v40, t);
        }
        matrix_from_angles_us(mat, &v70);
        vec4_transform_us(&v40, &v40, mat);
        v60.x = fast_cos_us(hero->body_moby->rotation.z);
        v60.y = fast_sin_us(hero->body_moby->rotation.z);
        v60.z = 0.0f;
        d = vec3_dot_us(&pv->unk_80, &v40) - pv->crank_speed;
        if (d > 0.00152777787f) {
            d = 0.00152777787f;
        }
        if (d < -0.00152777787f) {
            d = -0.00152777787f;
        }
        pv->unk_80 = v40;
        pv->crank_speed = pv->crank_speed + d;
        if (pv->crank_speed > 0.0616666712f) {
            pv->crank_speed = 0.0616666712f;
        }
        if (pv->crank_speed < 0.0f) {
            pv->crank_speed = 0.0f;
        }
        if (fabs_asm(pv->crank_speed) < 0.000381944468f) {
            pv->crank_speed = 0.0f;
        }
        vec_set_length_us(&v50, &v60, pv->crank_speed);
        if ((hero->anim_flags & 2) && hero->body_moby->cur_seq == 0x3F) {
            hero_anim_set(0x3A, 0, 7.0f);
        }
        if (hero->body_moby->cur_seq != 0x3F) {
            struct Hero *h1 = (u8 *)&hero_us;
            if (h1->anim_changing == 0) {
                if (h1->body_moby->prev_seq == 0x3B && fabs_asm(pv->crank_speed) == 0.0f) {
                    hero_anim_set(0x3A, 0, 14.0f);
                } else {
                    struct Hero *h2 = (u8 *)&hero_us;
                    if (h2->body_moby->prev_seq == 0x3A) {
                        if (pv->crank_speed > 0.0f) {
                            hero_anim_set(0x3B, 0, 14.0f);
                        }
                    } else {
                        struct Hero *h2b = (u8 *)&hero_us;
                        if (h2b->body_moby->prev_seq == 0x3B && pv->crank_speed > 0.0370000042f) {
                            hero_anim_set(0x3C, 0, 14.0f);
                        } else {
                            struct Hero *h3 = (u8 *)&hero_us;
                            if (h3->body_moby->prev_seq == 0x3C && pv->crank_speed < 0.0246666688f) {
                                hero_anim_set(0x3B, 0, 16.0f);
                            }
                        }
                    }
                }
            }
        }
        z = hero_us.pos.z;
        vec_add_ba(&hero_us.pos.x, &hero_us.pos.x, &v50);
        ang2 = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        v50.x = fast_cos_us(ang2) * 1.05f;
        v50.y = fast_sin_us(ang2) * 1.05f;
        *(s32 *)&v50.z = 0;
        {
            vu0_q c, x, y;
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&hero_us.pos));
            __asm__("sqc2 %1, %0" : "=m"(vB0) : "j"(c));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&m->position));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&v50));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(v80) : "j"(x));
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(v80));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(vB0));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&v90) : "j"(c));
        }
        *(s32 *)&v90.z = 0;
        vA0.x = -vec_length_xy_us(&v90);
        game_spring(&vA0, &bolt_crank_radius_speed_us, 0.0f, 0.0149999997f, 0.300000012f, 0.116666675f);
        vec_set_length_us(&v90, &v90, bolt_crank_radius_speed_us);
        vec_add_ab(&hero_us.pos.x, &hero_us.pos.x, &v90);
        hero_us.pos.z = z;
        if (mirror_mode_enabled_us) {
            hero_us.move_angle = angle_add_us(-1.5707964f, ang2);
        } else {
            hero_us.move_angle = angle_add_us(1.5707964f, ang2);
        }
        {
        f32 *playerYaw = (f32 *)hero_yaw_us;
        BoltCrankUpdateCrankPlayer *player = (BoltCrankUpdateCrankPlayer *)((u8 *)playerYaw - 0x98);
        StepAngleTowardTarget(playerYaw, player->targetYaw, 0, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        pv->fall_speed = pv->fall_speed + 0.00272222236f;
        player->position[2] -= pv->fall_speed - 2.0f;
        groundHeight = raycast_down_height_us(player->position, 0, 0, 0.5f);
        player->position[2] -= 2.0f;
        if (player->position[2] < groundHeight) {
            player->position[2] = groundHeight;
            *(s32 *)&pv->fall_speed = 0;
        }
        if (player->moby[0x43] != 0x3F) {
            f32 a = angle_add_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, ang2);
            StepAngleTowardTarget(&m->rotation.z, a, 0, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
            if (angle_sub_us(m->rotation.z, a) > DEG_TO_RAD(60.0f)) {
                m->rotation.z = angle_sub_us(m->rotation.z, DEG_TO_RAD(60.0f));
            } else if (angle_sub_us(m->rotation.z, a) < -DEG_TO_RAD(60.0f)) {
                m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(60.0f));
            }
        }
        }
        pv->unk_58 = pv->unk_58 + angle_between_us(ang2, ang);
        pv->progress = pv->unk_58 / (pv->unk_70 * 6.2831855f);
        if (1.0f < pv->progress) {
            pv->progress = 1.0f;
        }
        if (pv->progress < 0.0f) {
            pv->progress = 0.0f;
        }
        zero_qwords_us(&hero_us.intended_vel, 0xA0);
        return;
    }
    case 4:
        m->position.z = m->position.z - 0.00833333377f;
        if (m->position.z <= pv->position_z - 0.5f) {
            if (pv->cuboid_index3 != -1) {
                camera_end_current(0, 4);
            }
            m->position.z = pv->position_z - 0.5f;
            moby_set_state(m, 5, -1);
            pv->progress = 1.0f;
            if (pv->unk_30 != 0) {
                class_vtable_get_kind0(0x19E1, 0x6C)[2](m, 1);
            } else {
                moby_set_triggered(m, 1);
            }
            return;
        }
        break;
    case 5:
        pv->progress = 1.0f;
        if (pv->unk_30 != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](m, 1);
        } else {
            moby_set_triggered(m, 1);
        }
        return;
    case 6:
        pv->progress = 0.0f;
        if (pv->unk_30 != 0) {
            class_vtable_get_kind0(0x19E1, 0x6C)[2](m, 0);
        } else {
            moby_set_triggered(m, 0);
        }
        m->position.z = pv->position_z - 0.5f;
        break;
    case 7:
        if (m->position.z == pv->position_z - 0.5f) {
            moby_play_sound_us(0, 0, m);
        }
        m->position.z = m->position.z + 0.00833333377f;
        if (pv->position_z <= m->position.z) {
            m->position.z = pv->position_z;
            moby_set_state(m, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L04_00313AE0 */
