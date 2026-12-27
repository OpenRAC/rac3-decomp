#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_00306530 */
#include "vu0.h"


extern s32 *map_path_table_florana_us[];
extern s32 level_frame_count_florana_us;
extern f32 path_critter_speed_us;
__asm__(".extern D_L02_001DC524, 4");
extern f32 path_critter_scale_us;
__asm__(".extern D_L02_001DC528, 4");
extern s32 path_critter_hit_count_us;
__asm__(".extern D_L02_001DC52C, 4");
extern s32 path_critter_sound_frame_us;
__asm__(".extern D_L02_001DC530, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 hero_position_us[];

extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 rand_below_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void spline_sample(void *, f32, s32, void *, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void skill_point_award(s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern void water_splash_spawn_us(struct Moby *);
extern void bolts_drop_level(void *, s32, f32);

/* Update of a moby that circles a spline path, playing a sound when the hero is near. When hit it
   is knocked away, falls with gravity and is removed; state 3 adds a splash. */
void path_critter_update_us(struct Moby *o) {
    struct PathCritterVars *v = o->pvar;
    s32 *path = map_path_table_florana_us[v->path];
    f32 z;
    f32 d;

    switch (o->state) {
    case 0:
        if (v->path == -1) {
            moby_remove_us(o);
            return;
        }
        path_critter_sound_frame_us = -1800;
        path_critter_hit_count_us = 0;
        z = vec_distance_us(path + 4, path + 8);
        d = vec_distance_us(path + 4, path + path[0] * 4);
        v->unk_94 = path_critter_speed_us * 0.016666668f / z;
        v->flag = fabs_asm(z - d) < 1.0f;
        v->wrap = v->unk_78 * (f32)path[0];
        o->state = 1;
        o->scale = o->scale * path_critter_scale_us;
        o->update_dist = 0xFF;
    case 1:
        if (path_critter_sound_frame_us + 900 < level_frame_count_florana_us) {
            if (vec_distance_xy_us(&o->position, hero_position_us) < 20.0f) {
                if (rand_below_us(300) == 0) {
                    moby_play_sound_us(0, 0, o);
                    path_critter_sound_frame_us = level_frame_count_florana_us;
                }
            }
        }
        z = o->position.z;
        spline_sample(path, v->wrap, v->flag, &o->position, &o->rotation, 0);
        o->rotation.y = o->rotation.y * 0.5f;
        o->position.z = o->position.z + v->unk_74;
        v->wrap = v->wrap + v->unk_94;
        if ((f32)path[0] < v->wrap) {
            v->wrap = v->wrap - (f32)path[0];
        }
        if (o->anim_flags & 2) {
            if (z < o->position.z) {
                if (o->cur_seq != 0) {
                    moby_anim_blend_us(o, 0, 0, 10);
                }
            } else if (o->cur_seq != 1) {
                moby_anim_blend_us(o, 1, 0, 10);
            }
        }
        if (damage_queue_get(o, 0x10000, 0)) {
            v->unk_80.x = path_critter_speed_us * 0.016666668f * 0.5f;
            vec_rotate_by_matrix_us(&v->unk_80, &v->unk_80, o->matrix);
            v->unk_80.z = -0.050000004f;
            path_critter_hit_count_us++;
            if (path_critter_hit_count_us >= 10 && level_current_us == 0x11) {
                skill_point_award(20);
            }
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o)) {
            small_blast_spawn_us(o, &o->position, -1, 0.5f, 13.0f);
            moby_play_sound_us(1, 0, o);
            v->timer = 600;
        }
        o->anim_speed = 0.5f;
        vec_add_ba(&o->position, &o->position, &v->unk_80);
        v->unk_80.z = v->unk_80.z - 0.003f;
        v->unk_80.x = v->unk_80.x * 0.98f;
        v->unk_80.y = v->unk_80.y * 0.98f;
        o->rotation.x = angle_add_us(-3.1415927f, (o->rotation.x + 3.1415927f) * 0.95f);
        if (fabs_asm(((f32 (*)(void *, s32, f32, void *))raycast_down_height_us)(&o->position, 0, 0.5f, 0) - o->position.z) < 0.5f) {
            v->timer = 30;
            moby_set_state(o, 3, -1);
        }
        if (timer_tick_us(&v->timer)) {
            moby_remove_us(o);
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            water_splash_spawn_us(o);
            bolts_drop_level(o, 1, 0.0f);
        }
        o->position.z = o->position.z + v->unk_80.z;
        if (timer_tick_us(&v->timer)) {
            moby_remove_us(o);
        }
        break;
    }
}
/* localdecomp:end func_L02_00306530 */
