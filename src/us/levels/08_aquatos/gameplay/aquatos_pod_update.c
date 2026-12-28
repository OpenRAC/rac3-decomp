#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L08_003304D8 */
/* KEPT: forms that the bytes need.
   - Block-scoped hero pointers keep %hi(`hero_us`) in $fp (GCSE copy of the HIGH).
   - `moby_set_triggered` and `hero_move_to_status` take fewer arguments: retail leaves the compare's -1 / 0x66 in place.
   - D_L08_001DCE88 is a small-data array: D_L08_001DCE88[1..3] are symbol+offset loads that gcc counts as two
     instructions (kept out of delay slots), [0] is a $gp load in the jal slot.
   - The "moving" chain in the first block is an else-if chain (more refs, so moving gets $s5).
   - The second block re-tests the seat condition inside its then-arm (retail's doubled bc1f). */
#include "vu0.h"

extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern s32 D_00142C34[];
extern u8 popup_seen_bits_us[];
extern u8 *D_L08_001DF21C_003304D8;
extern vu0_q *level_paths_aquatos_us[];
__asm__(".extern D_L08_001DCE98, 4");
__asm__(".extern D_L08_001DF300, 4");
extern f32 aquatos_path_lift_partner_range_us;
__asm__(".extern D_L08_001DCE88, 16");
extern s32 D_L08_001DCE88[] __attribute__((section(".sdata")));
extern u8 *cuboids_aquatos_us;

extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern void camera_flythrough_reset(s32);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(f32, void *, void *);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 color_modulate(s32, s32);
extern void map_marked_tiles_decode(s32, s32, s32, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(u8 *);
extern void moby_env_transition_apply(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void angle_approach(f32, f32, f32, f32, void *, void *, s32);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_set_triggered(struct Moby *, s32);
extern struct WalkerRecord *moby_get_walker(u8 *);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_change_state_aquatos_us(s32, s32);
extern void hero_move_to(void *, f32, s32);
extern s32 hero_move_to_status(void);

static inline void aquatos_pod_prompt(struct Moby *a0, struct AquatosPathLiftVars *pv) {
    if (pv->prompt_done == 0) {
        struct Hero *hero = &hero_us;
        if (hero->state != 0x66) {
            u8 *pos = &a0->position;
            hero_move_to(pos, angle_add_us(a0->rotation.z, DEG_TO_RAD(90.0f)), 1);
        } else if (hero_move_to_status()) {
            pv->prompt_done = 1;
        }
    } else {
        struct Hero *hero = &hero_us;
        hero->unk_212 = 3;
        hero->land_lockout = 0x1E;
        if (hero->ground_frames == 0) {
            hero_change_state_aquatos_us(0x74, 1);
        }
    }
}

static inline void aquatos_pod_ride(struct Moby *a0, struct AquatosPathLiftVars *pv, s32 hud) {
    struct SoundSlot *snd;
    pv->path_point = 0;
    pv->step = pv->speed * NTSC_FRAME_TIME;
    if (pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE) {
        if (hud) {
            struct Hero *hero = &hero_us;
            hero->unk_212 = 3;
        }
        if (pv->sound == -1 || (snd = (sound_slots_base_us + ((pv->sound) << 7)), snd->owner != a0) || snd->state == 0) {
            pv->sound = moby_play_sound_us(0, 4, a0);
        }
        moby_set_state(a0, 2, -1);
        if (pv->forward_cuboid != -1) {
            pv->target_cuboid = cuboids_aquatos_us + (pv->forward_cuboid << 7);
        } else {
            pv->target_cuboid = 0;
        }
        if (a0->position.z < 425.0f) {
            pv->path_point = *(s32 *)level_paths_aquatos_us[pv->path] - 1;
            moby_set_state(a0, 3, -1);
            if (pv->backward_cuboid != -1) {
                pv->target_cuboid = cuboids_aquatos_us + (pv->backward_cuboid << 7);
            } else {
                pv->target_cuboid = 0;
            }
        }
    } else if (pv->path != 0 && (u16)a0->uid - 0xAD < 2U) {
        if (hud) {
            struct Hero *hero = &hero_us;
            hero->unk_212 = 3;
        }
        if (pv->sound == -1 || (snd = (sound_slots_base_us + ((pv->sound) << 7)), snd->owner != a0) || snd->state == 0) {
            pv->sound = moby_play_sound_us(0, 4, a0);
        }
        moby_set_state(a0, 2, -1);
        if (pv->forward_cuboid != -1) {
            pv->target_cuboid = cuboids_aquatos_us + (pv->forward_cuboid << 7);
        } else {
            pv->target_cuboid = 0;
        }
        if (a0->position.z > 425.0f) {
            pv->path_point = *(s32 *)level_paths_aquatos_us[pv->path] - 1;
            moby_set_state(a0, 3, -1);
            if (pv->backward_cuboid != -1) {
                pv->target_cuboid = cuboids_aquatos_us + (pv->backward_cuboid << 7);
            } else {
                pv->target_cuboid = 0;
            }
        }
    }
}

/*
 * Update of a lift on a path: moves with the hero on it, carries him along and shows a child moby
 * where it starts.
 */
void aquatos_path_lift_update_us(struct Moby *a0) {
    vu0_v4 saved;
    vu0_v4 savedRot;
    vu0_v4 v;
    vu0_v4 v2;
    struct AquatosPathLiftVars *pv;
    struct Hero *hero;
    struct SoundSlot *snd;
    vu0_q *path;
    u8 *t;
    struct WalkerRecord *o;
    u8 *t2;
    struct WalkerRecord *o2;
    s32 moving;
    s32 c;
    s32 a;
    f32 f;

    saved = a0->position;
    pv = a0->pvar;
    savedRot = a0->rotation;
    switch (a0->state) {
    case 0:
        if (pv->flythrough != -1) {
            camera_flythrough_reset(pv->flythrough);
        }
        a0->draw_dist = 0xFF;
        if (hero_us.pos.z < 425.0f && pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE) {
            vu0_q *p0 = level_paths_aquatos_us[pv->path];
            *(vu0_q *)&a0->position = p0[*(s32 *)p0];
        }
        a0->update_dist = 0xFF;
        moby_set_state(a0, 1, -1);
        pv->child = moby_spawn_us(0x1A89, 0x80);
        moby_follow_parent(pv->child, a0);
        pv->child->scale = pv->child->pclass->scale * (a0->scale / a0->pclass->scale);
        *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
        pv->speed = 16.0f;
        pv->target_colour = pv->idle_colour;
        if (a0->mission != 0xFF && (progress_flags_us[a0->mission + level_current_us * 16] & 0x80)) {
            pv->partner_ready = 1;
        }
        break;
    case 1:
        moving = 0;
        {
        struct Hero *hero = &hero_us;
        if (((u8 *)hero->ground_moby) == a0 && (vec_distance_xy_us(&a0->position, &hero->pos) < 0.75f || a0->class_byte != 0) && hero->ground_frames != 0) {
            a0->class_byte = 1;
            pv->target_colour = pv->active_colour;
            if ((pv->partner != -1 && pv->partner_ready == 0) || ((D_00142C34[0] & 0x200000) && pv->partner != -1)) {
                moby_set_triggered(a0, 1);
                t = D_L08_001DF21C_003304D8 + (pv->partner << 8);
                o = moby_get_walker(t);
                if (o == 0) {
                    moving = 1;
                } else {
                AquatosPodUpdateData *gs = popup_seen_bits_us;
                if (gs->unk_94 & 0x200000) {
                    moving = 1;
                } else if (aquatos_path_lift_partner_range_us < vec_distance_xy_us(&a0->position, t + 0x10)) {
                    moving = 1;
                } else if ((((u8 *)o->ground_moby == a0 && o->ground_frames != 0) || (gs->unk_94 & 0x200000)) && o->speed < 0.1f) {
                    moving = 1;
                }
                }
                if (!moving) {
                    aquatos_pod_prompt(a0, pv);
                }
            } else {
                moving = 1;
            }
            if (moving) {
                struct Hero *hero = &hero_us;
                hero->unk_212 = 3;
                hero->land_lockout = 0x1E;
                if (fabs_asm(pv->child->position.z - a0->position.z) > 1.0f) {
                    pv->child->position.z = a0->position.z + 1.0f;
                }
                pv->child->position.z += 0.10000000894069672f;
                a0->state_time++;
                if (hero->ground_frames == 0) {
                    hero_change_state_aquatos_us(0x74, 1);
                }
            }
        }
        }
        if (a0->state_time >= 11) {
        struct Hero *hero = &hero_us;
        if (((u8 *)hero->ground_moby) == a0 && hero->ground_frames != 0) {
            if ((pv->partner != -1 && pv->partner_ready == 0) || ((D_00142C34[0] & 0x200000) && pv->partner != -1)) {
                moby_set_triggered(a0, 1);
                t2 = D_L08_001DF21C_003304D8 + (pv->partner << 8);
                o2 = moby_get_walker(t2);
                if (o2 == 0 || ((u8 *)o2->ground_moby == a0 && o2->ground_frames != 0 && o2->speed < 0.1f)) {
                    if (o2 == 0 || o2->speed < 0.1f) {
                        moving = 1;
                        pv->partner_ready = 1;
                    }
                } else if (aquatos_path_lift_partner_range_us < vec_distance_xy_us(&a0->position, t2 + 0x10)) {
                    moving = 1;
                }
                if (!moving) {
                    aquatos_pod_prompt(a0, pv);
                }
            } else {
                moving = 1;
            }
            if (moving) {
                if (pv->flythrough != -1 && pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE && a0->position.z > 425.0f) {
                    map_marked_tiles_decode(D_L08_001DCE88[0], D_L08_001DCE88[1], D_L08_001DCE88[2], D_L08_001DCE88[3]);
                    camera_flythrough_start(pv->flythrough);
                }
                if (vec_distance_xy_us(&a0->position, &hero_us.pos) < 10.0f) {
                    hero_change_state_aquatos_us(0, 1);
                }
                aquatos_pod_ride(a0, pv, 1);
            }
        }
        }
        {
        struct Hero *hero = &hero_us;
        if (fabs_asm(hero->pos.z - a0->position.z) > 50.0f) {
            aquatos_pod_ride(a0, pv, 0);
        }
        }
        break;
    case 2:
        hero = &hero_us;
        if (((u8 *)hero->ground_moby) == a0) {
            hero->land_lockout = 2;
            hero->unk_212 = 3;
        }
        path = level_paths_aquatos_us[pv->path];
        if (pv->flythrough != -1 && pv->flythrough_done == 0 && camera_flythrough_finished(pv->flythrough)) {
            *(vu0_q *)&a0->position = path[*(s32 *)path - 7];
            pv->path_point = *(s32 *)path - 7;
            hero_teleport(&a0->position, &hero->rot, 0, 1);
            pv->flythrough_done = 1;
        }
        if (pv->path_point >= *(s32 *)path) {
            pv->flythrough_done = 0;
            if (pv->sound != -1 && (snd = (sound_slots_base_us + ((pv->sound) << 7)), snd->owner == a0) && snd->state != 0) {
                sound_stop_us(pv->sound);
            }
            pv->sound = -1;
            moby_set_state(a0, 4, -1);
        } else {
            if (pv->target_cuboid != 0) {
                angle_approach(pv->target_cuboid->angles.z, (DEG_TO_RAD(9.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(10.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME, &a0->rotation.z, pv->turn_speed, 0);
            }
            *(vu0_q *)&pv->child->rotation = *(vu0_q *)&a0->rotation;
            v = *(vu0_v4 *)&path[pv->path_point + 1];
            vec_sub_ba(&v2, &v, &a0->position);
            vec_set_length_us(pv->step, &v2, &v2);
            vec_add_ab(&a0->position, &a0->position, &v2);
            *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
            pv->child->position.z += 1.0f;
            if (vec_distance_xy_us(&a0->position, &v) < 0.5f) {
                pv->path_point++;
            }
            if (pv->path_point >= *(s32 *)path - 6 && pv->step >= 0.05000000447034836f) {
                pv->step -= 0.002222222276031971f;
            }
            moby_env_transition_apply(a0);
        }
        break;
    case 3:
        {
        struct Hero *hero = &hero_us;
        if (((u8 *)hero->ground_moby) == a0) {
            hero->land_lockout = 2;
            hero->unk_212 = 3;
        }
        }
        path = level_paths_aquatos_us[pv->path];
        if (pv->path_point < 0) {
            if (pv->sound != -1 && (snd = (sound_slots_base_us + ((pv->sound) << 7)), snd->owner == a0) && snd->state != 0) {
                sound_stop_us(pv->sound);
            }
            pv->sound = -1;
            moby_set_state(a0, 4, -1);
        } else {
            if (pv->target_cuboid != 0) {
                angle_approach(pv->target_cuboid->angles.z, (DEG_TO_RAD(9.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(10.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME, &a0->rotation.z, pv->turn_speed, 0);
            }
            *(vu0_q *)&pv->child->rotation = *(vu0_q *)&a0->rotation;
            v = *(vu0_v4 *)&path[pv->path_point + 1];
            vec_sub_ba(&v2, &v, &a0->position);
            vec_set_length_us(pv->step, &v2, &v2);
            vec_add_ab(&a0->position, &a0->position, &v2);
            *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
            pv->child->position.z += 1.0f;
            if (vec_distance_xy_us(&a0->position, &v) < 0.5f) {
                pv->path_point--;
            }
            if (pv->path_point < 7 && pv->step >= 0.05000000447034836f) {
                pv->step -= 0.002222222276031971f;
            }
            moby_env_transition_apply(a0);
        }
        break;
    case 4:
        pv->target_colour = pv->idle_colour;
        pv->child->position.z -= 0.10000000894069672f;
        if (++a0->state_time >= 11) {
            if (vec_distance_xy_us(&a0->position, &hero_us.pos) < 10.0f) {
                hero_change_state_aquatos_us(0, 1);
            }
            moby_set_state(a0, 5, -1);
        }
        break;
    case 5:
        if (((u8 *)hero_us.ground_moby) != a0) {
            if (pv->flythrough != -1) {
                camera_flythrough_reset(pv->flythrough);
            }
            a0->class_byte = 0;
            pv->prompt_done = 0;
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    moby_update_bounds_us(pv->child);
    vec_sub_ba(&v, &a0->position, &saved);
    moby_record_motion_us(pv->motion, &v, &savedRot, &a0->rotation);
    if (pv->target_colour == pv->active_colour) {
        pv->colour_blend += 0.03f;
        if (pv->colour_blend > 1.0f) {
            pv->colour_blend = 1.0f;
        }
    } else {
        pv->colour_blend -= 0.03f;
        if (pv->colour_blend < 0.0f) {
            pv->colour_blend = 0.0f;
        }
    }
    c = colour_lerp_us(pv->idle_colour, pv->active_colour, pv->colour_blend);
    if (timer_tick_us(&pv->pulse_timer)) {
        pv->pulse_timer = 60;
    }
    f = fast_sin_us((f32)pv->pulse_timer * 6.2831855f / 60.0f) * 0.5f + 0.5f;
    a = color_modulate(c, 0x80B0B0B0);
    a0->glow_color = colour_lerp_us(a, color_modulate(c, 0x80505050), f);
}
/* localdecomp:end func_L08_003304D8 */
