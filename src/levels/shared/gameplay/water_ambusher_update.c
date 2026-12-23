#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00307520 */
/* from the NTSC-U draft of func_L02_00307298 (nonmatching/levels/`water_ambusher_update`.c) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } WaterAmbusherVec4;
typedef struct {
    char pad0[0x58]; u8 a58, a59, a5a; char p5b[0x15];
    s32 path, instant, index, timer; f32 rate, base_z, speed; s32 wait;
    f32 start_z; s32 pad94; void *area; s32 short_wait, long_wait;
} WaterAmbusherVars;
typedef struct {
    char p0[0x10]; WaterAmbusherVec4 pos; u8 state; char p21[0xf];
    u8 opacity, p31; u16 p32, flags; char p36[0xd];
    u8 anim; char p44[0x1c]; u8 bits; char p61[7]; WaterAmbusherVars *data;
    char p6c[0x54]; WaterAmbusherVec4 matrix[3]; WaterAmbusherVec4 rotation;
} WaterAmbusherMoby;
typedef struct { s32 count; char pad4[0xc]; WaterAmbusherVec4 points[1]; } WaterAmbusherPath;
typedef struct {
    char p0[0x80]; WaterAmbusherVec4 pos, orientation; char pa0[0x50];
    WaterAmbusherVec4 velocity, extra, step, projected, flat; char p140[0xb0]; s16 locked;
    char p1f2[0x15e]; f32 ground; char p354[0xc]; s32 active;
    char p364[0x2260]; s32 state, p25c8, previous;
    char p25d0[0x15]; u8 lock;
} WaterAmbusherHeroView;
extern WaterAmbusherHeroView hero;
extern WaterAmbusherPath *map_path_table[];
extern f32 water_ambusher_grab_offset;
__asm__(".extern D_L02_001DC4F4, 4");
typedef struct { char p[0x140]; WaterAmbusherVec4 pos140; WaterAmbusherVec4 pos150; } WaterAmbusherCameraView;
extern WaterAmbusherCameraView camera_view;
extern u8 camera_setting[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void moby_remove(void *);
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void water_ambusher_splash_spawn(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);
extern s32 moby_state_entered(void *);
extern void hero_death_done(void);

/* Update of a creature that probably lurks in water: it wanders under its path points, leaps up
   when the hero is at its height, takes hold of him, and drags him under, ending in his death. */
void water_ambusher_update(WaterAmbusherMoby *moby) {
    WaterAmbusherVec4 v0, v1, v2;
    WaterAmbusherVars *pvars = moby->data;
    switch (moby->state) {
    case 0:
        if (pvars->instant) {
            pvars->a58 = 15;
            pvars->a5a = 12;
            moby->state = 2;
            moby->opacity = 255;
            moby->flags |= 1;
            pvars->base_z = moby->pos.z;
            pvars->wait = 25;
        } else {
            if (pvars->path == -1) { moby_remove(moby); break; }
            pvars->index = rand_below(map_path_table[pvars->path]->count);
            pvars->timer = 500;
            if (moby->anim != 1) moby_anim_blend(moby, 1, 0, 8);
            moby->pos.z = map_path_table[pvars->path]->points[0].z - water_ambusher_grab_offset;
            pvars->start_z = moby->pos.z;
            moby->state = 1;
        }
        break;
    case 1:
        *(vu0_q *)&v0 = *(vu0_q *)&map_path_table[pvars->path]->points[pvars->index];
        angle_approach(&moby->rotation.z, fast_atan2(v0.x - moby->pos.x, v0.y - moby->pos.y), &pvars->rate, 0.0012566371588036418f, 0.0012566371588036418f, 0.06283185631036758f, 0);
        vec_set_length(&v1, &moby->matrix[0], 0.06000000238418579f);
        vec_add_ab(&moby->pos, &moby->pos, &v1);
        if (vec_distance(&moby->pos, &v0) < 3.0f || timer_tick(&pvars->timer)) {
            s32 k = rand_below(map_path_table[pvars->path]->count);
            pvars->index = (pvars->index + k) % map_path_table[pvars->path]->count;
            pvars->timer = 500;
        }
        break;
    case 2:
        timer_tick(&pvars->wait);
        if (fabs_asm(hero.ground - pvars->base_z) < 0.8f && hero.previous == 18 && !point_in_cuboid(&hero.pos, (s32)pvars->area, 0)) {
            if (pvars->wait) break;
            moby->rotation.y = -1.5533430576324463f;
            moby->rotation.z = angle_add(camera_view.pos150.z, 1.5707963705062866f);
            mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
            *(vu0_q *)&moby->pos = *(vu0_q *)&hero.pos;
            vec_set_length(&v0, &moby->matrix[2], water_ambusher_grab_offset);
            vec_sub_ab(&moby->pos, &moby->pos, &v0);
            pvars->speed = 0.1600000113248825f;
            moby->flags &= 0xfffe;
            moby_play_sound(1, 0, moby);
            if (moby->anim != 2) moby_anim_blend(moby, 2, 10, 4);
            moby->state = 3;
            *(vu0_q *)&v1 = *(vu0_q *)&hero.pos;
            v1.z = hero.ground;
            water_ambusher_splash_spawn(moby, &v1);
            hero_teleport(&hero.pos, &hero.orientation, 49, 0);
            hero.lock = 1;
            if (!camera_setting[0]) camera_scripted_set(0, &camera_view.pos140, &camera_view.pos150, 0, 0, 0);
        } else if (hero.state != 18 && hero.active) {
            if (pvars->path != -1 && point_in_polygon_xy(&hero.pos, &map_path_table[pvars->path]->points[0], map_path_table[pvars->path]->count)) pvars->wait = (pvars->long_wait * 5 + 2) / 6;
            else pvars->wait = (pvars->short_wait * 5 + 2) / 6;
        }
        break;
    case 3:
        if (moby_state_entered(moby)) moby_play_sound(1, 0, moby);
        qzero(&hero.velocity);
        qzero(&hero.step);
        qzero(&hero.projected);
        qzero(&hero.flat);
        hero.locked = 3;
        hero.lock = 1;
        moby->pos.z += pvars->speed;
        if (level_current != 9) pvars->speed -= 0.004f;
        else pvars->speed -= 0.008f;
        if (pvars->speed < 0.04000000283122063f) {
            vec_set_length(&v0, &moby->matrix[2], water_ambusher_grab_offset);
            angle_approach(&moby->rotation.y, 1.5533430576324463f, &pvars->rate, 0.005026548635214567f, 0.005026548635214567f, 0.5026548504829407f, 0);
            mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
            vec_set_length(&v1, &moby->matrix[2], water_ambusher_grab_offset);
            vec_sub_ba(&v2, &v1, &v0);
            vec_sub_ab(&moby->pos, &moby->pos, &v2);
        }
        if (pvars->speed < 0 && moby->pos.z < hero.ground) {
            *(vu0_q *)&v0 = *(vu0_q *)&hero.pos;
            v0.z = hero.ground;
            water_ambusher_splash_spawn(moby, &v0);
        }
        if (pvars->speed < 0 && moby->pos.z < pvars->base_z) hero_death_done();
        if ((moby->bits & 2) && moby->anim != 1) moby_anim_blend(moby, 1, 0, 8);
        break;
    }
}
/* localdecomp:end func_L02_00307520 */
