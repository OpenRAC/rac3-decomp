#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/shared_camera_records.h"
#include "structs/aquatos_records.h"
#include "structs/veldin_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

extern u8 hero_position[];
extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
extern long fx_tex0(s32);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(f32 *, f32 *);
extern struct Moby *moby_spawn(s32, s32);
extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
extern s32 projectile_curve_acquire(struct Moby *ball, s32 a1, f32 x, f32 y, f32 z);
extern void aim_bend_to_point();
extern u8 *coil_arcs;
extern struct CoilLightningRays *coil_lightning_rays;
extern void coil_ray_add(s32);

/* localdecomp:start func_L01_0030D258 */
/* Frees every lightning ray that belongs to the owner. */
void coil_rays_release(s32 owner) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (coil_lightning_rays[i].owner == owner) {
            coil_lightning_rays[i].owner = 0;
        }
    }
}
/* localdecomp:end func_L01_0030D258 */

/* localdecomp:start func_L01_0030D288 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} CoilRaysDrawVars;

/* Draws the lightning rays of one owner from its center, each with a random alpha that fades in
   and out over the ray's life. */
void coil_rays_draw(struct Moby *ball) {
    extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    extern s32 rand_int(s32, s32);
    extern f32 fast_cos(f32);
    extern void coil_ball_rays(void *,void *,s32,f32,f32,s32,f32,s32,s32);
    vu0_v4 tip;
    struct CoilLightningRays *ray;
    s32 i;
    s32 alpha;
    f32 fade;
    for (i=0; i<64; i++) {
        ray=(struct CoilLightningRays *)(i*sizeof(struct CoilLightningRays)+(u32)coil_lightning_rays);
        if (ray->owner == (s32)ball) {
            *(f32 *)&ray->unk_24=6.2831855f-((f32)ray->frames_left*6.2831855f)/(f32)(ray->frames_total-1);
            vec_set_length((struct CoilLightningRays *)&tip,ray,ray->length);
            alpha=rand_int(48,80);
            fade=(fast_cos(*(f32 *)&ray->unk_24-3.1415927f)+1.0f)*0.5f;
            vec_add_ab(&tip,&tip,(u8 *)ball+0x10);
            coil_ball_rays((u8 *)ball+0x10,&tip,0x800000,((CoilRaysDrawVars *)ball->pvar)->unk_18*0.25f,0.0f,(s32)(alpha*fade),ray->f32_,47,2);
        }
    }
}
/* localdecomp:end func_L01_0030D288 */

/* localdecomp:start func_L01_0030D408 */
__asm__(".extern D_L01_001DC650, 4");
__asm__(".extern D_L01_001DC654, 4");
extern s32 coil_ball_count;
extern s32 coil_ball_buffers_ready;
extern s32 coil_ball_slots[];
extern s32 coil_balls_at_limit(void);
extern u8 *align_l01_up_16(u8 *);
/*
 * The Plasma Coil's ball (class 0xA9B) from pos at velocity x 1.2 (PAL's frame), in the first free
 * of 5 slots; none while 4 are out. In the aiming camera modes it bends toward the aim point. The
 * first one also clears the sparks' and arcs' slots; each ball gets 20 sparks. One pointer holds
 * the gun's vars, read before the once-only test, and then the buffer they point to: it conflicts
 * with $a0 that way and gets $v0.
 */
