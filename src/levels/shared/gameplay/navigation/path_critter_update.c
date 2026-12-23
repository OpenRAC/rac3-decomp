#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003067B8 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x70];
    s32 path;      /* 0x70 */
    f32 dz;        /* 0x74 */
    f32 speed;     /* 0x78 */
    f32 t;         /* 0x7C */
    vu0_v4 vel;    /* 0x80 */
    s32 flag;      /* 0x90 */
    f32 dt;        /* 0x94 */
    s32 timer;     /* 0x98 */
} PathCritterVars;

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
extern void water_splash_spawn(u8 *);
extern void func_L01_00451E78(void *, s32, f32);

/* Update of a moby that circles a spline path, playing a sound when the hero is near. When hit
   it is knocked away, falls with gravity and is removed; state 3 adds a splash. */
void path_critter_update(u8 *moby) {
    PathCritterVars *pvars = *(PathCritterVars **)(moby + 0x68);
    s32 *path = map_path_table[pvars->path];
    f32 height;
    f32 closing_length;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        if (pvars->path == -1) {
            moby_remove(moby);
            return;
        }
        path_critter_sound_frame = -1500;
        path_critter_hit_count = 0;
        height = vec_distance(path + 4, path + 8);
        closing_length = vec_distance(path + 4, path + path[0] * 4);
        pvars->dt = path_critter_speed * 0.020000001f / height;
        pvars->flag = fabs_asm(height - closing_length) < 1.0f;
        pvars->t = pvars->speed * (f32)path[0];
        *(u8 *)(moby + 0x20) = 1;
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) * path_critter_scale;
        *(u8 *)(moby + 0x30) = 0xFF;
    case 1:
        if (path_critter_sound_frame + 750 < level_frame_count) {
            if (vec_distance_xy(moby + 0x10, hero_position) < 20.0f) {
                if (rand_below(250) == 0) {
                    moby_play_sound(0, 0, moby);
                    path_critter_sound_frame = level_frame_count;
                }
            }
        }
        height = *(f32 *)(moby + 0x18);
        spline_sample(path, pvars->t, pvars->flag, moby + 0x10, moby + 0xF0, 0);
        *(f32 *)(moby + 0xF4) = *(f32 *)(moby + 0xF4) * 0.5f;
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + pvars->dz;
        pvars->t = pvars->t + pvars->dt;
        if ((f32)path[0] < pvars->t) {
            pvars->t = pvars->t - (f32)path[0];
        }
        if (*(u8 *)(moby + 0x60) & 2) {
            if (height < *(f32 *)(moby + 0x18)) {
                if (*(u8 *)(moby + 0x43) != 0) {
                    moby_anim_blend(moby, 0, 0, 10);
                }
            } else if (*(u8 *)(moby + 0x43) != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
        }
        if (damage_queue_get(moby, 0x10000, 0)) {
            pvars->vel.x = path_critter_speed * 0.020000001f * 0.5f;
            vec_rotate_by_matrix(&pvars->vel, &pvars->vel, moby + 0xC0);
            pvars->vel.z = -0.060000002f;
            path_critter_hit_count++;
            if (path_critter_hit_count >= 10 && level_current == 0x11) {
                skill_point_award(20);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            small_blast_spawn(moby, moby + 0x10, -1, 0.5f, 13.0f);
            moby_play_sound(1, 0, moby);
            pvars->timer = 500;
        }
        *(f32 *)(moby + 0x48) = 0.5f;
        vec_add_ba(moby + 0x10, moby + 0x10, &pvars->vel);
        pvars->vel.z = pvars->vel.z - 0.0043200003f;
        pvars->vel.x = pvars->vel.x * 0.976f;
        pvars->vel.y = pvars->vel.y * 0.976f;
        *(f32 *)(moby + 0xF0) = angle_add(-3.1415927f, (*(f32 *)(moby + 0xF0) + 3.1415927f) * 0.94f);
        if (fabs_asm(((f32 (*)(void *, s32, f32, void *))raycast_down_height_front)(moby + 0x10, 0, 0.5f, 0) - *(f32 *)(moby + 0x18)) < 0.5f) {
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
            func_L01_00451E78(moby, 1, 0.0f);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + pvars->vel.z;
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L02_003067B8 */
