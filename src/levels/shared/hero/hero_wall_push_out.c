#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C4938;
typedef struct {
    V4_004C4938 v0;
    u8 pad10[0xF0 - 0x10];
    V4_004C4938 pos;
    u8 pad100[0x290 - 0x100];
    s32 w290;
    u8 pad294[0x25C0 - 0x294];
    void *p25C0;
    u8 pad25C4[8];
    s32 w25CC;
} HeroWallPush;
typedef struct { u8 pad0[0x18]; s32 w18; s32 w1C; u8 pad20[0x20]; V4_004C4938 v40; } WallPushCollHit;

/* localdecomp:start func_L02_004C4938 */
#include "vu0.h"

extern HeroWallPush hero;
extern WallPushCollHit collision_output;
__asm__(".extern D_L02_001E8040, 16");
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local(f32 *, f32, f32, f32, s32);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_set_up_component(void *dst, void *src, f32 k);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 vec3_dot(void *, void *);

/* While the hero moves, probes ahead at two heights for a steep wall (50 degrees or more) and
   removes the part of his velocity going into it. use_facing probes along his facing instead of
   his velocity. */
void hero_wall_push_out(s32 use_facing)
{
    V4_004C4938 probe_from;
    V4_004C4938 probe_to;
    V4_004C4938 low_from;
    V4_004C4938 low_to;
    f32 probe_height;
    f32 probe_length;
    f32 wall_angle;
    f32 into_wall;
    s32 low_material;

    if (hero_frame_length_xy(&hero.pos) < 0.002f) {
        return;
    }
    probe_height = 0.395f;
    probe_length = 0.5f;
    if ((u32)(hero.w25CC - 0x11) < 2) {
        probe_height = 0.0f;
        probe_length = 0.7f;
    }
    hero_point_local(&probe_from.x, 0.0f, 0.0f, probe_height, 1);
    hero_point_local(&low_from.x, 0.0f, 0.0f, probe_height * 0.3f, 1);
    if (use_facing != 0 || vec_length_xy(&hero.pos) < 0.01f) {
        vec_set_length(&probe_to, &hero.v0, probe_length);
        vec_set_length(&low_to, &hero.v0, probe_length * 1.4f);
    } else {
        hero_set_up_component(&probe_to, &hero.pos, 0.0f);
        vec_set_length(&probe_to, &probe_to, probe_length);
        vec_scale(&low_to, &probe_to, 1.4f);
    }
    vec_add_ba(&probe_to, &probe_to, &probe_from);
    vec_add_ab(&low_to, &low_to, &low_from);
    low_material = -1;
    if (coll_line(&low_from, &low_to, 2, hero.p25C0, 0) != 0 && collision_output.w1C > 0) {
        low_material = collision_hit_material();
    }
    wall_angle = 0.0f;
    if (coll_line(&probe_from, &probe_to, 2, hero.p25C0, 0) != 0 && collision_output.w1C > 0) {
        wall_angle = hero_frame_angle_from_up(&collision_output.v40);
    }
    if (wall_angle >= 0.87266463f || low_material == 8 || low_material == 12) {
        hero.w290 = collision_output.w18;
        hero_set_up_component(&collision_output.v40, &collision_output.v40, 0.0f);
        vec_set_length(&collision_output.v40, &collision_output.v40, 1.0f);
        into_wall = vec3_dot(&collision_output.v40, &hero.pos);
        if (into_wall < 0.0f) {
            vec_scale(&collision_output.v40, &collision_output.v40, -into_wall);
            vec_add_ba(&hero.pos, &hero.pos, &collision_output.v40);
        }
    }
}
/* localdecomp:end func_L02_004C4938 */