struct Moby *coil_ball_spawn(struct Moby *gun, s32 level, vu0_q *pos, f32 *velocity)
{
    struct Moby *ball;
    struct CoilBallVars *pvars;
    f32 start_position[4];
    vu0_q *place;
    s32 i;
    struct CoilBall2Vars *buf;
    if (coil_balls_at_limit() != 0) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (coil_ball_slots[i * 4] == 0) {
            break;
        }
    }
    ball = moby_spawn(0xA9B, 0x80);
    if (ball != 0) {
        ball->state = 0;
        ball->draw_dist = 0xFF;
        ball->update_dist = 0xFF;
        pvars = ball->pvar;
        place = (vu0_q *)&ball->position;
        *place = *pos;
        *(vu0_q *)start_position = *place;
        /* its shadow made at the hero, then put where it starts */
        *place = *(vu0_q *)hero_position;
        pvars->shadow = projectile_curve_acquire(ball, 0, 1.0f, 1.0f, 1.0f);
        *place = *(vu0_q *)start_position;
        vec_set_length((struct CoilLightningRays *)pvars, (struct CoilLightningRays *)velocity, 1.2f);
        /* the hero's camera mode: not the follow camera */
        if (((struct HeroPosition *)hero_position)->unk_1630 != 0) {
            /* within 35 u, turned at most 80 degrees */
            ((void (*)(void *, void *, f32, f32, f32))aim_bend_to_point)(pvars, place, vec_length(pvars), 35.0f, 1.3962634f);
        }
        /* 133 frames: the US's 160 */
        pvars->life = 133;
        pvars->sound = 17;
        pvars->slot = i;
        coil_ball_slots[i * 4] = (s32)ball;
        coil_ball_count++;
        pvars->radius = 2.5f;
        pvars->level = level;
        pvars->timer = 0;
        pvars->unk_34 = 0;
        pvars->cand = 0;
        pvars->gun_class = gun->oclass;
        buf = gun->pvar;
        if (coil_ball_buffers_ready == 0) {
            buf = buf->buf;
            coil_lightning_rays = (struct CoilLightningRays *)buf;
            coil_arcs = align_l01_up_16((u8 *)buf + 0xC00);
            align_l01_up_16(coil_arcs + 0x780);
            coil_ball_buffers_ready = 1;
            for (i = 63; i >= 0; i--) {
                coil_lightning_rays[i].owner = 0;
            }
            for (i = 0; i < 12; i++) {
                ((CoilRaysReleaseCoilArc *)coil_arcs)[i].used = 0;
            }
        }
        for (i = 0; i < 20; i++) {
            coil_ray_add((s32)ball);
        }
    }
    return ball;
}
/* localdecomp:end func_L01_0030D408 */

/* localdecomp:start func_L01_0030D678 */
__asm__(".extern D_L01_001DC650, 4");

/* True when four Plasma Coil balls are out, which is the most allowed. */
s32 coil_balls_at_limit(void) {
    return coil_ball_count == 4;
}
/* localdecomp:end func_L01_0030D678 */

/* localdecomp:start func_L01_0030D688 */
/* Frees all five coil ball slots and zeroes the ball count. */
void coil_balls_reset(void) {
    s32 i;
    for (i = 4; i >= 0; i--) {
        coil_ball_slots[i * 4] = 0;
    }
    coil_ball_count = 0;
}
/* localdecomp:end func_L01_0030D688 */

/* localdecomp:start func_L01_0030D6B8 */
__asm__(".extern D_L01_001DC650, 4");
extern void coil_rays_release(s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);

/* Removes a Plasma Coil ball: frees its slot, rays and curve handle, then the moby. */
void coil_ball_remove(struct Moby *ball) {
    struct CoilBallVars *pvars = ball->pvar;
    s32 slot = pvars->slot;

    coil_ball_count--;
    coil_ball_slots[slot * 4] = 0;
    ((void (*)(void *))coil_rays_release)(ball);
    projectile_curve_release(pvars->shadow);
    moby_remove(ball);
}
/* localdecomp:end func_L01_0030D6B8 */

/* localdecomp:start func_L01_0030D720 */
/* Initializes a textured quad packet: a 4 by 4 square in the x = 0 plane with unit UVs and the
   default GS state. */
void coil_quad_init(struct CoilQuadRecord *quad)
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
/* localdecomp:end func_L01_0030D720 */

/* localdecomp:start func_L01_0030D7A8 */
#include "vu0.h"
/* Point at t (0 to 1) on the cubic running from start to end, where control0 and control1 are
   the neighboring points before start and after end. w is set to 0 except when an end is copied. */
