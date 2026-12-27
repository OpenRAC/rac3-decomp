#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/comet_end_fx.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/effects_types.h"
#include "structs/gameplay_types.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_00396B78 */
#include "vu0.h"
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length_00396B78(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_angle(void);
extern s32 random_next(void);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_ember_smoke(void *, void *, s32, s32, f32);
extern s32 particle_spawn_ranged_ember_smoke(void *, void *, s32, f32, s32);
extern CometSparkKinds D_L01_001DE0C8_00396B78[];

/* The end of the agents' comet: plays sound 0, throws 24 sparks in a ring around the flight
   direction, spawns 24 more effects at pos with speeds rising from 0 to 1.5, and stores the unit
   direction at the start of the comet's pvars. */
void comet_end_fx(struct Moby *comet, s32 unused, void *pos, void *dir) {
    extern void vec_scale_00396B78(void *, void *, f32);
    extern void vec_rotate_axis_00396B78(void *, void *, void *, f32);
    u8 *pvars = comet->pvar;
    vu0_v4 ahead;
    vu0_v4 ring_origin;
    vu0_v4 unit_dir;
    vu0_v4 ring_side;
    CometSparkKinds spark_kinds;
    vu0_v4 spark_dir;
    s32 i;
    f32 angle;

    moby_play_sound(0, 0, comet);
    vec_set_length_00396B78(&ahead, dir, 2.0f);
    vec_add_ab(&ahead, &ahead, pos);
    vec3_cross(&ring_side, pos, &ahead);
    vec_set_length_00396B78(&ring_origin, dir, 0.15f);
    vec_add_ba(&ring_origin, pos, &ring_origin);
    vec_set_length_00396B78(&ring_side, &ring_side, 1.0f);
    vec_scale_00396B78(&unit_dir, dir, 0.0009765625f);
    vec_set_length_00396B78(&unit_dir, &unit_dir, 1.0f);
    spark_kinds = D_L01_001DE0C8_00396B78[0];
    angle = rand_angle();
    for (i = 23; i >= 0; i--) {
        vec_rotate_axis_00396B78(&spark_dir, &ring_side, dir, angle);
        particle_spawn_ember_smoke(&ring_origin, &spark_dir, spark_kinds.v[random_next() % 2], 17, 0.050000004f);
        angle = angle_add(angle, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        particle_spawn_ranged_ember_smoke(pos, &unit_dir, spark_kinds.v[random_next() % 2], t, rand_int(25, 42));
    }
    *(vu0_q *)pvars = *(vu0_q *)&unit_dir;
}
/* localdecomp:end func_L01_00396B78 */

LINKER_REMNANT("asm/levels", func_L01_00396DE8);

/* localdecomp:start func_L01_00396E08 */
typedef struct {
    u8 pad0[0x10];
    Vec4 trail_points;
    u8 pad20[0x40 - 0x20];
    Vec4 facing;
    u8 pad50[0x5C - 0x50];
    s32 timer;
    u8 pad60[0x6C - 0x60];
    s32 disabled;
} AgentCometTrailVars;
typedef struct {
    u8 pad0[0x10];
    Vec4 position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    AgentCometTrailVars *data;
} AgentComet;
extern void trail_l01_ribbon_draw(Vec4 *, Vec4 *, f32, u32, s32, f32, f32);
extern void glow_billboard_draw_00396E08(Vec4 *, u32, f32, s32, s32, s32, f32, f32);
extern void agent_comet_glow_draw_00396E08(Vec4 *, u32, s32, f32, f32, s32, s32, Vec4 *);
/* Draw callback for an agents' comet. In state 1 (flying) it draws the trail ribbon through the
   stored points and a glow at the comet; in state 2 (landed) it counts a timer down and draws
   the fading trail and two glow quads facing along the stored direction. */
void agent_comet_draw_callback(AgentComet *object) {
    AgentCometTrailVars *data = object->data;
    Vec4 position;
    f32 zero;
    switch (object->state) {
    case 1:
        position = object->position;
        trail_l01_ribbon_draw(&position, &data->trail_points, 0.0f, 0x103080, 3, 1.0f, 0.25f);
        glow_billboard_draw_00396E08(&object->position, 0x103080, object->scale * 80.0f, rand_int(79, 111), 11, 2, rand_angle(), -1.0f);
        break;
    case 2:
        data->timer--;
        if (data->timer <= 0) data->timer = 0;
        position = object->position;
        zero = 0.0f;
        trail_l01_ribbon_draw(&position, &data->trail_points, zero, 0x103080, 3, 0.85f, 0.25f);
        if (data->disabled == 0) {
            f32 scale = object->scale;
            f32 factor = 45.0f;
            agent_comet_glow_draw_00396E08(&object->position, 0x103080, data->timer, scale * factor, zero, 11, 2, &data->facing);
            agent_comet_glow_draw_00396E08(&object->position, 0x3F3F3F, data->timer, object->scale * factor * 0.75f, zero, 11, 2, &data->facing);
        }
        break;
    }
}
/* localdecomp:end func_L01_00396E08 */

/* localdecomp:start func_L01_00396FD8 */
/* Fills a textured quad record with its defaults: corners of a 2 by 2 square in the y-z plane,
   texture coordinates covering the whole texture, and the default GS register values. */
void glow_quad_init(struct GlowQuadRecord *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_00396FD8 */

/* localdecomp:start func_L01_00397060 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four corner vectors of a quad by s. */
void glow_quad_scale(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_00397060 */

/* localdecomp:start func_L01_003970C8 */
extern f32 game_camera[];
extern void glow_quad_init_003970C8(u8 *p);
extern void glow_quad_scale_003970C8(f32 *m, f32 s);
extern unsigned long fx_tex0(int tex);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 vec_distance_xy(void *, void *);
extern void matrix_from_angles(f32 *mat, f32 *rot);
extern void vec_set_length_003970C8(f32 *dst, f32 *src, f32 s);
extern void fx_quad_draw_003970C8(GlowQuad *quad, f32 *mat, int a);
/* Draws one textured glow quad at origin, turned to face the camera and optionally rolled.
   offset moves it from origin toward the camera; color is 24-bit and alpha is added as the top
   byte. */
void glow_billboard_draw(Vec3f *origin, u32 color, u32 alpha, int texture, int flags, f32 scale, f32 roll, f32 offset)
{
    GlowQuad quad;
    f32 matrix[16];
    f32 angles[4];
    vu0_v4 toward_camera;
    u32 rgba;
    struct GameCamera *camera;

    glow_quad_init_003970C8((u8 *)&quad);
    quad.tex = fx_tex0(texture);
    camera = game_camera;
    rgba = color + (alpha << 24);
    quad.prim = ((long)flags << 2) | 0x8000000040;
    quad.reg80 = 0xFF9000000260;
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    quad.unk_70 = 0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(camera->unk_140_x - origin->x, camera->unk_140_y - origin->y);
    angles[1] = -fast_atan2(vec_distance_xy(origin, &camera->unk_140_x), camera->unk_140_z - origin->z);
    angles[0] = roll;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(&toward_camera, &camera->unk_140_x, (f32 *)origin);
    vec_set_length_003970C8((f32 *)&toward_camera, (f32 *)&toward_camera, offset);
    matrix[12] = origin->x + toward_camera.x;
    matrix[13] = origin->y + toward_camera.y;
    matrix[14] = origin->z + toward_camera.z;
    matrix[15] = 1.0f;
    glow_quad_scale_003970C8((f32 *)&quad, scale);
    fx_quad_draw_003970C8(&quad, matrix, 0);
}
/* localdecomp:end func_L01_003970C8 */

/* localdecomp:start func_L01_00397278 */
extern void glow_quad_init_00397278(u8 *p);
extern void glow_quad_scale_00397278(f32 *m, f32 s);
extern f32 vec_length_xy(f32 *v);
extern void vec_set_length_00397278(f32 *dst, f32 *src, f32 s);
extern void fx_quad_draw(GlowQuad *quad, f32 *mat, int a);
/* One added quad of the comet's glow, facing along dir. */
void agent_comet_glow_draw(Vec3f *origin, u32 color, u32 alpha, int texture, int flags, f32 *dir, f32 scale, f32 roll)
{
    GlowQuad quad;
    f32 matrix[16];
    f32 angles[4];
    Vec3f ahead;
    u32 rgba;

    glow_quad_init_00397278((u8 *)&quad);
    quad.tex = fx_tex0(texture);
    rgba = color + (alpha << 24);
    quad.prim = ((long)flags << 2) | 0x8000000040;
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    quad.reg80 = 0xFF9000000260;
    quad.unk_70 = 0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(dir[0], dir[1]);
    angles[1] = -fast_atan2(vec_length_xy(dir), dir[2]);
    angles[0] = roll;
    matrix_from_angles(matrix, angles);
    /* 0.025: how far the glow sits ahead along dir */
    vec_set_length_00397278((f32 *)&ahead, dir, 0.025f);
    matrix[12] = origin->x + ahead.x;
    matrix[15] = 1.0f;
    matrix[13] = origin->y + ahead.y;
    matrix[14] = origin->z + ahead.z;
    glow_quad_scale_00397278((f32 *)&quad, scale);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L01_00397278 */

/* localdecomp:start func_L01_003973F8 */
#include "vu0.h"
extern vu0_v4 camera_position;
/* Draws a tapering two-layer ribbon from start through count points: a narrow strip and a wider,
   fainter one of texture 43. Each segment is 0.7 times as wide as the one before, phase and step
   set the texture's u coordinate, and the texture is flipped across the ribbon on half of the
   calls. */
void trail_l01_ribbon_draw(Vec4 *start_,Vec4 *points_,f32 u_offset,u32 color,s32 count,f32 width,f32 u_step)
{
    RibbonVector *start=(RibbonVector *)start_;
    RibbonVector *points=(RibbonVector *)points_;
    extern void fx_quad_setup(void *,s32,s32,s32);
    extern s32 random_next(void);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void vec_scale(f32 *,f32 *,f32);
    extern void vec4_transform(void *,void *,void *);
    extern void fx_quad_draw_003973F8(void *,s32,s32);
    RibbonVector origin;
    RibbonPoly outer,inner;
    RibbonVector basis[4];
    RibbonVector edge,wide_edge;
    s32 i,next;
    s32 bytes;
    f32 u,v,u2,v2;
    origin.q=start->q;
    start=&origin;
    fx_quad_setup(&outer,43,1,128);
    fx_quad_setup(&inner,43,1,128);
    wide_edge.q=edge.q=0;
    width*=0.25f;
    outer.color[0]=outer.color[1]=color;
    inner.color[0]=inner.color[1]=color;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    edge.f[3]=1.0f;
    wide_edge.f[3]=1.0f;
    edge.f[2]=width;
    wide_edge.f[2]=width+width;
    if ((random_next()&1)==0) {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=0.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=1.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=0.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=1.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=0.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=1.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=0.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=1.0f;
    } else {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=1.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=0.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=1.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=0.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=1.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=0.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=1.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=0.0f;
    }
    vec_sub_ba(&basis[0],points,start);
    vec_set_length(&basis[0],&basis[0],1.0f);
    vec_sub_ba(&basis[1],&camera_position,start);
    vec3_cross(&basis[2],&basis[1],&basis[0]);
    i=0;
    bytes=count<<4;
    vec_set_length(&basis[2],&basis[2],1.0f);
    vec3_cross(&basis[1],&basis[0],&basis[2]);
    basis[3].q=start->q;
    outer.pos[0].q=edge.q;
    inner.pos[0].q=wide_edge.q;
    vec_scale(outer.pos[1].f,outer.pos[0].f,-1.0f);
    vec_scale(inner.pos[1].f,inner.pos[0].f,-1.0f);
    vec4_transform(&outer.pos[0],&outer.pos[0],basis);
    vec4_transform(&outer.pos[1],&outer.pos[1],basis);
    vec4_transform(&inner.pos[0],&inner.pos[0],basis);
    vec4_transform(&inner.pos[1],&inner.pos[1],basis);
    while (i<count-1) {
        next=i+1;
        vec_sub_ab(&basis[0],points+i+1,points+i);
        vec_set_length(&basis[0],&basis[0],1.0f);
        vec_sub_ab(&basis[1],&camera_position,points+i);
        vec3_cross(&basis[2],&basis[1],&basis[0]);
        vec_set_length(&basis[2],&basis[2],1.0f);
        vec3_cross(&basis[1],&basis[0],&basis[2]);
        edge.f[2]*=0.7f;
        basis[3].q=points[i].q;
        wide_edge.f[2]=edge.f[2]+edge.f[2];
        outer.pos[2].q=edge.q;
        inner.pos[2].q=wide_edge.q;
        vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
        vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
        vec4_transform(&outer.pos[2],&outer.pos[2],basis);
        vec4_transform(&outer.pos[3],&outer.pos[3],basis);
        vec4_transform(&inner.pos[2],&inner.pos[2],basis);
        vec4_transform(&inner.pos[3],&inner.pos[3],basis);
        u=u_step*(f32)next; v=u+u_step;
        if (u>=1.0f) {u-=1.0f;v-=1.0f;}
                outer.uv[0][0]=u+u_offset;outer.uv[1][0]=u+u_offset;
        outer.uv[2][0]=v+u_offset;outer.uv[3][0]=v+u_offset;
        inner.uv[0][0]=u+u_offset;inner.uv[1][0]=u+u_offset;
        inner.uv[2][0]=v+u_offset;inner.uv[3][0]=v+u_offset;
        fx_quad_draw_003973F8(&outer,0,0);
        fx_quad_draw_003973F8(&inner,0,0);
        if (i!=0) {
            outer.color[0]=outer.color[1]=color|0x7F000000;
            inner.color[0]=inner.color[1]=color|0x3F000000;
        }
        i=next;
        outer.pos[0].q=outer.pos[2].q;
        outer.pos[1].q=outer.pos[3].q;
        inner.pos[0].q=inner.pos[2].q;
        inner.pos[1].q=inner.pos[3].q;
        outer.color[2]=outer.color[3]=color|0x7F000000;
        inner.color[2]=inner.color[3]=color|0x3F000000;
    }
    basis[3].q=((RibbonVector *)(bytes+(s32)points))[-1].q;
    edge.f[2]*=0.7f;
    wide_edge.f[2]=edge.f[2]+edge.f[2];
    inner.pos[2].q=wide_edge.q;
    outer.pos[2].q=edge.q;
    vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
    vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
    vec4_transform(&outer.pos[2],&outer.pos[2],basis);
    vec4_transform(&outer.pos[3],&outer.pos[3],basis);
    vec4_transform(&inner.pos[2],&inner.pos[2],basis);
    vec4_transform(&inner.pos[3],&inner.pos[3],basis);
    u2=u_step*(f32)(i+1);v2=u2+u_step;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    if (u2>=1.0f) {u2-=1.0f;v2-=1.0f;}
    outer.uv[0][0]=u2+u_offset;outer.uv[1][0]=u2+u_offset;
    outer.uv[2][0]=v2+u_offset;outer.uv[3][0]=v2+u_offset;
    inner.uv[0][0]=u2+u_offset;inner.uv[1][0]=u2+u_offset;
    inner.uv[2][0]=v2+u_offset;inner.uv[3][0]=v2+u_offset;
    fx_quad_draw_003973F8(&outer,0,0);
    fx_quad_draw_003973F8(&inner,0,0);
}
/* localdecomp:end func_L01_003973F8 */

/* localdecomp:start func_L01_00397A28 */


extern s32 annihilator_missile_next_trail;
__asm__(".extern D_L01_001DE0D0, 4");
extern u8 item_weapon_rows_00397A28[];
extern struct WeaponRow weapon_table_l01_00397A28[];
extern struct Hero hero_00397A28;
extern u8 hero_aim_dir[];
extern s32 level_custom_gravity;
extern vu0_q coll_hit_point_l01;
extern u8 annihilator_missile_trails[];
extern u8 projectile_moby_list[8];

typedef struct {
    /* 0x000 */ u8 pad_00[0xFC0];
    /* 0xFC0 */ s32 unk_FC0;
} CometEndFxCamera;


/* Spawns an Annihilator missile (class 0x1894) at position and returns it, or 0. Depending on
   the hero's state it is oriented by the owner's matrix, toward end when there is a target, or
   along the camera; takes its speed from the weapon row, marks the target's damage record, and
   starts its sound. If the way from the owner to the start point is blocked it is placed at the
   hit and marked to explode. */
struct Moby *annihilator_missile_spawn(struct Moby *owner, vu0_v4 *position, struct Moby *target, s32 unused, vu0_v4 *end) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_angle(void);
    extern void gravity_direction(void *, void *, s32);
    extern f32 vec3_dot(void *, void *);
    extern struct DamageRecord *moby_damage_record(void *);
    extern s32 coll_line(Vec4 *, s32 *, s32, s32, s32);
    extern void annihilator_missile_tail_point(u8 *, u8 *);
    extern void moby_update_bounds(void *);
    extern void append_unique_moby_index(void *, void *, s32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 destination;
    vu0_v4 normal;
    vu0_v4 projection;
    struct Moby *missile = moby_spawn(0x1894, 0x80);
    MissileSpawnVars *vars;
    vu0_v4 *right;
    vu0_v4 *forward;
    vu0_v4 *direction;
    f32 speed;

    if (missile != 0) {
        missile->update_dist = 0xFF;
        missile->in_view = 1;
        missile->state = 0;
        missile->draw_dist = 0xFF;
        missile->mode_flags |= 0x100;
        vars = missile->pvar;
        if ((u32)annihilator_missile_next_trail >= 9) {
            annihilator_missile_next_trail = 0;
        }
        vars->trail = annihilator_missile_next_trail;
        annihilator_missile_next_trail = (annihilator_missile_next_trail + 1) % 8;
        speed = (weapon_table_l01_00397A28 + item_weapon_rows_00397A28[0x3F])->shot_speed * 0.020000001f;
        *(vu0_q *)&missile->position = *(vu0_q *)position;
        *(vu0_q *)&destination = *(vu0_q *)end;
        if (hero_00397A28.gun_points_up != 0 && hero_00397A28.look_cam_mode != 2) {
            vec_set_length_00396B78(&missile->matrix[0], &owner->matrix[1], -1.0f);
            vec_scale((f32 *)&missile->matrix[1], (f32 *)&owner->matrix[0], -1.0f);
            *(vu0_q *)&missile->matrix[2] = *(vu0_q *)&owner->matrix[2];
        } else if (target != 0) {
            vec_sub_ab(&missile->matrix[0], &destination, &missile->position);
            vec_set_length_00396B78(&missile->matrix[0], &missile->matrix[0], 1.0f);
            vec3_cross(&missile->matrix[1], &missile->matrix[0], &hero_00397A28.body_moby->matrix[2]);
            vec_set_length_00396B78(&missile->matrix[1], &missile->matrix[1], 1.0f);
            vec3_cross(&missile->matrix[2], &missile->matrix[1], &missile->matrix[0]);
        } else {
            u8 *camera = hero_aim_dir;
            *(vu0_q *)&missile->matrix[0] = *(vu0_q *)camera;
            if (((CometEndFxCamera *)camera)->unk_FC0 != 0) {
                aim_bend_to_point(&missile->matrix[0], position, 1.0f, 75.0f, 1.3962634f);
            }
            vec3_cross(&missile->matrix[1], &missile->matrix[0], camera - 0x10);
            vec_set_length_00396B78(&missile->matrix[1], &missile->matrix[1], 1.0f);
            vec3_cross(&missile->matrix[2], &missile->matrix[1], &missile->matrix[0]);
        }
        missile->matrix[0].w = missile->matrix[1].w = missile->matrix[2].w = 0.0f;
        direction = &vars->dir;
        vars->owner = owner;
        vars->unk_20 = rand_range_signed(6.0f, 10.0f);
        vars->speed = speed;
        vars->angle = rand_angle();
        vars->armed = 0;
        vars->frames = 1;
        vars->target = target;
        *(vu0_q *)direction = *(vu0_q *)&missile->matrix[0];
        if (level_custom_gravity != 0) {
            f32 d;
            gravity_direction(&missile->position, &normal, 1);
            d = vec3_dot(&normal, direction);
            vec_scale((f32 *)&projection, (f32 *)&normal, d);
            vec_sub_ab(direction, direction, &projection);
        }
        if (target != 0) {
            struct DamageRecord *target_record = moby_damage_record(target);
            if (target_record != 0) {
                target_record->target_flags |= 0x80;
                if (target_record->no_homing != 0) {
                    vars->armed = 0;
                }
            }
        }
        vars->timer = (s32)(75.0f / speed);
        *(vu0_q *)&normal = *(vu0_q *)&owner->position;
        normal.z = position->z;
        if (coll_line((Vec4 *)&normal, (s32 *)position, 0, (s32)(struct Moby *)hero_00397A28.body_moby, 0)) {
            missile->class_byte = 1;
            *(vu0_q *)&missile->position = coll_hit_point_l01;
        }
        annihilator_missile_tail_point((u8 *)missile, annihilator_missile_trails + (vars->trail << 6));
        moby_update_bounds(missile);
        append_unique_moby_index(missile, projectile_moby_list, 31);
        if ((weapon_table_l01_00397A28 + item_weapon_rows_00397A28[0x3F])->level >= 4) {
            missile->scale *= 4.0f;
        } else {
            missile->scale *= 2.5f;
        }
        vars->sound = projectile_curve_acquire(missile, 0, 1.0f, 1.0f, 1.0f);
    }
    return missile;
}
/* localdecomp:end func_L01_00397A28 */

/* localdecomp:start func_L01_00397E98 */
extern struct CollResult coll_result;
extern struct Moby *hero_moby[];
extern s32 hero_camera_mode[];
extern u8 item_weapon_rows_00397E98[];
extern struct WeaponRow weapon_table_l01[];
extern struct WeaponRow weapon_table_l01_00397E98[];
extern u8 camera_transform[];
extern struct CameraTransform camera_transform_00397E98[];
extern s32 current_view_index;
extern u8 *particle_type_textures_00397E98[];
extern u8 zero_vector[8];
extern u8 hero_position[];
extern void gravity_direction(void *, void *, s32);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 *moby_damage_record_00397E98(void *);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_set_length_00397E98(void *, void *, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern s32 coll_line_00397E98(void *, void *, s32, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void draw_callback_add_00397E98(void *, void *);
extern void annihilator_missile_draw_callback(struct Moby *a0);
extern void annihilator_missile_trail();
extern void damage_queue(void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern u8 *small_missile_spawn(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void debris_spawn(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_sprite_00397E98(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern void raycast_down_height_front(void *, s32, s32, f32);
extern void gravity_up(void *, void *);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *bouncer_bomblet_spawn(u8 *, float *, s32, s32, s32);
extern void annihilator_missile_blast();
extern void RemoveMobyFromIndexList(void *, void *);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern s32 timer_tick_short(void *);

/* Per-frame update of an Annihilator missile: turns it toward its target, moves it, records its
   trail, line-tests the step and, on a hit, explodes it according to the weapon's upgrade level
   (level 4 and up also scatters small missiles and debris). It is removed without a blast when
   it leaves the map or is flagged 3, and when its timer runs out or it is too far from the hero. */
void annihilator_missile_update(struct Moby *missile) {
    MissileVars *vars;
    struct Moby *target;
    vu0_v4 previous_position;
    vu0_v4 up;
    vu0_v4 target_point;
    vu0_v4 velocity;
    vu0_v4 to_aim;
    vu0_v4 to_me;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 rot;
    MissileDamage damage;
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 ground_basis[3];
    vu0_v4 at;
    vu0_v4 bomblet_velocity;
    struct Moby *owner;
    s32 struck_target;
    s32 upgrade_level;
    vu0_v4 *trail_points;
    struct DamageRecord *target_record;
    f32 len_aim, len_me, a, t;
    s32 i;
    s32 j, k;
    struct Particle *p;
    s32 n;
    f32 camera_heading;

    vars = missile->pvar;
    target = vars->moby;
    *(vu0_q *)&previous_position = *(vu0_q *)&missile->position;
    owner = 0;
    gravity_direction(&missile->position, &up, 1);
    blob_shadow_add(missile, 0.75f);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&missile->position, &missile->position);
    }
    if (target != 0) {
        target_record = moby_damage_record_00397E98(target);
        if (target->state == 0xFE) {
            goto lost;
        } else if (target->state == 0xFD) {
            goto lost;
        } else if (target_record != 0 && target_record->health <= 0.0f) {
        lost:
            vars->moby = 0;
            target = 0;
        } else {
            *(vu0_q *)&target_point = *(vu0_q *)&target->position;
            if (target_record != 0) {
                vec_scale((f32 *)&velocity, (f32 *)&target->matrix[2], target_record->aim_height);
                vec_add_ab(&target_point, &target_point, &velocity);
            }
        }
    }
    struck_target = 0;
    if (target != 0 && vars->timer < 0x128 && (s8)target->state >= 0 && vars->armed != 0) {
        velocity.x = vars->target[0];
        velocity.y = vars->target[1];
        velocity.z = vars->target[2];
        velocity.w = 0.0f;
        vec_sub_ba(&to_aim, &target_point, &velocity);
        len_aim = vec_length(&to_aim);
        vec_sub_ba(&to_me, &missile->position, &target_point);
        len_me = vec_length(&to_me);
        if (len_me != 0.0f && len_aim != 0.0f) {
            a = 1.5707964f - fast_asin(vec3_dot(&to_me, &to_aim) / (len_me * len_aim));
            vec3_cross(&axis, &to_aim, &to_me);
            vec3_cross(&side, &to_aim, &axis);
            if (vec3_dot(&to_me, &side) < 0.0f) {
                a = -a;
            }
            t = a;
            a = len_aim / vars->speed;
            a *= fast_sin(t);
            if (100.0f < fabs_asm(a)) {
                a = 0.0f;
            }
            while (1.0f < a) {
                a -= 1.0f;
            }
            while (a < -1.0f) {
                a += 1.0f;
            }
            a = fast_asin(a);
            vec_scale((f32 *)&to_me, (f32 *)&to_me, -1.0f);
            vec_set_length_00397E98(&to_me, &to_me, 1.0f);
            if (1e-05f < fabs_asm(a)) {
                vec_set_length_00397E98(&rot, &axis, 1.0f);
                quaternion_from_axis_angle(&rot, &rot, a);
                quat_rotate_vec(&missile->matrix[0], &to_me, &rot);
                vec3_cross(&missile->matrix[1], &missile->matrix[0], &up);
                vec_set_length_00397E98(&missile->matrix[1], &missile->matrix[1], 1.0f);
                vec3_cross(&missile->matrix[2], &missile->matrix[1], &missile->matrix[0]);
                *(vu0_q *)&vars->dir = *(vu0_q *)&missile->matrix[0];
            }
            if (vec_distance(&target_point, &missile->position) <= vars->speed
                && coll_line_00397E98(&missile->position, &target_point, 0x12, hero_moby[0], 0) == 0) {
                *(vu0_q *)&coll_result.pos = *(vu0_q *)&target_point;
                coll_result.surface = -1;
                struck_target = 1;
                coll_result.moby = target;
            }
        }
    } else if (level_custom_gravity == 0 || hero_camera_mode[0] <= 0) {
        projectile_curve_update(vars->sound, &vars->dir, 0);
        *(vu0_q *)&missile->matrix[0] = *(vu0_q *)&vars->dir;
        vec3_cross(&missile->matrix[1], &missile->matrix[0], &up);
        vec_set_length_00397E98(&missile->matrix[1], &missile->matrix[1], 1.0f);
        vec3_cross(&missile->matrix[2], &missile->matrix[1], &missile->matrix[0]);
    }
    if (target != 0) {
        vars->target[0] = target_point.x;
        vars->target[1] = target_point.y;
        vars->target[2] = target_point.z;
    }
    missile->matrix[0].w = missile->matrix[1].w = missile->matrix[2].w = 0.0f;
    vec_scale((f32 *)&velocity, (f32 *)&missile->matrix[0], vars->speed);
    vec_add_ab(&missile->position, &missile->position, &velocity);
    if (target != 0 && target->oclass == 0xCEA) {
        vec_sub_ba(&to_aim, &target_point, &missile->position);
        if (vec3_dot(&to_aim, &missile->matrix[0]) < 0.0f) {
            vars->moby = 0;
            target = 0;
            struck_target = 0;
        }
    }
    if (missile->position.x < 2.0f || 1021.0f < missile->position.x
        || missile->position.y < 2.0f || 1021.0f < missile->position.y
        || missile->position.z < 2.0f || 1021.0f < missile->position.z
        || missile->class_byte == 3) {
        goto kill;
    }
    annihilator_missile_tail_point((u8 *)missile, (u8 *)&to_aim);
    trail_points = (vu0_v4 *)(annihilator_missile_trails + vars->trail * 64);
    {
        s32 j;
        for (j = 3; j > 0; j--) {
            *(vu0_q *)&trail_points[j] = *(vu0_q *)&trail_points[j - 1];
        }
    }
    *(vu0_q *)&trail_points[0] = *(vu0_q *)&to_aim;
    if (++vars->frames > 3) {
        draw_callback_add_00397E98(annihilator_missile_draw_callback, missile);
    }
    annihilator_missile_trail(missile, &previous_position);
    *(vu0_q *)&to_me = *(vu0_q *)&missile->position;
    vec_scale((f32 *)&axis, (f32 *)&up, -0.25f);
    vec_add_ab(&axis, &missile->position, &axis);
    if (coll_line_00397E98(&to_me, &axis, 2, 0, 0) != 0) {
        vec_scale((f32 *)&to_me, (f32 *)&up, 0.25f);
        vec_add_ab(&missile->position, &coll_result.pos, &to_me);
    }
    damage.flags = 0x1130000;
    *(vu0_q *)&damage.vel = *(vu0_q *)&velocity;
    damage.moby = missile;
    damage.damage = (weapon_table_l01_00397E98 + item_weapon_rows_00397E98[0x3F])->damage;
    damage.unk_20 = 1;
    vec_set_length_00397E98(&damage.vel, &damage.vel, 1.5f);
    damage.vel.w = 5627.925f;
    damage.unk_18 = 3;
    damage.unk_19 = 1;
    damage.oclass = missile->oclass;
    upgrade_level = (weapon_table_l01_00397E98 + item_weapon_rows_00397E98[0x3F])->level;
    if (struck_target == 0) {
        if (coll_line_00397E98(&previous_position, &missile->position, 0, hero_moby[0], &damage) == 0) {
            goto no_hit;
        }
    } else if (target != 0) {
        damage_queue(target, &damage);
    }
    if (coll_result.moby != 0) {
        if (coll_result.moby != hero_moby[0] && coll_result.moby != (struct Moby *)vars->owner) {
            owner = missile;
            missile->class_byte = 2;
            *(vu0_q *)&missile->position = *(vu0_q *)&coll_result.pos;
        }
    } else if (coll_result.surface > 0) {
        missile->class_byte = 1;
        *(vu0_q *)&missile->position = *(vu0_q *)&coll_result.pos;
    }
    if (upgrade_level >= 4) {
        vec_set_length_00397E98(&rot, &coll_result.normal, 1.0f);
        vec_add_ab(&side, &coll_result.pos, &rot);
        explosion_spawn(&side, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                          level_custom_gravity == 0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        camera_heading = fast_atan2((camera_transform_00397E98 + current_view_index)->pos - missile->position.x,
                                (camera_transform_00397E98 + current_view_index)->y - missile->position.y);
        for (j = 6; j >= 0; j--) {
            f32 a, r, s, u;
            struct WeaponRow *w;
            a = angle_add(camera_heading, rand_range_signed(0.0f, 1.3962634f));
            v150.x = fast_cos(a) * rand_range(0.1f, 0.2f);
            v150.y = fast_sin(a) * rand_range(0.1f, 0.2f);
            v150.z = 0.0f;
            v150.z = rand_range(-0.5f, 8.0f) * 0.020000001f;
            side.x += rand_range(-0.4f, 0.4f);
            side.y += rand_range(-0.4f, 0.4f);
            side.z += rand_range(-0.4f, 0.4f);
            r = rand_range(1.0f, 3.0f);
            s = rand_range(15.0f, 20.0f);
            u = rand_range(0.7f, 0.9f);
            w = weapon_table_l01_00397E98 + item_weapon_rows_00397E98[0x3F];
            small_missile_spawn(&side, &v150, 0x32, 0x64, 1, 0, 0x12C, r, s, u, w->damage * 0.2f, missile, 1, 0);
        }
        for (j = 0; j < 2; j++) {
            f32 r, s;
            r = rand_range(0.08726646f, 0.5235988f);
            s = rand_angle();
            dir_from_angles(&v150, rand_range(8.0f, 15.0f) * 0.020000001f, s, r);
            debris_spawn(&missile->position, &v150, rand_int(0x53, 0x6C), 2, 1, 0x80404040, 0, 1, 0x32, 0x78, 2.5f, 14.6f);
        }
        for (k = 14; k >= 0; k--) {
            f32 a, u, z;
            s32 n, life;
            n = (s32)rand_range_signed(2.0f, 6.0f);
            v150.x = missile->position.x + rand_range(-0.2f, 0.2f);
            v150.y = missile->position.y + rand_range(-0.2f, 0.2f);
            v150.z = missile->position.z + rand_range(-0.2f, 0.2f);
            z = rand_range(0.175f, 0.35f);
            u = rand_range(7.0f, 10.0f);
            a = angle_add(camera_heading, rand_range_signed(0.0f, 1.3962634f));
            u *= 0.020000001f;
            v160.x = fast_cos(a) * u;
            v160.y = fast_sin(a) * u;
            v160.z = 0.0f;
            v160.z = rand_range(0.0f, 12.0f) * 0.020000001f;
            life = rand_int(0x5A, 0x96);
            p = particle_spawn_sprite_00397E98(&v150, &v160, (life * 5 + 2) / 6, 0x273538, n, 0x7F, 0x7F, z * 210000.0f, z * 210000.0f, 0.00584f, 1);
            if (p != 0) {
                p->texture = particle_type_textures_00397E98[97][rand_below(3) + 10];
                p->blend = 0x44;
            }
        }
    }
no_hit:
    /* Byte 0xBC: 1 hit the world, 2 hit a moby, 3 remove without a blast. */
    if (missile->class_byte != 0) {
        if ((weapon_table_l01_00397E98 + item_weapon_rows_00397E98[0x3F])->level >= 4) {
            moby_play_sound(1, 0, missile);
        } else {
            moby_play_sound(0, 0, missile);
        }
        gravity_direction(&missile->position, &v150, 1);
        n = 1;
        if (coll_result.moby != 0 && coll_result.surface <= 0) {
            vec_sub_ab(&v160, &camera_position, &missile->position);
            vec_set_length_00397E98(&v160, &v160, 1.0f);
        } else {
            vec_set_length_00397E98(&v160, &coll_result.normal, 1.0f);
            if (0.1f <= fabs_asm(vec3_dot(&v160, &v150))) {
                n = 0;
            }
        }
        if (n != 0) {
            raycast_down_height_front(&missile->position, 0, 0, 0.5f);
        }
        gravity_up(&missile->position, &ground_basis[2]);
        side.y = side.x = ground_basis[2].z;
        side.z = -(ground_basis[2].x + ground_basis[2].y);
        vec_set_length_00397E98(&ground_basis[0], &side, 1.0f);
        vec3_cross(&ground_basis[1], &ground_basis[0], &ground_basis[2]);
        ground_basis[0].w = ground_basis[1].w = ground_basis[2].w = 0.0f;
        if (upgrade_level == 0) {
            explosion_spawn(&missile->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.6f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else if (upgrade_level == 1) {
            explosion_spawn(&missile->position, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform, &missile->position);
            vec_set_length_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_burst(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
            for (i = 0; i < 4; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle();
                s = rand_range(0.87266463f, 1.5707964f);
                dir_from_angles(&bomblet_velocity, rand_range(4.0f, 9.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                vec_rotate_by_matrix(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = (struct Moby *)bouncer_bomblet_spawn((u8 *)&missile->position, (f32 *)&bomblet_velocity, i, 0, 1);
                if (q != 0) {
                    q->parent = missile->parent;
                }
            }
        } else if (upgrade_level == 2) {
            explosion_spawn(&missile->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform, &missile->position);
            vec_set_length_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_burst(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle();
                s = rand_range(0.87266463f, 1.5707964f);
                dir_from_angles(&bomblet_velocity, rand_range(4.0f, 9.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                vec_rotate_by_matrix(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = (struct Moby *)bouncer_bomblet_spawn((u8 *)&missile->position, (f32 *)&bomblet_velocity, i, 0, 1);
                if (q != 0) {
                    q->parent = missile->parent;
                }
            }
        } else if (upgrade_level == 3) {
            explosion_spawn(&missile->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform, &missile->position);
            vec_set_length_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector, 0.0f, 1);
            particle_spawn_burst(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle();
                s = rand_range(0.6981317f, 1.3089969f);
                dir_from_angles(&bomblet_velocity, rand_range(4.0f, 12.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                vec_rotate_by_matrix(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = (struct Moby *)bouncer_bomblet_spawn((u8 *)&missile->position, (f32 *)&bomblet_velocity, i, 1, 1);
                if (q != 0) {
                    q->parent = missile->parent;
                }
            }
        }
            annihilator_missile_blast(missile, &v150, owner);
kill:
            RemoveMobyFromIndexList(missile, projectile_moby_list);
            projectile_curve_release(vars->sound);
            moby_remove(missile);
    } else if (timer_tick_short(&vars->timer) != 0 || 75.0f < vec_distance_xy(&missile->position, hero_position)) {
        RemoveMobyFromIndexList(missile, projectile_moby_list);
        projectile_curve_release(vars->sound);
        moby_remove(missile);
    }
}
/* localdecomp:end func_L01_00397E98 */

/* localdecomp:start func_L01_00399A40 */
/* Flags an Annihilator missile (byte 0xBC = 3) so that its next update removes it without a
   blast. */
void annihilator_missile_discard(struct Moby *missile) {
    missile->class_byte = 3;
}
/* localdecomp:end func_L01_00399A40 */

/* localdecomp:start func_L01_00399A50 */


extern u8 annihilator_weapon_row[];
extern u8 ball_touched_mobys[];
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The blast of an Annihilator missile: collects the mobys within 0.75 units of it and deals them
   the weapon row's damage. */
void annihilator_missile_blast(struct Moby *missile, s32 unused, s32 owner) {
    vu0_q push;
    vu0_q position;
    f32 damage;
    s32 hit_count;

    ((void (*)(void *, f32))vec_scale)(&push, -3.0f);
    damage = (weapon_table_l01 + annihilator_weapon_row[0])->damage_more[0];
    hit_count = ball_damage(&missile->position, 16, missile, 0, 0.75f);
    position = *(vu0_q *)&missile->position;
    blast_damage_apply(missile, &position, ball_touched_mobys, hit_count, owner, 0x1110000, 3, 1, -1, damage, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_00399A50 */

/* localdecomp:start func_L01_00399B18 */
extern struct ParticleTypeTextures particle_type_textures;
extern f32 hero_gravity_down[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 step_length;
} AnnihilatorMissileTrailVarsView;

/* Lays the Annihilator missile's exhaust trail: spawns an ember every 0.15 units between the
   previous position and the current one, tinted blue on upgraded weapons. */
void annihilator_missile_trail(struct Moby *missile, vu0_q *previous_position) {
    extern void vec_set_length_00399B18(Vec4 *, Vec4 *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 random_next(void);
    extern struct LightningBoltHitParticle *particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 origin, velocity, point, step;
    s32 count, upgrade_level, i;
    s32 life, texture, mode;
    u32 color;
    f32 speed;
    f32 drift_speed;
    u8 *particle;
    u32 blue;
    f32 step_length;
    origin = *(vu0_v4 *)previous_position;
    step_length = ((AnnihilatorMissileTrailVarsView *)missile->pvar)->step_length;
    point = origin;
    count = (s32)(step_length / 0.15f);
    vec_sub_ab(&step, (u8 *)missile+0x10, &origin);
    vec_set_length_00399B18((Vec4 *)&step, (Vec4 *)&step, step_length / count);
    upgrade_level = weapon_table_l01[annihilator_weapon_row[0]].level;
    for (i=0; i<count; i++) {
        mode = (s32)rand_range_signed(1.0f,3.0f);
        drift_speed = rand_range(0.2f,1.0f);
        vec_scale((f32 *)&velocity,hero_gravity_down,-(drift_speed*0.020000001f));
        life = rand_int(30,55);
        speed = rand_range(200.0f,1000.0f);
        if (random_next() & 2) {
            texture=64;
            color=0;
            speed+=speed;
        } else {
            blue = 0x104080;
            texture=80;
            color=0x7F7F7F;
            if (upgrade_level) color=blue;
        }
        particle=particle_spawn_ember(&point,&velocity,(life*5+2)/6,texture,color,mode,31500.002f,speed,1.0f,0.0f,0.0f);
        vec_add_ab(&point,&point,&step);
        if (particle) {
            particle[2]=*particle_type_textures.id;
            particle[3]=texture==80?0x48:0x44;
        }
    }
}
/* localdecomp:end func_L01_00399B18 */

/* localdecomp:start func_L01_00399D78 */

/* Writes to tail the point 0.4 units behind the missile along its own x axis (its tail). */
void annihilator_missile_tail_point(u8 *missile, u8 *tail) {
    vu0_q offset = 0;
    f32 *f = (f32 *)&offset;
    f[0] = -0.4f;
    f[3] = 1.0f;
    vec_rotate_by_matrix(&offset, &offset, missile + 0xC0);
    vec_add_ba(tail, &offset, missile + 0x10);
}
/* localdecomp:end func_L01_00399D78 */

/* localdecomp:start func_L01_00399DE8 */
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback for a live Annihilator missile: draws a glow at its tail and an arc glow along
   its stored trail points. */
void annihilator_missile_draw_callback(struct Moby *missile) {
    u8 tail[16];
    struct AnnihilatorMissileDrawCallbackVars *vars;
    if (missile != 0 && missile->state != 254 && missile->state != 253) {
        vars = missile->pvar;
        if (vars != 0) {
            annihilator_missile_tail_point(missile, tail);
            fx_glow_random_roll(tail, 0x103080, 0);
            fx_arc_glow(tail, annihilator_missile_trails + vars->unk_2C * 64, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_00399DE8 */

/* localdecomp:start func_L01_00399E80 */
#include "vu0.h"
/*
 * Four jagged lightning strands (rac2's lightning_strands_update, rac2
 * src/levels/shared/L00_004096B0-g8.c): when a strand's timer runs out it gets a new cubic curve
 * from the object to a jittered point (its period scaled by (n * 5 + 2) / 6, as
 * `lightning_bolt_bent_update`'s timer), otherwise its points drift a little; strands 1-3 then
 * copy strand 0's middle points with jitter. Copies: every quadword copy goes through a plain-C
 * helper, as the twin has qcopy at each of them (the same helper as qcopy_00383E48 in
 * src/boot_elf/text/383E48.c). loop.c needs it: the helper's destination is a variable that
 * `&points[g][i]` is computed into in two steps (row offset, then + the array's address), so
 * record_giv cannot prove that giv replaceable and final_giv_value emits its final value after the
 * i loop.
 */
extern s16 lightning_strand_timers[4];
extern s16 D_L01_001E2048[4];
extern s16 lightning_strand_periods[4];
extern vu0_v4 lightning_strand_points_00399E80[][10];
extern f32 lightning_strand_step_length;
__asm__(".extern D_L01_001DE0E8, 4");
extern f32 lightning_strand_jitter;
__asm__(".extern D_L01_001DE0EC, 4");
extern void vec_cubic(void *, void *, void *, void *, void *, f32);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00399E80(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Gives each of the four strands of a lightning bolt a new random curve when its timer runs out.
   */
void lightning_bolt_strands_update(struct Moby *bolt) {
    /* declared in the function, as `lightning_bolt_bent_update` and `trail_l01_ribbon_draw` declare it: later
     * blocks of this file declare `vec_set_length` with their own vector types */
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 point, tangent, curve_point, segments[10];
    struct LightningBoltVars *vars = bolt->pvar;
    s32 strand, i, j, l, n;

    for (strand = 0; strand < 4; strand++) {
        if (timer_tick_short(&lightning_strand_timers[strand])) {
            D_L01_001E2048[strand] = 0;
            lightning_strand_timers[strand] = (lightning_strand_periods[strand] * 5 + 2) / 6;
            qcopy_00399E80(&point, &vars->unk_30);
            point.x += rand_range(-0.5f, 0.5f);
            point.y += rand_range(-0.5f, 0.5f);
            point.z += rand_range(-0.5f, 0.5f);
            vec_sub_ba(&tangent, &point, &bolt->position);
            vec_set_length(&tangent, &tangent, lightning_strand_step_length);
            vec_add_ab(&tangent, &point, &tangent);
            for (i = 0; i < 10; i++) {
                f32 t = i * 0.1f;
                if (i == 9)
                    t = 1.0f;
                vec_cubic(&curve_point, &bolt->position, &point, &vars->unk_40, &tangent, t);
                qcopy_00399E80(&lightning_strand_points_00399E80[strand][i], &curve_point);
            }
        } else {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&segments[j], &lightning_strand_points_00399E80[strand][j], &lightning_strand_points_00399E80[strand][j - 1]);
                segments[j].x += rand_range_signed(0.0f, 0.05f);
                segments[j].y += rand_range_signed(0.0f, 0.05f);
                segments[j].z += rand_range_signed(0.0f, 0.05f);
            }
            qcopy_00399E80(&lightning_strand_points_00399E80[strand][0], &bolt->position);
            for (j = 1; j < 10; j++)
                vec_add_ab(&lightning_strand_points_00399E80[strand][j], &lightning_strand_points_00399E80[strand][j - 1], &segments[j]);
        }
        for (l = 2; l < 9; l++) {
            qcopy_00399E80(&point, &lightning_strand_points_00399E80[0][l]);
            point.x += rand_range_signed(0.0f, lightning_strand_jitter);
            point.y += rand_range_signed(0.0f, lightning_strand_jitter);
            point.z += rand_range_signed(0.0f, lightning_strand_jitter);
            qcopy_00399E80(&lightning_strand_points_00399E80[1][l], &point);
        }
        for (n = 2; n < 9; n++) {
            qcopy_00399E80(&point, &lightning_strand_points_00399E80[0][n]);
            point.x += rand_range_signed(0.0f, lightning_strand_jitter);
            point.y += rand_range_signed(0.0f, lightning_strand_jitter);
            point.z += rand_range_signed(0.0f, lightning_strand_jitter);
            qcopy_00399E80(&lightning_strand_points_00399E80[2][n], &point);
        }
        for (i = 2; i < 9; i++) {
            qcopy_00399E80(&point, &lightning_strand_points_00399E80[0][i]);
            point.x += rand_range_signed(0.0f, lightning_strand_jitter);
            point.y += rand_range_signed(0.0f, lightning_strand_jitter);
            point.z += rand_range_signed(0.0f, lightning_strand_jitter);
            qcopy_00399E80(&lightning_strand_points_00399E80[3][i], &point);
        }
    }
}
/* localdecomp:end func_L01_00399E80 */

/* localdecomp:start func_L01_0039A320 */
#include "vu0.h"
extern struct Hero hero_0039A320;
extern f32 lightning_bolt_control_drop;
extern s32 lightning_bolt_duration;
__asm__(".extern D_L01_001DE0E4, 4");
__asm__(".extern D_L01_001DE0E0, 4");
extern u8 lightning_bolt_weapon_row[];
extern vu0_v4 coll_hit_point_l01_0039A320;
extern BoltTextureView particle_type_textures_0039A320;
/* Update of a lightning bolt that starts at its parent's point 0 and bends to a target (pvars
   +0x30). State 0 line-tests the shot, queues damage, bursts effects where it hits and adds a
   light; state 1 spawns particles, updates the strands and queues the glow draw until the timer
   ends. It is removed outside the 2..1021 map box. */
void lightning_bolt_bent_update(struct Moby *bolt)
{
    extern void moby_point_position(void *,s32,void *);
    extern void gravity_direction(void *,void *,s32);
    extern void vec_set_length(void *,void *,f32);
    extern f32 fast_atan2(f32,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern s32 coll_line(Vec4 *,s32 *,s32,s32,s32);
    extern void lightning_bolt_hit_effects(void *,s32,s32);
    extern f32 vec_length(void *);
    extern s32 light_add_floats(void *,f32,f32,f32,f32,f32);
    extern s32 timer_tick(void *);
    extern void light_remove(s32);
    extern void moby_remove(void *);
    extern struct Particle *particle_spawn_flame(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern void lightning_bolt_strands_update(struct Moby *);
    extern void lightning_bolt_draw_callback(struct Moby *);
    extern void draw_callback_add(void *,void *);
    BoltScratch scratch;
    struct LightningBoltVars *vars=bolt->pvar;
    f32 bend_angle;
    moby_point_position((void *)bolt->parent,0,&scratch.initial);
    bolt->position=scratch.initial;
    scratch.starting=scratch.initial;
    gravity_direction(&bolt->position,&scratch.direction,1);
    scratch.previous=bolt->position;
    vec_sub_ba(&scratch.axis,&vars->unk_30,&bolt->position);
    vec_set_length((void *)&scratch.axis,(void *)&scratch.axis,1.0f);
    bend_angle=fast_atan2(vars->unk_30.x-hero_0039A320.body_moby->position.x,
                       vars->unk_30.y-hero_0039A320.body_moby->position.y);
    if(bend_angle<1.5707964f) bend_angle=rand_range(0.0f,-0.7853982f);
    else bend_angle=rand_range(0.0f,0.7853982f);
    *(vu0_q *)&vars->unk_40=*(vu0_q *)&bolt->position;
    vars->unk_40.z-=lightning_bolt_control_drop;
    vec_sub_ba(&vars->unk_40,&vars->unk_40,&bolt->position);
    vec_rotate_axis(&vars->unk_40,&vars->unk_40,(void *)&scratch.axis,bend_angle);
    vec_add_ab(&vars->unk_40,&bolt->position,&vars->unk_40);
    switch(bolt->state) {
    case 0: {
        scratch.query.owner=bolt;
        scratch.query.flags=0x410000;
        scratch.query.enabled=1;
        scratch.query.damage=((BoltWeaponStats *)((s32)weapon_table_l01+lightning_bolt_weapon_row[0]*sizeof(struct WeaponRow)))->damage*0.5f;
        vec_sub_ba(&scratch.query.push,&vars->unk_30,&bolt->position);
        vec_set_length((void *)&scratch.query.push,(void *)&scratch.query.push,0.7f);
        scratch.query.push.w=5627.9248046875f;
        scratch.query.class_id=(u16)bolt->oclass;
        scratch.query.active=1;
        scratch.query.kind=1;
        if(coll_line(&bolt->position,(s32 *)&vars->unk_30,0,(s32)(u8 *)hero_0039A320.body_moby,(s32)&scratch.query)) {
            struct Moby *hit;
            scratch.temporary=coll_hit_point_l01_0039A320;
            hit=(struct Moby *)*(u8 **)((u8 *)&coll_hit_point_l01_0039A320-8);
            if(hit==0) lightning_bolt_hit_effects(&scratch.temporary,15,0);
            else if(hit->collision!=0) lightning_bolt_hit_effects(&scratch.temporary,10,0);
            bolt->state=1;
            vars->timer=(lightning_bolt_duration*5+2)/6;
        } else {
            bolt->state=1;
            vars->timer=(lightning_bolt_duration*5+2)/6;
        }
        vec_sub_ba(&scratch.temporary,&vars->unk_30,&bolt->position);
        vec_set_length((void *)&scratch.temporary,(void *)&scratch.temporary,vec_length(&scratch.temporary)*0.5f);
        vec_add_ba(&scratch.temporary,&bolt->position,&scratch.temporary);
        vars->light_slot=light_add_floats(&scratch.temporary,10.0f,0.0f,0.1f,0.1f,1.0f);
        break;
    }
    case 1: {
        s32 i;
        if(timer_tick(&vars->timer)) {
            vars->unk_0C=0;
            if(vars->light_slot!=-1) light_remove(vars->light_slot);
            moby_remove(bolt);
            return;
        }
        for(i=9;i>=0;i--) {
            f32 size=rand_range(0.15f,0.25f)*210000.0f;
            u8 *p=particle_spawn_flame(&bolt->position,zero_vector,2,0x804020,2,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_0039A320.first[0];
            p=particle_spawn_flame(&bolt->position,zero_vector,2,0x804020,-1,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_0039A320.second[0];
        }
        if(vars->timer>=6) lightning_bolt_strands_update(bolt);
        draw_callback_add(lightning_bolt_draw_callback,bolt);
        break;
    }
    }
    if(bolt->position.x<2.0f || bolt->position.x>1021.0f ||
       bolt->position.y<2.0f || bolt->position.y>1021.0f ||
       bolt->position.z<2.0f || bolt->position.z>1021.0f) moby_remove(bolt);
}
/* localdecomp:end func_L01_0039A320 */

/* localdecomp:start func_L01_0039A860 */
extern u8 lightning_strand_points[];
/* Draw callback of the lightning bolt: draws its strands as glowing ribbons. The flag at pvars
   +0x1C selects the three-strand look, whose brightness follows the timer while under 4;
   otherwise four strands are drawn. */
void lightning_bolt_draw_callback(struct Moby *bolt) {
    extern void lightning_strand_draw(u8 *, s32, s32, f32, f32, f32, s32, u32, u32);
    struct LightningBoltDrawCallbackVars *vars = (struct LightningBoltDrawCallbackVars *)bolt->pvar;
    if (vars->unk_1C) {
        if (vars->unk_10 < 4) {
            lightning_strand_draw(lightning_strand_points, vars->unk_10 * 7, vars->unk_10 * 7, 0.06f, 0.11f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
            lightning_strand_draw(lightning_strand_points + 0xA0, vars->unk_10 * 3, vars->unk_10 * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            lightning_strand_draw(lightning_strand_points + 0x140, vars->unk_10 * 3, vars->unk_10 * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        } else {
            lightning_strand_draw(lightning_strand_points, 70, 70, 0.06f, 0.11f, 0.15f, 10, 0x7F7F7F, 0xFF8040);
            lightning_strand_draw(lightning_strand_points + 0xA0, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            lightning_strand_draw(lightning_strand_points + 0x140, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        }
    } else {
        lightning_strand_draw(lightning_strand_points, 50, 50, 0.07f, 0.15f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
        lightning_strand_draw(lightning_strand_points + 0xA0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        lightning_strand_draw(lightning_strand_points + 0x140, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        lightning_strand_draw(lightning_strand_points + 0x1E0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
    }
}
/* localdecomp:end func_L01_0039A860 */

/* localdecomp:start func_L01_0039AB60 */
extern BoltHitTextureView particle_type_textures_0039AB60[1];
/* Effects where a lightning bolt hits: 20 rounds of a dark smoke puff and a spark thrown roughly
   toward the camera. */
void lightning_bolt_hit_effects(f32 *origin) {
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern struct LightningBoltHitParticle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern struct LightningBoltHitParticle *particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 to_camera, velocity, position;
    f32 camera_heading, lifetime, speed, pitch, yaw;
    s32 i, size;
    s32 alpha = 0x7F;
    s32 color;
    s32 flags = 0x44;
    struct LightningBoltHitParticle *particle;
    struct LightningBoltHitParticleData *particle_data;
    vec_sub_ab(&to_camera, &camera_position, origin);
    camera_heading = fast_atan2(to_camera.x, to_camera.y);
    for (i = 0; i < 20; i++) {
        color = (alpha << 24) | 0xFF8040;
        vec_scale((f32 *)&velocity, hero_gravity_down, -(rand_range(0.2f, 3.0f) * 0.020000001415610313f));
        size = rand_range_signed(1.0f, 2.0f);
        lifetime = rand_range(0.3f, 0.75f) * 210000.0f;
        position.x = origin[0] + rand_range_signed(0.0f, 0.2f);
        position.y = origin[1] + rand_range_signed(0.0f, 0.2f);
        position.z = origin[2] + rand_range_signed(0.0f, 0.2f);
        particle = particle_spawn_smoke(&position, 0.0f, 1.0f, 1.01f, lifetime, size, &velocity, 0x7F202020, 0);
        if (particle != 0) {
            particle->unk_0A = 75;
            particle_data = particle->unk_20;
            particle->flags = flags;
            particle->flags2 = flags;
            particle_data->unk_1C = 4.0f;
            particle_data->unk_04 = 3;
            particle_data->unk_0A = 0x30;
            particle_data->unk_0B = (u8)particle->unk_0A;
        }
        speed = rand_range(1.0f, 2.0f);
        pitch = rand_range(0.0f, 1.39626336f);
        yaw = rand_range_signed(0.0f, 1.39626336f);
        yaw = angle_add(camera_heading, yaw);
        dir_from_angles(&velocity, speed * 0.020000001415610313f, yaw, pitch);
        position.x = origin[0] + rand_range_signed(0.0f, 0.1f);
        position.y = origin[1] + rand_range_signed(0.0f, 0.1f);
        position.z = origin[2] + rand_range_signed(0.0f, 0.1f);
        lifetime = rand_range(0.1f, 0.3f) * 210000.0f;
        particle = particle_spawn_ember(&position, &velocity, 25, alpha, color, size, lifetime, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) particle->unk_02 = particle_type_textures_0039AB60[0].unk_184[6];
    }
}
/* localdecomp:end func_L01_0039AB60 */

/* localdecomp:start func_L01_0039AEB8 */

extern void vec_scale_0039AEB8(void *, void *, f32);
extern void fx_quad_draw_0039AEB8(void *, void *, s32);
extern long fx_tex0_0039AEB8(s32);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws one strand through point_count points as two camera-facing ribbons: a narrow one with
   texture 0xE and a wider one with texture 0x10, each segment of the second lengthened at both
   ends by the factor stretch. inner_alpha and outer_alpha are their alphas, inner_width and
   outer_width their half widths; the end vertices use the colors without alpha, so the ends fade
   out. */
void lightning_strand_draw(u8 *points_data, s32 inner_alpha, s32 outer_alpha, f32 inner_width, f32 outer_width, f32 stretch, s32 point_count, u32 inner_color, u32 outer_color) {
    ScoutbotZapView inner_quad;
    ScoutbotZapView outer_quad;
    vu0_v4 side;
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 c;
    vu0_v4 s;
    vu0_v4 *points = points_data;
    s32 inner_rgba;
    s32 outer_rgba;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    inner_quad.tex0 = fx_tex0_0039AEB8(0xE);
    inner_rgba = inner_color | (inner_alpha << 24);
    inner_quad.unk_88 = 0x8000000048L;
    inner_quad.unk_80 = 0xFF9000000260L;
    inner_quad.unk_70 = 0;
    inner_quad.col[0] = inner_quad.col[1] = inner_quad.col[2] = inner_quad.col[3] = inner_rgba;
    outer_quad.tex0 = fx_tex0_0039AEB8(0x10);
    outer_quad.unk_88 = inner_quad.unk_88;
    outer_quad.unk_80 = inner_quad.unk_80;
    outer_quad.unk_70 = inner_quad.unk_70;
    outer_rgba = outer_color | (outer_alpha << 24);
    outer_quad.col[0] = outer_quad.col[1] = outer_quad.col[2] = outer_quad.col[3] = outer_rgba;
    outer_quad.uv[0] = 0.0f;
    outer_quad.uv[1] = 0.0f;
    outer_quad.uv[2] = 0.0f;
    outer_quad.uv[3] = 1.0f;
    outer_quad.uv[4] = 1.0f;
    outer_quad.uv[5] = 0.0f;
    outer_quad.uv[6] = 1.0f;
    outer_quad.uv[7] = 1.0f;
    inner_quad.uv[0] = 0.0f;
    inner_quad.uv[1] = 0.0f;
    inner_quad.uv[2] = 0.0f;
    inner_quad.uv[3] = 1.0f;
    inner_quad.uv[4] = 1.0f;
    inner_quad.uv[5] = 0.0f;
    inner_quad.uv[6] = 1.0f;
    inner_quad.uv[7] = 1.0f;

    vec_sub_ab(&a, &points[0], &camera_position);
    vec_sub_ab(&b, &points[1], &points[0]);
    vec3_cross(&side, &b, &a);
    m0 = vec_length(&side);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    vec_scale_0039AEB8(&side, &side, inner_width * m0);
    vec_add_ba(&inner_quad.m[0], &points[0], &side);
    vec_sub_ab(&inner_quad.m[1], &points[0], &side);

    for (i = 1; i < point_count - 1; i++) {
        vec_sub_ab(&a, &points[i], &camera_position);
        vec_sub_ab(&b, &points[i + 1], &points[i]);
        vec3_cross(&side, &b, &a);
        m1 = vec_length(&side);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        vec_scale_0039AEB8(&side, &side, inner_width * m1);
        vec_add_ba(&inner_quad.m[2], &points[i], &side);
        vec_sub_ab(&inner_quad.m[3], &points[i], &side);
        if (i == 1) {
            inner_quad.col[0] = inner_quad.col[1] = inner_color;
        } else if (i == point_count - 2) {
            inner_quad.col[2] = inner_quad.col[3] = inner_color;
        } else if (i == 2) {
            inner_quad.col[0] = inner_quad.col[1] = inner_rgba;
        }
        fx_quad_draw_0039AEB8(&inner_quad, 0, 0);
        inner_quad.m[0] = inner_quad.m[2];
        inner_quad.m[1] = inner_quad.m[3];
    }

    for (i = 0; i < point_count - 1; i++) {
        vec_sub_ab(&t, &points[i], &camera_position);
        vec_sub_ab(&u, &points[i + 1], &camera_position);
        l0 = vec_length(&t);
        l1 = vec_length(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                vec_scale_0039AEB8(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                vec_scale_0039AEB8(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &camera_position, &t);
        vec_add_ab(&w, &camera_position, &u);
        vec_sub_ba(&b, &w, &v);
        vec_scale_0039AEB8(&s, &b, stretch);
        vec_sub_ab(&v, &v, &s);
        vec_add_ab(&w, &w, &s);
        vec_sub_ab(&c, &camera_position, &v);
        vec3_cross(&side, &c, &b);
        len = vec_length(&side);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        vec_scale_0039AEB8(&r, &side, outer_width * len);
        vec_add_ba(&outer_quad.m[0], &v, &r);
        vec_sub_ab(&outer_quad.m[1], &v, &r);
        vec_add_ba(&outer_quad.m[2], &w, &r);
        vec_sub_ab(&outer_quad.m[3], &w, &r);
        if (i == 0) {
            outer_quad.col[0] = outer_quad.col[1] = outer_color;
        } else if (i == point_count - 2) {
            outer_quad.col[2] = outer_quad.col[3] = outer_color;
        } else if (i == 1) {
            outer_quad.col[0] = outer_quad.col[1] = outer_rgba;
        }
        fx_quad_draw_0039AEB8(&outer_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0039AEB8 */

/* localdecomp:start func_L01_0039B478 */
#include "vu0.h"
extern u8 nitro_weapon_row[];
extern s32 acid_cloud_flash_alpha;
extern f32 acid_cloud_flash_size;
extern s32 acid_arc_point_count;
extern s32 acid_arc_count_0039B478;
__asm__(".extern D_L01_001DE0F0_0039B478, 4");
__asm__(".extern D_L01_001DE0F4, 4");
extern u32 acid_cloud_arc_color;
extern f32 acid_cloud_radius;
/* Spawns a Nitro Launcher acid cloud (class 0x1898) at pos with its basis facing the camera, and
   returns it or 0. The weapon's upgrade level sets the number of arcs, points per arc, color and
   radius. */
AcidCloud *nitro_acid_cloud_spawn(vu0_q *pos, s32 owner, s32 arg2) {
    extern AcidCloud *moby_spawn_0039B478(s32, s32);
    extern void vec_set_length_0039B478(void *, void *, f32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern s32 rand_int(s32, s32);
    vu0_v4 to_camera, up;
    AcidCloud *obj = moby_spawn_0039B478(6296, 128);
    struct NitroAcidCloudRecord *vars;
    s32 upgrade_level;
    u8 *weapon_row;
    f32 zero;
    if (obj) {
        vars = obj->vars;
        obj->alpha = 255;
        obj->flags = 255;
        obj->state = 0;
        vars->owner = owner;
        vars->unk_08 = arg2;
        *(vu0_q *)&obj->position = *pos;
        obj->position.w = 1.0f;
        vec_sub_ab(&to_camera, &camera_position, &obj->position);
        vec_set_length_0039B478((Vec4 *)&to_camera, (Vec4 *)&to_camera, 1.0f);
        gravity_direction(&obj->position, &up, 1);
        *(vu0_q *)&obj->c0 = *(vu0_q *)&to_camera;
        vec3_cross(&obj->d0, &obj->c0, &up);
        vec_set_length_0039B478((Vec4 *)&obj->d0, (Vec4 *)&obj->d0, 1.0f);
        vec3_cross(&obj->e0, &obj->d0, &obj->c0);
        zero = 0.0f;
        obj->e0.w = zero;
        obj->d0.w = zero;
        obj->c0.w = zero;
        vars->unk_00 = 25;
        acid_cloud_flash_alpha = 96;
        acid_cloud_flash_size = 0.005f;
        weapon_row = (u8 *)(weapon_table_l01 + nitro_weapon_row[0]);
        upgrade_level = weapon_row[1];
        if (upgrade_level == 1) {
            acid_arc_count_0039B478 = 8;
            acid_arc_point_count = 8;
            acid_cloud_arc_color = (rand_int(180, 255) << 16) | 0x80000000;
            acid_cloud_radius = 3.5f;
        } else if (upgrade_level == 2) {
            acid_arc_count_0039B478 = 12;
            acid_arc_point_count = 12;
            acid_cloud_arc_color = rand_int(200, 255) | 0x800A4000;
            acid_cloud_radius = 3.75f;
        } else if (upgrade_level >= 3) {
            acid_arc_count_0039B478 = 16;
            acid_arc_point_count = 16;
            acid_cloud_arc_color = 0x800000FF;
            acid_cloud_radius = 4.0f;
        }
    }
    return obj;
}
/* localdecomp:end func_L01_0039B478 */

/* localdecomp:start func_L01_0039B6B8 */
#include "vu0.h"
extern s32 acid_arc_count;
__asm__(".extern D_L01_001DE0F0, 4");
extern struct Hero hero;
extern struct ItemWeaponRows item_weapon_rows;
extern struct WeaponRow weapon_table_l01_0039B6B8;
extern AcidArcOwnerView acid_arcs_0039B6B8;
extern u8 acid_arcs[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 pad_28[0xC];
    /* 0x34 */ u16 unk_34;
} CometEndFxHits;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} CometEndFxHit;


/* Update of a Nitro Launcher acid cloud. While its timer runs, from upgrade level 2 it arcs to
   and damages nearby enemies, throws an arc to a random point on its radius, and moves the arcs;
   when the timer ends it frees the arc slots and removes itself. */
void nitro_acid_cloud_update(struct Moby *cloud)
{
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *,void *);
    extern s32 timer_tick(s32 *);
    extern s32 ball_damage(void *,s32,void *,s32,f32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void gravity_up(void *,void *);
    extern void vec_set_length(Vec4 *,Vec4 *,f32);
    extern void nitro_acid_arc_add(u8 *,void *,s32);
    extern void damage_info_fill(void *,void *,s32,f32,void *);
    extern void damage_queue(void *,void *);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *,f32,f32,f32);
    extern s32 coll_line(Vec4 *,s32 *,s32,s32,s32);
    extern void nitro_acid_arcs_update(u8 *);
    extern void nitro_acid_cloud_draw_callback(u8 *);
    extern void draw_callback_add(void (*)(u8 *),struct Moby *);
    extern void moby_remove(void *);
    struct { vu0_q pos,offset,delta; AcidDamageRecord hit; } work;
    u8 *vars=cloud->pvar;
    s32 hit_count;
    u8 **hits;
    f32 yaw,pitch;
    s32 expired;
    s32 arc_count;
    if(hero_ground_carry_check()) vec_copy_unless_flag((u8 *)cloud+0x10,(u8 *)cloud+0x10);
    expired=timer_tick((s32 *)vars);
    arc_count=acid_arc_count;
    if (!expired) {
        hit_count=ball_damage((u8 *)cloud+0x10,1,cloud,0,acid_cloud_radius);
        if(hit_count && (&weapon_table_l01_0039B6B8)[item_weapon_rows.weapon_table_index].level>=2) {
            if(hit_count>0) {
            s32 remaining=hit_count;
            hits=(u8 **)ball_touched_mobys;
            do {
                struct InfectoSmallBlobTargetRecord *target_record=(struct InfectoSmallBlobTargetRecord *)moby_damage_record(*hits);
                if(target_record && (((CometEndFxHits *)(*hits))->unk_34&0x4000) && *hits!=(u8 *)hero.body_moby
                   && *hits && ((CometEndFxHits *)(*hits))->unk_24 && (((CometEndFxHits *)(*hits))->unk_24)[0x46]==5) {
                    gravity_up((u8 *)cloud+0x10,&work.offset);
                    vec_set_length((Vec4 *)&work.offset,(Vec4 *)&work.offset,target_record->scale);
                    vec_add_ba(&work.pos,*hits+0x10,&work.offset);
                    nitro_acid_arc_add((u8 *)cloud,&work.pos,4);
                    vec_sub_ba(&work.delta,*hits+0x10,(u8 *)cloud+0x10);
                    vec_set_length((Vec4 *)&work.delta,(Vec4 *)&work.delta,1.5f);
                    vec_set_length((Vec4 *)((u8 *)&work.hit),(Vec4 *)((u8 *)&work.hit),2.0f);
                    { struct WeaponRow *w=&(&weapon_table_l01_0039B6B8)[item_weapon_rows.weapon_table_index]; damage_info_fill(((u8 *)&work.hit),cloud,0x110000,w->damage*0.001f,&work.delta); }
                    *(vu0_q *)((u8 *)&work.hit)=work.delta;
                    *(s32 *)&(&work.hit)->rest[16]=1;
                    ((CometEndFxHit *)&work.hit)->unk_0C=5627.9248046875f;
                    ((u8 *)&work.hit)[0x18]=5;
                    ((u8 *)&work.hit)[0x19]=3;
                    *(u16 *)&(&work.hit)->rest[10]=((struct NitroAcidCloudHits *)*hits)->oclass;
                    damage_queue(*hits,((u8 *)&work.hit));
                }
            } while(--remaining,hits++,remaining!=0);
            }
        }
        yaw=rand_angle();
        pitch=rand_angle();
        dir_from_angles(&work.pos,acid_cloud_radius,yaw,pitch);
        vec_add_ab(&work.pos,&work.pos,(u8 *)cloud+0x10);
        if(coll_line((Vec4 *)((u8 *)cloud+0x10),(s32 *)&work.pos,0,(s32)cloud,0)) work.pos=coll_hit_point_l01;
        nitro_acid_arc_add((u8 *)cloud,&work.pos,4);
        nitro_acid_arcs_update((u8 *)cloud);
        draw_callback_add(nitro_acid_cloud_draw_callback,cloud);
    } else {
        
        s32 i;
        for(i=0;i<arc_count;i++) (&acid_arcs_0039B6B8)[i].owner=0;
        moby_remove(cloud);
    }
}
/* localdecomp:end func_L01_0039B6B8 */

/* localdecomp:start func_L01_0039B9F0 */
__asm__(".extern D_L01_001DE0F0, 4");
/* Draw callback of an acid cloud: draws its arcs, a glow at the tip of each arc that has reached
   full length, and a central flash that grows and fades each frame. */
void nitro_acid_cloud_draw_callback(u8 *cloud) {
    extern void nitro_acid_arc_draw(u8 *, u8 *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    s32 upgrade_level = weapon_table_l01[nitro_weapon_row[0]].level;
    u32 color = 0x3F7F0000;
    u32 halo_color = 0x103F0000;
    s32 i;
    u8 *arc;
    struct NitroAcidCloudDrawCallbackTip *tip;
    f32 size;
    f32 rotation;
    u32 fade;
    u32 fade2;
    u32 alpha2;
    u32 alpha;
    if (upgrade_level == 2) {
        color = 0x3F204080;
        halo_color = 0x10102040;
    } else if (upgrade_level >= 3) {
        color = 0x3F00007F;
        halo_color = 0x1000003F;
    }
    for (i = 0; i < acid_arc_count; ++i) {
        arc = acid_arcs + i * 0xB0;
        tip = (struct NitroAcidCloudDrawCallbackTip *)(arc + 0x30);
        if (tip->unk_6C == cloud) {
            nitro_acid_arc_draw(cloud, arc);
            if (tip->unk_70 == 0) {
                size = rand_range(0.125f, 0.25f) * 5.0f;
                rotation = rand_angle();
                fx_billboard(tip, 0x39, color, 1, size, 1.25f, rotation);
                size = rand_range(0.0625f, 0.125f) * 5.0f;
                rotation = rand_angle();
                fx_billboard(tip, 0x39, 0x5F7F7F7F, 1, size, 1.24f, rotation);
                size = rand_range(0.15f, 0.35f) * 5.0f;
                fx_billboard(tip, 0xB, halo_color, 1, size, 1.23f, 0.0f);
            }
        }
    }
    alpha2 = (acid_cloud_flash_alpha + 20) << 24;
    alpha = acid_cloud_flash_alpha << 24;
    fade = alpha | 0xFF0032;
    fade2 = alpha2 | 0xFF0032;
    if (upgrade_level != 1) {
        if (upgrade_level == 2) {
            fade2 = alpha2 | 0x204080;
            fade = alpha | 0x204080;
        } else if (upgrade_level == 3) {
            fade2 = alpha2 | 0x1040FF;
            fade = alpha | 0x1040FF;
        }
    }
    fx_billboard(cloud + 0x10, 0x1A, fade2, 1, acid_cloud_flash_size, 0.5f, 0.0f);
    fx_billboard(cloud + 0x10, 0x3D, fade, 1, acid_cloud_flash_size, 0.5f, 0.0f);
    fx_billboard(cloud + 0x10, 0x3D, fade, 1, acid_cloud_flash_size * 1.5f, 0.5f, 0.0f);
    acid_cloud_flash_size += 0.3f;
    acid_cloud_flash_alpha -= 6;
    if (acid_cloud_flash_alpha < 0) acid_cloud_flash_alpha = 0;
}
/* localdecomp:end func_L01_0039B9F0 */

/* localdecomp:start func_L01_0039BD08 */
#include "vu0.h"
typedef struct {
    vu0_v4 start, end, from, to;
    u8 pad40[0x58];
    s32 level;
} AcidArcDrawView;
extern s32 acid_arc_point_count_0039BD08;
__asm__(".extern D_L01_001DE0F4_0039BD08, 4");
/* Draws one acid arc: samples a cubic curve between its two ends, jitters each point by 0.075,
   and draws a ribbon through them, brighter while the arc's release timer is 8 or more. */
void nitro_acid_arc_draw(u8 *owner, AcidArcDrawView *arc) {
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length_0039BD08(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void arc_ribbon_draw(u8 *, s32, void *, s32);
    vu0_v4 points[acid_arc_point_count_0039BD08 + 1];
    vu0_v4 from_control, to_control, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < acid_arc_point_count_0039BD08; i++) {
        t = (f32)i / (acid_arc_point_count_0039BD08 - 1);
        from_control = arc->start;
        to_control = arc->end;
        vec_add_ba(&from_control, &from_control, &arc->from);
        vec_add_ba(&to_control, &to_control, &arc->to);
        vec_cubic(&points[i], &arc->from, &arc->to, &from_control, &to_control, t);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length_0039BD08(&jitter, &jitter, 0.075f);
        vec_add_ba(&points[i], &points[i], &jitter);
    }
    if (arc->level >= 8) {
        arc_ribbon_draw(owner, rand_int(64, 128), points, acid_arc_point_count_0039BD08 + 1);
    } else {
        arc_ribbon_draw(owner, rand_int(0, 64), points, acid_arc_point_count_0039BD08 + 1);
    }
}
/* localdecomp:end func_L01_0039BD08 */

/* localdecomp:start func_L01_0039BEF8 */
#include "vu0.h"
__asm__(".extern D_L01_001DE0F0, 4");


/* Takes the first free arc slot for owner: the arc runs from the owner to a point near end,
   spins with random angles and speeds, and lasts life frames plus a 17-frame release. */
void nitro_acid_arc_add(struct Moby *owner, vu0_q *end, s32 life) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    s32 i;
    struct NitroAcidArcRecord *arc;
    for (i = 0; i < acid_arc_count; ++i) {
        arc = acid_arcs + i * 0xB0;
        if ((u8 *)arc->owner == 0) {
            arc->owner = owner;
            *(vu0_q *)&arc->unk_20 = *(vu0_q *)&owner->position;
            *(vu0_q *)&arc->unk_40 = *end;
            arc->unk_20.x += rand_range(-0.1f, 0.1f);
            arc->unk_20.y += rand_range(-0.1f, 0.1f);
            arc->unk_20.z += rand_range(-0.1f, 0.1f);
            arc->unk_50 = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_54 = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_58 = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_74 = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_78 = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_7C = rand_range(-3.1415927f, 3.1415927f);
            arc->unk_5C = rand_range_signed(0.001f, 0.005f);
            arc->unk_60 = rand_range_signed(0.001f, 0.005f);
            arc->unk_64 = rand_range_signed(0.001f, 0.005f);
            arc->unk_80 = rand_range_signed(0.001f, 0.005f);
            arc->unk_84 = rand_range_signed(0.001f, 0.005f);
            arc->unk_88 = rand_range_signed(0.001f, 0.005f);
            arc->unk_68 = rand_range(3.25f, 4.75f);
            arc->unk_6C = rand_range(3.25f, 4.75f);
            arc->unk_70 = rand_range(3.25f, 4.75f);
            arc->unk_8C = rand_range(3.25f, 4.75f);
            arc->unk_90 = rand_range(3.25f, 4.75f);
            arc->unk_94 = rand_range(3.25f, 4.75f);
            { AcidArcSlotView *e = (AcidArcSlotView *)arc;
            e->done = 0;
            qzero(arc);
            e->age = life;
            qzero(&arc->unk_10);
            e->life = life;
            e->release = 17; }
            break;
        }
    }
}
/* localdecomp:end func_L01_0039BEF8 */

/* localdecomp:start func_L01_0039C190 */
#include "vu0.h"
typedef struct {
    vu0_v4 axis1, axis2, pos, interp, end;
    f32 angle1[3], speed1[3], scale1[3];
    f32 angle2[3], speed2[3], scale2[3];
    s32 release_timer;
    u8 *owner;
    s32 age, life, done, pad;
} AcidArc;
extern AcidArc acid_arcs_0039C190[];
__asm__(".extern D_L01_001DE0F0, 4");
/* Advances the arcs belonging to owner: keeps their start on the owner, jitters and spins them,
   moves each tip out along the arc as its age counts down, and frees the slot after the release
   timer. */
void nitro_acid_arcs_update(struct Moby *owner) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec3_lerp(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern s32 timer_tick(s32 *);
    vu0_v4 span;
    s32 i;
    AcidArc *arc;
    for(i=0;i<acid_arc_count;i++) {
        arc=&acid_arcs_0039C190[i];
        if(arc->owner==owner) {
            arc->pos.x+=rand_range(-0.1f,0.1f);
            arc->pos.y+=rand_range(-0.1f,0.1f);
            arc->pos.z+=rand_range(-0.1f,0.1f);
            vec_sub_ba(&span,&arc->end,&arc->pos);
            *(vu0_q *)&arc->pos=*(vu0_q *)&owner->position;
            vec_add_ba(&arc->end,&arc->pos,&span);
            if(arc->age) {
                arc->angle1[0]=angle_add(arc->angle1[0],arc->speed1[0]*100.0f);
                arc->angle1[1]=angle_add(arc->angle1[1],arc->speed1[1]*100.0f);
                arc->angle1[2]=angle_add(arc->angle1[2],arc->speed1[2]*100.0f);
                arc->angle2[0]=angle_add(arc->angle2[0],arc->speed2[0]*100.0f);
                arc->angle2[1]=angle_add(arc->angle2[1],arc->speed2[1]*100.0f);
                arc->angle2[2]=angle_add(arc->angle2[2],arc->speed2[2]*100.0f);
            } else {
                arc->angle1[0]=angle_add(arc->angle1[0],arc->speed1[0]*50.0f);
                arc->angle1[1]=angle_add(arc->angle1[1],arc->speed1[1]*50.0f);
                arc->angle1[2]=angle_add(arc->angle1[2],arc->speed1[2]*50.0f);
                arc->angle2[0]=angle_add(arc->angle2[0],arc->speed2[0]*50.0f);
                arc->angle2[1]=angle_add(arc->angle2[1],arc->speed2[1]*50.0f);
                arc->angle2[2]=angle_add(arc->angle2[2],arc->speed2[2]*50.0f);
            }
            arc->axis1.x=fast_cos(arc->angle1[0])*arc->scale1[0];
            arc->axis1.y=fast_sin(arc->angle1[1])*arc->scale1[1];
            arc->axis1.z=-fast_sin(arc->angle1[2])*arc->scale1[2];
            arc->axis2.x=fast_cos(arc->angle2[0])*arc->scale2[0];
            arc->axis2.y=fast_sin(arc->angle2[1])*arc->scale2[1];
            arc->axis2.z=-fast_sin(arc->angle2[2])*arc->scale2[2];
            vec3_lerp(&arc->interp,&arc->pos,&arc->end,1.0f-(f32)arc->age/(f32)arc->life);
            if(timer_tick(&arc->age)) {
                if(!arc->done) arc->done=1;
                if(timer_tick(&arc->release_timer)) arc->owner=0;
            }
        }
    }
}
/* localdecomp:end func_L01_0039C190 */

/* localdecomp:start func_L01_0039C498 */
/* Sets point count - 1 by continuing in a straight line from the two points before it. */
void curve_extrapolate_last(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0039C498 */

/* localdecomp:start func_L01_0039C4D8 */
/* Fills a textured quad record with its defaults: corners of a 2 by 2 square in the y-z plane,
   full-texture coordinates and the default GS register values. */
void arc_l01_quad_init(struct ArcQuadRecord *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0039C4D8 */

/* localdecomp:start func_L01_0039C560 */
#include "vu0.h"
/* Draws a ribbon along count points as two strips of texture 43, a thin core and a wider one at
   a third of the brightness, scrolling the wider strip's texture by 0.33 per segment. It first
   extrapolates the last point. */
void arc_ribbon_draw(s32 unused, s32 brightness, f32 (*points)[4], s32 count) {
    extern unsigned long fx_tex0_0039C560(s32);
    extern void curve_extrapolate_last_0039C560(f32 (*)[4], s32);
    extern void arc_l01_quad_init_0039C560(f32 *);
    extern void vec_scale_0039C560(f32 *, f32 *, f32);
    extern void vec_set_length_0039C560(f32 *, f32 *, f32);
    extern void vec3_cross_0039C560(f32 *, f32 *, f32 *);
    extern void vec4_transform_0039C560(f32 *, f32 *, f32 *);
    extern void fx_quad_draw_0039C560(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 halo_quad[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_edge[4] __attribute__((aligned(16)));
    f32 halo_edge[4] __attribute__((aligned(16)));
    s32 i;
    unsigned long texture;
    f32 u, v;
    f32 u_step;
    texture = fx_tex0_0039C560(43);
    *(unsigned long *)&core_quad[28] = 0;
    *(unsigned long *)&core_quad[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&core_quad[34] = ((unsigned long)(u32)brightness << 32) | 104;
    *(s32 *)&core_quad[17] = 0x7FFFFFFF;
    *(s32 *)&core_quad[16] = 0x7FFFFFFF;
    *(unsigned long *)&core_quad[30] = texture;
    texture = fx_tex0_0039C560(43);
    *(unsigned long *)&halo_quad[30] = texture;
    *(unsigned long *)&halo_quad[28] = 0;
    *(unsigned long *)&halo_quad[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&halo_quad[34] = ((unsigned long)(u32)(brightness / 3) << 32) | 104;
    *(vu0_q *)core_edge = 0;
    *(vu0_q *)halo_edge = 0;
    core_edge[2] = 0.04f;
    halo_edge[2] = 0.16f;
    *(s32 *)&core_quad[17] = acid_cloud_arc_color;
    *(s32 *)&halo_quad[16] = acid_cloud_arc_color;
    core_edge[3] = 1.0f; halo_edge[3] = 1.0f;
    curve_extrapolate_last_0039C560(points, count);
    arc_l01_quad_init_0039C560(core_quad);
    arc_l01_quad_init_0039C560(halo_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    halo_quad[20]=0.0f; halo_quad[21]=0.0f; halo_quad[22]=0.0f; halo_quad[23]=1.0f;
    halo_quad[24]=0.33f; halo_quad[25]=0.0f; halo_quad[26]=0.33f; halo_quad[27]=1.0f;
    /* axis, eye, side and pos are used together as the four rows of one matrix. */
    vec_sub_ba(axis, points[1], points[0]);
    vec_set_length_0039C560(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&camera_position, points[0]);
    vec3_cross_0039C560(side, eye, axis);
    vec_set_length_0039C560(side, side, 1.0f);
    vec3_cross_0039C560(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_edge;
    vec_scale_0039C560(core_quad + 4, core_quad, -1.0f);
    vec4_transform_0039C560(core_quad, core_quad, axis);
    vec4_transform_0039C560(core_quad + 4, core_quad + 4, axis);
    *(vu0_q *)halo_quad = *(vu0_q *)halo_edge;
    vec_scale_0039C560(halo_quad + 4, halo_quad, -1.0f);
    vec4_transform_0039C560(halo_quad, halo_quad, axis);
    vec4_transform_0039C560(halo_quad + 4, halo_quad + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)&core_quad[8] = *(vu0_q *)core_edge;
        vec_scale_0039C560(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)&halo_quad[8] = *(vu0_q *)halo_edge;
        vec_scale_0039C560(halo_quad + 12, halo_quad + 8, -1.0f);
        vec_sub_ab(axis, points[i + 1], points[i]);
        vec_set_length_0039C560(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&camera_position, points[i]);
        vec3_cross_0039C560(side, eye, axis);
        vec_set_length_0039C560(side, side, 1.0f);
        vec3_cross_0039C560(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform_0039C560(core_quad + 8, core_quad + 8, axis);
        vec4_transform_0039C560(core_quad + 12, core_quad + 12, axis);
        vec4_transform_0039C560(halo_quad + 8, halo_quad + 8, axis);
        u_step = 0.33f;
        vec4_transform_0039C560(halo_quad + 12, halo_quad + 12, axis);
        *(s32 *)&core_quad[19] = 0x7F7F7F7F;
        *(s32 *)&core_quad[18] = 0x7F7F7F7F;
        *(s32 *)&halo_quad[19] = acid_cloud_arc_color;
        *(s32 *)&halo_quad[18] = acid_cloud_arc_color;
        fx_quad_draw_0039C560(core_quad, 0, 0);
        fx_quad_draw_0039C560(halo_quad, 0, 0);
        u = i * u_step;
        v = u + u_step;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        halo_quad[20] = u; halo_quad[24] = v; halo_quad[22] = u; halo_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)&core_quad[8];
        *(vu0_q *)&core_quad[4] = *(vu0_q *)&core_quad[12];
        *(vu0_q *)halo_quad = *(vu0_q *)&halo_quad[8];
        *(vu0_q *)&halo_quad[4] = *(vu0_q *)&halo_quad[12];
    }
}
/* localdecomp:end func_L01_0039C560 */

/* localdecomp:start func_L01_0039C9E0 */
extern struct Hero hero_0039C9E0;
extern f32 D_L01_001DE0F8, D_L01_001DE0FC;
extern vu0_v4 coll_hit_point_l01_0039C9E0[];
__asm__(".extern D_L01_001DE0F8, 4");
__asm__(".extern D_L01_001DE0FC, 4");
/* Update of the small Infecto-Bomb blob (class 0x1899): it flies with gravity and bounces,
   leaving particles, until it lands or hits something; in state 2 it plays its sound, damages
   what is in range, spawns a ring and gas clouds, and removes itself. */
void infecto_small_blob_update(struct Moby *blob)
{
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void infecto_small_blob_trail(struct Moby *);
    extern s32 rand_below(s32);
    extern void gravity_up(void *, void *);
    extern void vec_set_length(Vec4 *, Vec4 *, f32);
    extern s32 coll_line(Vec4 *, s32 *, s32, s32, s32);
    extern void infecto_gas_puff(vu0_v4 *);
    extern void gravity_direction(void *, void *, s32);
    extern void carry_vector_if_platform(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(void *, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void moby_play_sound(s32, s32, void *);
    extern s32 ball_damage(void *, s32, void *, s32, f32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern void *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble(void *, void *, s32, f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern void particle_spawn_spark(void *, void *, s32, f32, f32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    extern f32 angle_add(f32, f32);
    extern void blob_shadow_add(void *, f32);
    struct InfectoSmallBlobVars *vars = blob->pvar;
    vu0_v4 previous_position;       /* sp+0x00 */
    s32 local[2];      /* sp+0x10 */
    vu0_v4 t;          /* sp+0x20 */
    BlobSweep sweep; /* sp+0x30 */
    vu0_v4 p90, pa0, pb0;
    struct DamageRecord *target_record;
    s32 i, j, n, count;
    f32 angle, radius, c, d;

    if (hero_ground_carry_check()) vec_copy_unless_flag(&blob->position, &blob->position);
    switch (blob->state) {
    case 0:
        blob->state = 1;
    case 1: {
        infecto_small_blob_trail(blob);
        if (level_custom_gravity == 0) {
            if (rand_below(3) == 0) {
                gravity_up(&blob->position, &t);
                vec_set_length((Vec4 *)&t, (Vec4 *)&t, -5.0f);
                vec_add_ba(&t, &blob->position, &t);
                if (coll_line(&blob->position, (s32 *)&t, 6, (s32)(u8 *)hero.body_moby, 0))
                    infecto_gas_puff(&coll_hit_point_l01_0039C9E0[0]);
            }
        }
        previous_position = blob->position;
        gravity_direction(&previous_position, &t, 1);
        vec_add_ba(&blob->position, &blob->position, vars);
        vec_copy_unless_flag(&blob->position, &blob->position);
        carry_vector_if_platform(vars, vars);
        projectile_curve_update(vars->curve, vars, 0);
        projectile_gravity(&blob->position, vars, 0.0048f);
        local[0] = 0;
        local[1] = 0xCE3;
        sweep.start = previous_position;
        sweep.pos = blob->position;
        sweep.vel = vars->velocity;
        sweep.obj = blob;
        sweep.local = local;
        sweep.mode = 2;
        sweep.f3c = 0.25f;
        sweep.unk_40 = D_L01_001DE0F8;
        sweep.unk_44 = D_L01_001DE0FC;
        sweep.unk_48 = 0;
        sweep.w4c = 0;
        sweep.unk_58 = 0;
        if (shot_bounce_resolve(&sweep, -1) == 2) blob->state = 2;
        blob->position = sweep.pos;
        vars->velocity = sweep.vel;
        vars->unk_20 = sweep.start;
        if (sweep.obj != 0) {
            u8 kind = (*(u8 **)&((struct Moby *)sweep.obj)->pclass)[0x46];
            if (kind == 5 || kind == 9 || (*(u16 *)&((struct Moby *)sweep.obj)->mode_flags & 0x4000)) {
                target_record = moby_damage_record(sweep.obj);
                gravity_up(sweep.obj + 0x10, &pa0);
                p90 = blob->position;
                if (target_record) {
                    vec_scale((f32 *)&pb0, (f32 *)&pa0, target_record->aim_height);
                    vec_add_ab(&p90, &p90, &pb0);
                }
                vec_scale((f32 *)&pa0, (f32 *)&pa0, -3.0f);
                blob->state = 2;
                vec_add_ab(&pa0, &pa0, &p90);
                blob->position = coll_hit_point_l01_0039C9E0[0];
                vars->unk_20 = coll_hit_point_l01_0039C9E0[2];
                vec_set_length(&vars->unk_20, &vars->unk_20, 1.0f);
                if (coll_line((Vec4 *)&p90, (s32 *)&pa0, 6, (s32)sweep.obj, 0)) {
                    blob->position = coll_hit_point_l01_0039C9E0[0];
                    vars->unk_20 = coll_hit_point_l01_0039C9E0[2];
                    vec_set_length(&vars->unk_20, &vars->unk_20, 1.0f);
                }
            }
        }
        break;
    }
    case 2: {
        moby_play_sound(0, 0, blob);
        count = ball_damage(&blob->position, 0, blob, 0, 3.0f);
        {
            for (i = 0; i < count; i++) {
                target_record = moby_damage_record(((u8 **)ball_touched_mobys)[i]);
                if (target_record == 0) continue;
                if (((u8 **)ball_touched_mobys)[i] == 0) continue;
                if (*(u8 **)&((struct Moby *)((u8 **)ball_touched_mobys)[i])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)((u8 **)ball_touched_mobys)[i])->pclass)[0x46] != 5) continue;
                if (((u8 **)ball_touched_mobys)[i] == (u8 *)hero.body_moby) continue;
                if (((struct Moby *)((u8 **)ball_touched_mobys)[i])->oclass == 0x188A) continue;
                if (((struct Moby *)((u8 **)ball_touched_mobys)[i])->oclass == 0x1886) continue;
                if (moby_is_class_500_to_540(((u8 **)ball_touched_mobys)[i]) == 0) target_record->infected = 1;
            }
        }
        ball_damage_pushed(blob, &blob->position, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
        if (level_custom_gravity == 0) {
            for (i = 1; i >= 0; i--) {
                f32 angle, radius, c, d;
                s32 n;
                angle = rand_angle();
                radius = rand_range(0.0f, 0.6f);
                c = rand_range(0.0f, 1.5f);
                d = rand_range(1.5f, 5.5f);
                n = rand_int(100, 160);
                t.x = fast_cos(angle) * radius;
                t.y = fast_sin(angle) * radius;
                t.z = 0.0f;
                vec_add_ba(&t, &t, &blob->position);
                particle_spawn_gas_cloud(&t, 0x30305020, 0x182810, c, d, n);
            }
        }
        {
            void *ring = fx_ring_spawn_level(&blob->position, 5, rand_range(2.0f, 2.5f), 1.04f);
            if (ring) moby_set_colour(ring, 0x52, 0xD1, 5);
        }
        for (j = 0; j < 1; j++) {
            struct Particle *particle;
            gravity_up(&blob->position, &t);
            vec_set_length((Vec4 *)&t, (Vec4 *)&t, -1.0f);
            vec_add_ba(&t, &blob->position, &t);
            *(vu0_q *)&sweep.pos = 0;
            sweep.pos.x = rand_range(-1.0f, 1.0f);
            sweep.pos.y = rand_range(-1.0f, 1.0f);
            sweep.pos.z = rand_range(0.5f, 1.0f);
            *(vu0_q *)&sweep.start = *(vu0_q *)&sweep.pos;
            vec_set_length((Vec4 *)&sweep.start, (Vec4 *)&sweep.start, rand_range(0.004f, 0.012000001f));
            particle = particle_spawn_bubble(&t, &sweep.start, 0x8810D162, rand_range(0.05f, 0.15f) * 210000.0f, hero_0039C9E0.pos.z + 1.0f);
            if (particle) particle->blend = 0x44;
        }
        if (rand_below(3) == 0) {
            rand_direction(&t, 0.01f, 0.03f);
            vec_scale((f32 *)&t, (f32 *)&t, 4.0f);
            particle_spawn_spark(&blob->position, &t, 0x4005A182, -1.0f, -0.012f);
        }
        if (level_custom_gravity == 0) {
            for (i = 0; i < 1; i++) {
                struct Particle *particle;
                angle = rand_angle();
                radius = rand_range(0.0f, 2.5f);
                c = rand_range(0.0f, 1.5f);
                d = rand_range(3.0f, 5.0f);
                n = rand_int(100, 160);
                t.x = fast_cos(angle) * radius;
                t.y = fast_sin(angle) * radius;
                t.z = 0.0f;
                vec_add_ba(&t, &t, &blob->position);
                particle = particle_spawn_gas_cloud(&t, 0x5005D152, 0x5D152, c, d, n);
                if (particle) particle->blend = 0x44;
            }
        }
        projectile_curve_release(vars->curve);
        moby_remove(blob);
        return;
    }
    }
    blob->rotation.x = angle_add(blob->rotation.x, vars->angle);
    blob->rotation.y = angle_add(blob->rotation.y, vars->angle2);
    blob_shadow_add(blob, 0.2f);
    if (blob->position.x < 2.0f || blob->position.x > 1021.0f ||
        blob->position.y < 2.0f || blob->position.y > 1021.0f ||
        blob->position.z < 2.0f || blob->position.z > 1021.0f) {
        projectile_curve_release(vars->curve);
        moby_remove(blob);
    }
}
/* localdecomp:end func_L01_0039C9E0 */

/* localdecomp:start func_L01_0039D2E0 */
#include "vu0.h"
extern u8 *particle_smoke_textures[], *particle_glob_textures[], *particle_bubble_textures[];
/* Spawns the particles a flying Infecto blob sheds: three kinds of sprite and a spark, each with
   a one in three chance per frame. */
void infecto_small_blob_trail(u8 *blob)
{
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(Vec4 *, Vec4 *, f32);
    extern void particle_spawn_spark(void *, void *, s32, f32, f32);
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 offset;
    s32 spin;
    struct Particle *particle;
    vu0_v4 direction;
    if (rand_below(3) == 0) {
        s32 life;
        rand_direction(&velocity, 0.035f, 0.05f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = rand_int(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        /* BUG: the limits are the wrong way round, so this is always -1; 3 times in this
           function. */
        spin = rand_int(-1, -3);
        particle = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 189000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_smoke_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        s32 life;
        rand_direction(&velocity, 0.01f, 0.04f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = rand_int(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        spin = rand_int(-1, -3);
        particle = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 42000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_glob_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        s32 life;
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = rand_int(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        spin = rand_int(-1, -3);
        particle = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 21000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_bubble_textures[0];
        }
    }
    if (rand_below(3) == 0) {
        s32 life;
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        gravity_up(blob + 0x10, &direction);
        vec_set_length((Vec4 *)&direction, (Vec4 *)&direction, -rand_range(0.01f, 0.05f));
        particle_spawn_spark(&position, &direction, 0x4005A182, -1.0f, -0.006000000052154064f);
    }
}
/* localdecomp:end func_L01_0039D2E0 */

/* localdecomp:start func_L01_0039D6E0 */
#include "vu0.h"
/* Puts a gas cloud particle at a random point within 0.6 units of position. */
void infecto_gas_puff(vu0_v4 *position) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    vu0_v4 offset;
    f32 angle, radius, size, life;
    s32 alpha;
    u8 *particle;
    s32 i=0;
    do {
        i--;
        angle=rand_angle();
        radius=rand_range(0.0f,0.6f);
        size=rand_range(0.0f,1.5f);
        life=rand_range(1.0f,5.0f);
        alpha=rand_int(100,160);
        offset.x=fast_cos(angle)*radius;
        offset.y=fast_sin(angle)*radius;
        offset.z=0.0f;
        vec_add_ba(&offset,&offset,position);
        particle=particle_spawn_gas_cloud(&offset,0x5005C162,0x0005C162,size,life,alpha);
        if(particle) particle[3]=0x44;
    } while(i>=0);
}
/* localdecomp:end func_L01_0039D6E0 */

/* localdecomp:start func_L01_0039D818 */
/* Spawns a small Infecto-Bomb blob (class 0x1899) at position with the given velocity and a
   random spin, and returns it or 0. */
struct Moby *infecto_small_blob_spawn(void *owner, void *position, void *velocity) {
    extern struct Moby *moby_spawn(s32, s32);
    extern f32 rand_range(f32, f32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    extern void moby_update_bounds(void *);
    struct Moby *blob = moby_spawn(0x1899, 0x80);
    struct InfectoSmallBlobVars *vars;
    if (blob) {
        blob->state = 0;
        blob->update_dist = blob->draw_dist = 255;
        vars = blob->pvar;
        *(vu0_q *)&blob->position = *(vu0_q *)position;
        *(vu0_q *)&vars->velocity = *(vu0_q *)velocity;
        blob->opacity = 40;
        blob->scale = 0.0125f;
        vars->angle = rand_range(0.062831856f, 0.12566371f);
        vars->angle2 = rand_range(0.062831856f, 0.12566371f);
        vars->owner = owner;
        vars->unk_18 = 0;
        vars->curve = projectile_curve_acquire(blob, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(blob);
    }
    return blob;
}
/* localdecomp:end func_L01_0039D818 */

LINKER_REMNANT("asm/levels", func_L01_0039D930);

/* localdecomp:start func_L01_0039D938 */
#include "vu0.h"
extern struct CollResult coll_result_0039D938;
extern f32 coll_hit_z[];
/* Keeps a pickup resting on the ground: follows a moving platform it is on, finds the floor from
   0.5 above to 1 below, and falls with growing speed (at most 0.3 per frame) until it lands. Off
   the loaded level chunk it changes to state 5 instead. */
void nanotech_orbs_fall(struct Moby *moby)
{
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void offset_down_gravity(Vec4 *, Vec4 *, Vec4 *, f32);
    extern s32 coll_line(Vec4 *, s32 *, s32, s32, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 moby_moving_collision(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    Vec4 line_top, line_bottom, zero;
    struct Nanotech2Vars *vars = moby->pvar;
    Vec4 *position = (Vec4 *)&moby->position;
    s32 hit_floor = 0;
    f32 floor_z;
    if (!level_chunk_is_current_at(position)) {
        moby_set_state(moby, 5, -1);
        return;
    }
    if ((void *)(void *)vars->hit) {
        qzero(&zero);
        moby_pin_apply(moby, vars->hit, vars->pin_position, &zero, position, &zero);
    }
    line_top = *position;
    offset_down_gravity(position, &line_top, &line_top, -0.5f);
    line_bottom = line_top;
    offset_down_gravity(position, &line_bottom, &line_bottom, 1.5f);
    if (coll_line(&line_top, (s32 *)&line_bottom, 2, (s32)moby, 0)) {
        hit_floor = 1;
        floor_z = coll_hit_z[0];
    } else {
        floor_z = line_bottom.v[2];
    }
    if (hit_floor && (u8 *)coll_result_0039D938.moby) {
        if (moby_is_class_500_to_540((u8 *)coll_result_0039D938.moby)) {
            vars->unk_10.x = ((struct NanotechOrbsFallObject *)(u8 *)coll_result_0039D938.moby)->unk_10;
            moby->position.x = vars->unk_10.x;
            vars->unk_10.y = ((struct NanotechOrbsFallObject *)(u8 *)coll_result_0039D938.moby)->unk_14;
            moby->position.y = vars->unk_10.y;
            moby->position.z = coll_result_0039D938.pos.z;
            *(Vec4 *)&vars->unk_10 = *(Vec4 *)&moby->position;
            offset_down_gravity(&moby->position, &vars->unk_10, &vars->unk_10, -0.5f);
        } else if (!vars->hit && moby_moving_collision((u8 *)coll_result_0039D938.moby)) {
            void *hit = (u8 *)coll_result_0039D938.moby;
            vars->hit = hit;
            moby_pin_set(moby, hit, &moby->position, &moby->rotation, vars->pin_position, &zero);
        }
    }
    if (moby->position.z <= floor_z) {
        moby->position.z = floor_z;
        moby->class_byte = 0;
        *(s32 *)&((struct Nanotech2Vars *)vars)->unk_40 = 0;
    } else {
        moby->class_byte = 1;
        if ((void *)(void *)vars->hit) vars->unk_68 -= vars->unk_40;
        else moby->position.z -= vars->unk_40;
        vars->unk_40 += 0.00392f;
        vars->unk_40 = vars->unk_40 > 0.3f ? 0.3f : vars->unk_40;
    }
}
/* localdecomp:end func_L01_0039D938 */

/* localdecomp:start func_L01_0039DB90 */
extern f32 nanotech_sparkle_speed_min, nanotech_sparkle_speed_max, nanotech_sparkle_size, nanotech_sparkle_second_size;
extern s32 D_L01_001DE1A4, nanotech_sparkle_color, nanotech_sparkle_second_color, nanotech_sparkle_color_alt;
__asm__(".extern D_L01_001DE19C, 4");
__asm__(".extern D_L01_001DE1A0, 4");
__asm__(".extern D_L01_001DE1B4, 4");
__asm__(".extern D_L01_001DE1B8, 4");
__asm__(".extern D_L01_001DE1A4, 4");
__asm__(".extern D_L01_001DE1A8, 4");
__asm__(".extern D_L01_001DE1AC, 4");
__asm__(".extern D_L01_001DE1B0, 4");
/* Spawns two drifting particles at the moby, moving at a random angle around the line to the
   camera; a pvar flag picks the color. */
void nanotech_orbs_sparkle(struct Moby *moby) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern s32 rand_below(s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_rotate_axis_0039DB90(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
    vu0_v4 to_camera, side_velocity, velocity;
    struct Nanotech2Vars *vars;
    s32 color;
    vec_sub_ab(&to_camera, &camera_position, &moby->position);
    vars=moby->pvar;
    vec_scale((f32 *)&side_velocity, hero_gravity_down, rand_range(nanotech_sparkle_speed_min * 0.020000001f, nanotech_sparkle_speed_max * 0.020000001f));
    vec_rotate_axis_0039DB90((vu0_v4 *)&velocity, (vu0_v4 *)&side_velocity, (vu0_v4 *)&to_camera, rand_angle());
    if (vars->flag) color = nanotech_sparkle_color_alt;
    else color = nanotech_sparkle_color;
    particle_spawn_drift(&moby->position, &velocity, color, nanotech_sparkle_size, D_L01_001DE1A4, rand_below(255)&255, 1, 64, 0);
    particle_spawn_drift(&moby->position, &velocity, nanotech_sparkle_second_color, nanotech_sparkle_second_size, D_L01_001DE1A4, rand_below(255)&255, 1, 64, 0);
}
/* localdecomp:end func_L01_0039DB90 */

/* localdecomp:start func_L01_0039DCB8 */
#include "vu0.h"
extern f32 nanotech_glow_spin_steps[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1D8, 4");
extern f32 nanotech_glow_ring_sizes[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1E8, 4");
extern f32 nanotech_glow_ring_heights[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1F8, 4");
extern s32 nanotech_glow_color_from, nanotech_glow_color_to;
extern s32 nanotech_glow_color_from_alt, nanotech_glow_color_to_alt;
extern s32 D_L01_001DE1CC, D_L01_001DE1D0;
extern s32 nanotech_pickup_glow_frames;
extern u8 *particle_type_textures_0039DCB8[];
__asm__(".extern D_L01_001DE1BC, 4");
__asm__(".extern D_L01_001DE1C0, 4");
__asm__(".extern D_L01_001DE1C4, 4");
__asm__(".extern D_L01_001DE1C8, 4");
__asm__(".extern D_L01_001DE1CC, 4");
__asm__(".extern D_L01_001DE1D0, 4");
__asm__(".extern D_L01_001DE16C, 4");

/* Draws up to four stacked, spinning glow particles in front of the moby, one per running timer
   in its pvars, changing color and fading as each timer runs. Returns 1 while any of them still
   has 41 or more frames left. */
s32 nanotech_heal_glow_draw(struct Moby *moby) {
    extern void vec_set_length_0039DCB8(void *, void *, f32);
    extern s32 timer_tick_short(void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern struct Particle *particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    Vec4 ring_position;
    Vec4 ring_step;
    s32 still_fresh;
    NanotechGlowVars *vars;
    s32 i;
    s32 x;
    s32 color;
    s32 alpha;
    s32 alpha_bits;
    f32 spin;
    f32 base_z;
    f32 progress;
    f32 fade;
    f32 blend;
    struct Particle *particle;

    vars = moby->pvar;
    vec_sub_ab(&ring_position, &camera_position, &moby->position);
    vec_set_length_0039DCB8(&ring_position, &ring_position, -0.3f);
    still_fresh = 0;
    vec_set_length_0039DCB8(&ring_step, &ring_position, 0.1f);
    vec_add_ba(&ring_position, &ring_position, &moby->position);
    base_z = ring_position.v[2];
    for (i = 0; i < 4; i++) {
        if (timer_tick_short(&vars->time[i]) != 0) {
            continue;
        }
        spin = vars->angle[i] + nanotech_glow_spin_steps[i];
        if (vars->time[i] >= 0x29) {
            still_fresh = 1;
        }
        vars->angle[i] = spin;
        if (255.0f <= spin) {
            vars->angle[i] = spin - 255.0f;
        } else if (spin <= 0.0f) {
            vars->angle[i] = spin + 255.0f;
        }
        blend = fabs_asm(0.5f - (f32)(0xD4 - vars->time[i]) / 212.0f);
        if (vars->flag != 0) {
            color = colour_lerp(nanotech_glow_color_from_alt, nanotech_glow_color_to_alt, blend);
        } else {
            color = colour_lerp(nanotech_glow_color_from, nanotech_glow_color_to, blend);
        }
        x = D_L01_001DE1D0;
        progress = 1.0f - (f32)vars->time[i] / (f32)((nanotech_pickup_glow_frames * 5 + 2) / 6);
        alpha = color >> 24;
        ring_position.v[2] = base_z + nanotech_glow_ring_heights[i];
        fade = 1.0f - progress;
        alpha = (s32)((f32)alpha * fade);
        alpha_bits = alpha << 24;
        particle = particle_spawn_still(&ring_position, alpha_bits | (color & 0xFFFFFF),
                              (u8)(s32)vars->angle[i], x, 0, 2, 1, 0,
                              nanotech_glow_ring_sizes[i] * progress);
        if (particle != 0) {
            particle->texture = *particle_type_textures_0039DCB8[0xF8 / 4];
        }
        particle = particle_spawn_still(&ring_position, alpha_bits | 0xFFFFFF,
                              (u8)(s32)vars->angle[i], D_L01_001DE1D0, D_L01_001DE1CC, 2, 1, 0,
                              nanotech_glow_ring_sizes[i] * (progress * 0.7f));
        if (particle != 0) {
            particle->texture = *particle_type_textures_0039DCB8[0xF8 / 4];
        }
        vec_add_ab(&ring_position, &ring_position, &ring_step);
    }
    return still_fresh;
}
/* localdecomp:end func_L01_0039DCB8 */

/* localdecomp:start func_L01_0039E018 */
extern void vec_rotate_axis_0039E018(void *, void *, void *, f32);
extern void vec_set_length_0039E018(void *, void *, f32);
extern u8 nanotech_pickup_orbit_basis_0039E018[8];

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ f32 unk_28;
} CometEndFxOrbParticle;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u8 *orb_particle;
} CometEndFxVars;


/* Writes to out the world position of one orb: its orbit direction turned about the pvar axis,
   scaled to the orb's radius in state 2, added to the orbit center and raised by the bob height. */
void nanotech_l01_orb_position(struct Moby *moby, f32 *out, s32 orb) {
    vu0_v4 offset;
    struct NanotechOrbPositionVars *vars = moby->pvar;
    CometEndFxOrbParticle *orb_particle;

    vec_rotate_axis_0039E018(&offset, nanotech_pickup_orbit_basis_0039E018 + orb * 16, &vars->unk_20, vars->unk_20.w);
    orb_particle = ((CometEndFxVars *)((u8 *)vars + (orb << 2)))->orb_particle;
    if (orb_particle != 0 && moby->state == 2) {
        vec_set_length_0039E018(&offset, &offset, orb_particle->unk_28);
    }
    vec_add_ab(out, &vars->unk_10, &offset);
    out[2] += vars->unk_00;
}
/* localdecomp:end func_L01_0039E018 */

/* localdecomp:start func_L01_0039E0C8 */
extern void vec_rotate_axis(Vec4 *, Vec4 *, Vec4 *, f32);
extern void vec_set_length(Vec4 *, Vec4 *, f32);
extern u8 nanotech_pickup_orbit_basis_0039E0C8[8] __asm__("D_L01_001E2080");
extern u8 nanotech_orb_orbit_axes_0039E0C8[8] __asm__("D_L01_001E20B0");
__asm__(".extern D_L01_001DE100, 4");
__asm__(".extern D_L01_001DE128, 4");
extern f32 nanotech_orb_orbit_step;
extern f32 nanotech_pickup_orbit_radius;

/* Turns each orb's orbit direction about its own axis by one step and restores its length. */
void nanotech_orbit_spin(struct Moby *moby)
{
    struct Nanotech2Vars *vars = moby->pvar;
    s32 i;
    Vec4 *orbit_dirs = (Vec4 *)nanotech_pickup_orbit_basis_0039E0C8;
    Vec4 *orbit_axes = (Vec4 *)nanotech_orb_orbit_axes_0039E0C8;

    for (i = 0; i < vars->unk_0A; i++) {
        vec_rotate_axis(&orbit_dirs[i], &orbit_dirs[i], &orbit_axes[i], nanotech_orb_orbit_step);
        vec_set_length(&orbit_dirs[i], &orbit_dirs[i], nanotech_pickup_orbit_radius);
    }
}
/* localdecomp:end func_L01_0039E0C8 */

/* localdecomp:start func_L01_0039E158 */

extern void offset_down_gravity(Vec4 *, Vec4 *, Vec4 *, f32);
extern s32 coll_line(Vec4 *, s32 *, s32, s32, s32);
extern s32 hero_pickup_point[];

/*
 * Returns 1 when nothing blocks the line from half a unit above the moby to a point in the hero
 * record.
 */
s32 nanotech_orbs_hero_in_sight(struct Moby *moby) {
    Vec4 from;
    from = *(Vec4 *)&moby->position;
    offset_down_gravity(&moby->position, &from, &from, -0.5f);
    return coll_line(&from, hero_pickup_point, 18, 0, 0) == 0;
}
/* localdecomp:end func_L01_0039E158 */
