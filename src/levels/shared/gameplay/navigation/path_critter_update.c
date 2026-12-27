#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_003067B8 */
#include "vu0.h"


extern s32 *map_path_table[];
extern s32 level_frame_count;
extern f32 path_critter_speed;
__asm__(".extern D_L02_001DC4E4, 4");
extern f32 path_critter_scale;
__asm__(".extern D_L02_001DC4E8, 4");
extern s32 path_critter_hit_count;
__asm__(".extern D_L02_001DC4EC, 4");
extern s32 path_critter_sound_frame;
__asm__(".extern D_L02_001DC4F0, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 hero_position[];

extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void spline_sample(void *, f32, s32, void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void skill_point_award(s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern void water_splash_spawn(struct Moby *);
extern void bolts_drop_level(void *, s32, f32);

/* Update of a moby that circles a spline path, playing a sound when the hero is near. When hit
   it is knocked away, falls with gravity and is removed; state 3 adds a splash. */
void path_critter_update(struct Moby *moby) {
    struct PathCritterVars *pvars = moby->pvar;
    struct PathCritterRecord *path = map_path_table[pvars->path];
    f32 height;
    f32 closing_length;

    switch (moby->state) {
    case 0:
        if (pvars->path == -1) {
            moby_remove(moby);
            return;
        }
        path_critter_sound_frame = -1500;
        path_critter_hit_count = 0;
        height = vec_distance(&path->unk_10, &path->unk_20);
        closing_length = vec_distance(&path->unk_10, (s32 *)path + path->spline * 4);
        pvars->unk_94 = path_critter_speed * 0.020000001f / height;
        pvars->flag = fabs_asm(height - closing_length) < 1.0f;
        pvars->wrap = pvars->unk_78 * (f32)path->spline;
        moby->state = 1;
        moby->scale = moby->scale * path_critter_scale;
        moby->update_dist = 0xFF;
    case 1:
        if (path_critter_sound_frame + 750 < level_frame_count) {
            if (vec_distance_xy(&moby->position, hero_position) < 20.0f) {
                if (rand_below(250) == 0) {
                    moby_play_sound(0, 0, moby);
                    path_critter_sound_frame = level_frame_count;
                }
            }
        }
        height = moby->position.z;
        spline_sample(path, pvars->wrap, pvars->flag, &moby->position, &moby->rotation, 0);
        moby->rotation.y = moby->rotation.y * 0.5f;
        moby->position.z = moby->position.z + pvars->unk_74;
        pvars->wrap = pvars->wrap + pvars->unk_94;
        if ((f32)path->spline < pvars->wrap) {
            pvars->wrap = pvars->wrap - (f32)path->spline;
        }
        if (moby->anim_flags & 2) {
            if (height < moby->position.z) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 10);
                }
            } else if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
        }
        if (damage_queue_get(moby, 0x10000, 0)) {
            pvars->unk_80.x = path_critter_speed * 0.020000001f * 0.5f;
            vec_rotate_by_matrix(&pvars->unk_80, &pvars->unk_80, moby->matrix);
            pvars->unk_80.z = -0.060000002f;
            path_critter_hit_count++;
            if (path_critter_hit_count >= 10 && level_current == 0x11) {
                skill_point_award(20);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            small_blast_spawn(moby, &moby->position, -1, 0.5f, 13.0f);
            moby_play_sound(1, 0, moby);
            pvars->timer = 500;
        }
        moby->anim_speed = 0.5f;
        vec_add_ba(&moby->position, &moby->position, &pvars->unk_80);
        pvars->unk_80.z = pvars->unk_80.z - 0.0043200003f;
        pvars->unk_80.x = pvars->unk_80.x * 0.976f;
        pvars->unk_80.y = pvars->unk_80.y * 0.976f;
        moby->rotation.x = angle_add(-3.1415927f, (moby->rotation.x + 3.1415927f) * 0.94f);
        if (fabs_asm(((f32 (*)(void *, s32, f32, void *))raycast_down_height_front)(&moby->position, 0, 0.5f, 0) - moby->position.z) < 0.5f) {
            pvars->timer = 25;
            moby_set_state(moby, 3, -1);
        }
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            water_splash_spawn(moby);
            bolts_drop_level(moby, 1, 0.0f);
        }
        moby->position.z = moby->position.z + pvars->unk_80.z;
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L02_003067B8 */