void coil_arc_cubic(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t) {
    f32 t2, t3;
    f32 a, b, c;
    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)start;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (control1[0] - end[0]) - (control0[0] - start[0]);
    b = (control0[0] - start[0]) - a;
    c = end[0] - control0[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];
    a = (control1[1] - end[1]) - (control0[1] - start[1]);
    b = (control0[1] - start[1]) - a;
    c = end[1] - control0[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];
    a = (control1[2] - end[2]) - (control0[2] - start[2]);
    b = (control0[2] - start[2]) - a;
    c = end[2] - control0[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_0030D7A8 */

/* localdecomp:start func_L01_0030D8C0 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales all four rows of a 4x4 matrix by scale. */
void matrix_scale_rows(f32 *matrix, f32 scale) {
    vec_scale(matrix, matrix, scale);
    vec_scale(matrix + 4, matrix + 4, scale);
    vec_scale(matrix + 8, matrix + 8, scale);
    vec_scale(matrix + 12, matrix + 12, scale);
}
/* localdecomp:end func_L01_0030D8C0 */

/* localdecomp:start func_L01_0030D928 */
extern void fx_facing_quad_draw(struct CameraFollowLookState *, s32, s32, s32, s32, f32, f32);
extern void coil_ball_arcs_draw(u8 *m);
extern void packet_set_gs_register(int, long);
extern void coil_rays_draw(struct Moby *);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);

/* Draw callback of a Plasma Coil ball: draws its arcs and rays, then four additive glows at its
   position sized from its radius. */
void coil_ball_draw(struct Moby *ball) {
    struct CoilBallVars *pvars = ball->pvar;
    u8 *position;
    f32 size;

    if (pvars == 0) {
        return;
    }
    ((void (*)(s32, unsigned long))packet_set_gs_register)(71, 0x53001);
    ((void (*)(void *))coil_ball_arcs_draw)(ball);
    coil_rays_draw(ball);
    position = &ball->position;
    size = pvars->radius;
    size *= 0.5f;
    ((void (*)(void *, s32, f32, s32, f32, s32, s32))fx_facing_quad_draw)(position, 0x103080, size, rand_int(80, 96), rand_angle(), 49, 2);
    size = pvars->radius;
    size *= 0.3f;
    ((void (*)(void *, s32, f32, s32, f32, s32, s32))fx_facing_quad_draw)(position, 0xFFFFFF, size, rand_int(80, 96), rand_angle(), 49, 2);
    size = pvars->radius;
    size *= 0.7f;
    ((void (*)(void *, s32, f32, s32, f32, s32, s32))fx_facing_quad_draw)(position, 0x803010, size, rand_int(8, 22), rand_angle(), 11, 2);
    size = pvars->radius;
    size *= 0.45f;
    ((void (*)(void *, s32, f32, s32, f32, s32, s32))fx_facing_quad_draw)(position, 0x803010, size, rand_int(32, 64), rand_angle(), 11, 2);
    ((void (*)(s32, unsigned long))packet_set_gs_register)(71, 0x5360B);
}
/* localdecomp:end func_L01_0030D928 */

/* localdecomp:start func_L01_0030DAD0 */
/* Ported from rac2-decomp rac2-decomp/src/game/003173B0.c:1025-1065. */

/* Draws one textured quad at position, turned to face the camera and rolled by the angle roll:
   color is the RGB, opacity the alpha, texture the texture number and scale the size. */
void fx_facing_quad_draw(struct CameraFollowLookState *position, s32 color, s32 opacity, s32 texture, s32 clamp_setting, f32 scale, f32 roll)
{
    extern void matrix_scale_rows(f32 *, f32);
    extern f32 game_camera[];
    extern f32 vec_distance_xy(void *, void *);

    unsigned char quad[0xE0];
    unsigned int rgba;
    unsigned long clamp_bits;
    float yaw;
    float pitch;
    float xy_distance;

    coil_quad_init(quad);
    ((struct FxL08BillboardQuad *)quad)->unk_78 = fx_tex0(texture);

    clamp_bits = ((unsigned long)clamp_setting << 2) | 0x0000008000000040UL;
    ((struct FxL08BillboardQuad *)quad)->clamp_bits = clamp_bits;
    ((struct FxL08BillboardQuad *)quad)->unk_80 = 0x0000FF9000000260UL;

    rgba = (unsigned int)color + ((unsigned int)opacity << 24);
    ((struct FxL08BillboardQuad *)quad)->color = rgba;
    ((struct FxL08BillboardQuad *)quad)->rgba3 = rgba;
    ((struct FxL08BillboardQuad *)quad)->rgba2 = rgba;
    ((struct FxL08BillboardQuad *)quad)->rgba = rgba;
    ((struct FxL08BillboardQuad *)quad)->unk_70 = 0;

    ((struct FxL08BillboardQuad *)quad)->unk_DC = 0;
    yaw = fast_atan2(game_camera[0x140 / 4] - position->target_0.x,
                                game_camera[0x144 / 4] - position->target_0.y);
    ((struct FxL08BillboardQuad *)quad)->yaw = yaw;

    xy_distance = vec_distance_xy(position, &game_camera[0x140 / 4]);
    pitch = fast_atan2(xy_distance, game_camera[0x148 / 4] - position->target_0.z);
    ((struct FxL08BillboardQuad *)quad)->roll = roll;
    ((struct FxL08BillboardQuad *)quad)->unk_D4 = -pitch;

    matrix_from_angles((f32 *)(quad + 0x90), (f32 *)(quad + 0xD0));
    ((struct FxL08BillboardQuad *)quad)->target_0_x = position->target_0.x;
    ((struct FxL08BillboardQuad *)quad)->target_0_y = position->target_0.y;
    ((struct FxL08BillboardQuad *)quad)->target_0_z = position->target_0.z;
    ((struct FxL08BillboardQuad *)quad)->unk_CC = 1.0f;
    matrix_scale_rows((f32 *)quad, scale);
    fx_quad_draw((FxQuadPacket *)quad, (f32 *)(quad + 0x90), 0);
}
/* localdecomp:end func_L01_0030DAD0 */

/* localdecomp:start func_L01_0030DC38 */
typedef struct { vu0_v4 vertices[4]; u32 colors[4]; vu0_v4 uv[2]; unsigned long zero,texture,alpha,mode; } CoilRayPacket;
extern vu0_v4 camera_position;
/* Draws one lightning ray from start to end as two camera-facing quads, a blue one of texture 47
   and a white one of texture 48, half as wide at the far end; alpha fades it and scroll offsets
   the texture. */
void coil_ball_rays(vu0_v4 *start, vu0_v4 *end, s32 unused2, s32 alpha, s32 unused4, s32 clamp_setting, f32 width, f32 unused13, f32 scroll) {
    extern long fx_tex0(s32);
    extern void coil_quad_init(struct CoilQuadRecord *);
    extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
    CoilRayPacket blue_quad,white_quad;
    vu0_v4 basis[4];
    vu0_v4 blue_width,white_width;
    u32 color;
    blue_quad.texture=fx_tex0(47);
    blue_quad.alpha=0xFF9000000260UL;
    alpha<<=24;
    color=alpha+0x800000;
    blue_quad.colors[3]=0x800000;
    blue_quad.colors[2]=0x800000;
    blue_quad.colors[1]=color;
    blue_quad.colors[0]=color;
    blue_quad.mode=((unsigned long)clamp_setting<<2)|0x8000000040UL;
    blue_quad.zero=0;
    white_quad.texture=fx_tex0(48);
    white_quad.alpha=0xFF9000000260UL;
    white_quad.mode=0x8000000048UL;
    alpha+=0xffffff;
    color=alpha;
    white_quad.colors[3]=0x800000;
    white_quad.colors[1]=color;
    white_quad.colors[2]=0x800000;
    white_quad.colors[0]=color;
    white_quad.zero=0;
    *(vu0_q *)&blue_width=0;
    *(vu0_q *)&white_width=0;
    blue_width.w=1.0f;
    white_width.w=1.0f;
    blue_width.z=width;
    white_width.z=width;
    coil_quad_init(&blue_quad);
    coil_quad_init(&white_quad);
    blue_quad.uv[0].x=scroll;
    blue_quad.uv[0].y=0.0f;
    blue_quad.uv[0].z=scroll;
    blue_quad.uv[0].w=1.0f;
    blue_quad.uv[1].x=scroll+1.0f;
    blue_quad.uv[1].y=0.0f;
    blue_quad.uv[1].z=scroll+1.0f;
    blue_quad.uv[1].w=1.0f;
    white_quad.uv[0].x=scroll;
    white_quad.uv[0].y=0.0f;
    white_quad.uv[0].z=scroll;
    white_quad.uv[0].w=1.0f;
    white_quad.uv[1].x=scroll+1.0f;
    white_quad.uv[1].y=0.0f;
    white_quad.uv[1].z=scroll+1.0f;
    white_quad.uv[1].w=1.0f;
    vec_sub_ba(&basis[0],end,start);
    vec_set_length((struct CoilLightningRays *)&basis[0],(struct CoilLightningRays *)&basis[0],1.0f);
    vec_sub_ba(&basis[1],&camera_position,start);
    vec3_cross((f32 *)&basis[2],(f32 *)&basis[1],(f32 *)&basis[0]);
    vec_set_length((struct CoilLightningRays *)&basis[2],(struct CoilLightningRays *)&basis[2],1.0f);
    vec3_cross((f32 *)&basis[1],(f32 *)&basis[0],(f32 *)&basis[2]);
    basis[3]=*start;
    blue_quad.vertices[0]=blue_width;
    white_quad.vertices[0]=white_width;
    vec_scale((f32 *)&blue_quad.vertices[1],(f32 *)&blue_quad.vertices[0],-1.0f);
    vec_scale((f32 *)&white_quad.vertices[1],(f32 *)&white_quad.vertices[0],-1.0f);
    vec4_transform(&blue_quad.vertices[0],&blue_quad.vertices[0],basis);
    vec4_transform(&blue_quad.vertices[1],&blue_quad.vertices[1],basis);
    vec4_transform(&white_quad.vertices[0],&white_quad.vertices[0],basis);
    vec4_transform(&white_quad.vertices[1],&white_quad.vertices[1],basis);
    blue_width.z*=0.5f;
    white_width.z*=0.5f;
    basis[3]=*end;
    white_quad.vertices[2]=white_width;
    blue_quad.vertices[2]=blue_width;
    vec_scale((f32 *)&blue_quad.vertices[3],(f32 *)&blue_quad.vertices[2],-1.0f);
    vec_scale((f32 *)&white_quad.vertices[3],(f32 *)&white_quad.vertices[2],-1.0f);
    vec4_transform(&blue_quad.vertices[2],&blue_quad.vertices[2],basis);
    vec4_transform(&blue_quad.vertices[3],&blue_quad.vertices[3],basis);
    vec4_transform(&white_quad.vertices[2],&white_quad.vertices[2],basis);
    vec4_transform(&white_quad.vertices[3],&white_quad.vertices[3],basis);
    fx_quad_draw((FxQuadPacket *)&blue_quad,0,0);
    fx_quad_draw((FxQuadPacket *)&white_quad,0,0);
}
/* localdecomp:end func_L01_0030DC38 */

/* localdecomp:start func_L01_0030DF88 */
#include "vu0.h"
/* Builds 24 points along one coil arc's cubic, moves each 0.075 units in a random direction and
   draws them as a 25-point strip, with alpha 64 to 128 when arc+0x88 is at least 8, else 0 to
   64. */
void coil_arc_strip_draw(u8 *ball, struct CoilArc *arc) {

    extern f32 rand_range(f32, f32);
    extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    extern s32 rand_int(s32, s32);
    extern void coil_arc_draw(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[25];
    vu0_v4 control0, control1, jitter;
    s32 i;
    for (i = 0; i < 24; i++) {
        control0 = arc->arc;
        control1 = arc->control;
        vec_add_ab(&control0, &control0, &arc->unk_20);
        vec_add_ba(&control1, &control1, &arc->position);
        coil_arc_cubic((f32 *)&points[i], &arc->unk_20.x, &arc->position.x, (f32 *)&control0, (f32 *)&control1, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = rand_range(-0.1f, 0.1f);
        jitter.y = rand_range(-0.1f, 0.1f);
        jitter.z = rand_range(-0.1f, 0.1f);
        vec_set_length((struct CoilLightningRays *)&jitter, (struct CoilLightningRays *)&jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (arc->unk_88 >= 8) {
        coil_arc_draw(ball, rand_int(64, 128), points, 25);
    } else {
        coil_arc_draw(ball, rand_int(0, 64), points, 25);
    }
}
/* localdecomp:end func_L01_0030DF88 */

/* localdecomp:start func_L01_0030E158 */
/* Sets points[count - 1] by stepping from points[count - 2] by the same amount as from
   points[count - 3], extending a strip of points by one. */
void coil_strip_extrapolate(vu0_v4 *points, s32 count) {
    vu0_v4 step;
    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0030E158 */

/* localdecomp:start func_L01_0030E198 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} CoilArcPacket;
/* Draws an arc through points[0..count) as two camera-facing ribbons, a grey core and a wider
   blue glow at a third of the alpha, with random widths each call and the glow's u advancing
   along the strip. */
void coil_arc_draw(u8 *owner, s32 alpha, vu0_v4 *points, s32 count) {
    extern long fx_tex0(s32);
    extern f32 rand_range(f32, f32);
    extern void coil_strip_extrapolate(vu0_v4 *, s32);
    extern void coil_quad_init(struct CoilQuadRecord *);
    extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
    CoilArcPacket core, glow;
    vu0_v4 basis[4];
    vu0_v4 core_width, glow_width;
    s32 i;
    u32 glow_color;
    f32 u0, u1, k;
    core.texture = fx_tex0(43);
    core.tag80 = 0xFF9000000260L;
    core.tag88 = ((unsigned long)alpha << 32) | 0x68;
    core.tag70 = 0;
    core.color[1] = 0x7FAFAFAF;
    core.color[0] = 0x7FAFAFAF;
    i = 1;
    glow.texture = fx_tex0(43);
    glow.tag88 = ((unsigned long)(alpha / 3) << 32) | 0x68;
    glow.tag80 = 0xFF9000000260L;
    glow_color = 0x80FF0000U;
    glow.color[1] = glow_color;
    glow.color[0] = glow_color;
    glow.tag70 = 0;
    *(vu0_q *)&core_width = 0;
    *(vu0_q *)&glow_width = 0;
    core_width.w = 1.0f;
    glow_width.w = 1.0f;
    core_width.z = rand_range(0.02f, 0.1f);
    glow_width.z = rand_range(0.15f, 0.3f);
    coil_strip_extrapolate(points, count);
    coil_quad_init((u8 *)&core);
    coil_quad_init((u8 *)&glow);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    vec_sub_ba(&basis[0], &points[1], &points[0]);
    vec_set_length((struct CoilLightningRays *)&basis[0], (struct CoilLightningRays *)&basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, &points[0]);
    vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
    vec_set_length((struct CoilLightningRays *)&basis[2], (struct CoilLightningRays *)&basis[2], 1.0f);
    vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
    basis[3] = points[0];
    core.v[0] = core_width;
    vec_scale((f32 *)&core.v[1], (f32 *)&core.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], basis);
    vec4_transform(&core.v[1], &core.v[1], basis);
    glow.v[0] = glow_width;
    vec_scale((f32 *)&glow.v[1], (f32 *)&glow.v[0], -1.0f);
    vec4_transform(&glow.v[0], &glow.v[0], basis);
    vec4_transform(&glow.v[1], &glow.v[1], basis);
    for (; i < count - 1; i++) {
        core.v[2] = core_width;
        vec_scale((f32 *)&core.v[3], (f32 *)&core.v[2], -1.0f);
        glow.v[2] = glow_width;
        vec_scale((f32 *)&glow.v[3], (f32 *)&glow.v[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        vec_set_length((struct CoilLightningRays *)&basis[0], (struct CoilLightningRays *)&basis[0], 1.0f);
        vec_sub_ab(&basis[1], &camera_position, &points[i]);
        vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
        vec_set_length((struct CoilLightningRays *)&basis[2], (struct CoilLightningRays *)&basis[2], 1.0f);
        vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
        basis[3] = *(&points[i]);
        vec4_transform(&core.v[2], &core.v[2], basis);
        vec4_transform(&core.v[3], &core.v[3], basis);
        vec4_transform(&glow.v[2], &glow.v[2], basis);
        vec4_transform(&glow.v[3], &glow.v[3], basis);
        core.color[2] = core.color[3] = 0x7FAFAFAF;
        glow.color[2] = glow.color[3] = glow_color;
        k = 0.33f;
        fx_quad_draw((FxQuadPacket *)&core, 0, 0);
        fx_quad_draw((FxQuadPacket *)&glow, 0, 0);
        u0 = (f32)i * k;
        u1 = u0 + k;
        if (u0 >= 1.0f) { u0 -= 1.0f; u1 -= 1.0f; }
        glow.uv[0][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[1][0] = u0;
        glow.uv[3][0] = u1;
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
}
/* localdecomp:end func_L01_0030E198 */
