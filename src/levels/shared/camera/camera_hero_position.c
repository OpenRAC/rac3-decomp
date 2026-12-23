#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/camera/camera_hero_position.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[1120];
} Ent1120;
typedef int q128 __attribute__((mode(TI)));
typedef struct { u8 pad[0x120]; f32 x120[3]; } SpringFollowData;
typedef struct { u8 pad[0x70]; SpringFollowData *x70; } SpringCameraObject;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraCurrentView;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraClaimView;
typedef struct {
    u8 pad[28];
    u8 *p1C;
} CameraClaimRecord;
typedef struct {
    u8 pad[80];
    u8 *p;
    u8 pad2[1120 - 84];
} CameraTurnSlot;
typedef struct {
    u8 pad[588];
    s32 v;
    u8 pad2[1120 - 592];
} CameraRequestView;
typedef int s128_003E8C50 __attribute__((mode(TI)));
typedef struct {
    u8 pad[512];
    u8 data[48];
    s128_003E8C50 q;
    u8 pad2[1120 - 576];
} CameraSavedPoseView;
typedef struct {
    u8 pad[56];
    u8 a38[4];
    u8 a3C[4];
} LookRestoreFlags;
typedef struct {
    u8 pad[28];
    LookRestoreFlags *p;
} CameraInstancePvarsEntry;
typedef struct {
    u8 pad[48];
    s128_003E8C50 q30;
    u8 pad2[112 - 64];
    s32 *f70;
    u8 pad3[10];
    s16 h7E;
    u8 pad4[4];
    s16 h84;
    u8 pad5[14];
    s32 f94;
} CameraObject;
typedef int u128_3E8D18 __attribute__((mode(TI)));
typedef struct { u8 pad[0x200]; u8 x200[0x30]; u128_3E8D18 x230; u8 pad240[0x2A0 - 0x240]; s16 x2A0; u8 pad2A2[0x2C0 - 0x2A2]; f32 x2C0; u8 pad2C4[1120 - 0x2C4]; } CameraLookBlendView;
typedef struct { u8 pad[0x25E5]; u8 x25E5; } LookHeroView;
typedef struct { u8 pad[0x30]; u128_3E8D18 x30; u8 pad40[0x94 - 0x40]; s32 x94; } LookCameraPoseView;
typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[672 - 296];
    s16 h2A0;
    u8 b2A2;
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} CameraBlendRates;
typedef int u128_003E94A0 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } CameraScriptedPositionView;
typedef int u128_003E9510 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } CameraScriptedAnglesView;

typedef struct {
    u8 pad[0x70];
    u8 *x70;
    u8 pad2[0x86 - 0x74];
    s16 h86;
} ArmSweepCamera;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    u8 pad20[4];
    f32 f24;
} CameraStickState;
typedef struct {
    u8 pad00[0x134];
    f32 *p134;
} CameraStickHeroView;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} CameraStickStats;
typedef struct {
    s32 v;
    u8 pad[0x1C];
} CameraOptionRow;

typedef struct {
    u8 pad0[0x24C];
    s32 x24C;
    u8 pad1[0x2A0 - 0x250];
    s16 h2A0;
    u8 pad2[0x2A3 - 0x2A2];
    u8 b2A3;
    u8 pad3[0x2B8 - 0x2A4];
    f32 f2B8;
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    f32 f2CC;
    u8 pad4[1120 - 0x2D0];
} CameraLookEndView;

LINKER_REMNANT("asm/levels", func_L01_003E3930);

/* localdecomp:start func_L01_003E3938 */
#include "vu0.h"
typedef struct { vu0_v4 velocity, anchor; s32 timer; u8 pad24[8]; s32 x2C; u8 *owner; } StickingBeaconVars;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 position; vu0_v4 spare; vu0_v4 normal; } StickingBeaconCollResult;
typedef struct { u8 pad[0xD4]; u8 *pD4; } StickingBeaconTextureView;
extern StickingBeaconCollResult coll_result[1];
extern StickingBeaconTextureView particle_type_textures[1];
typedef struct { u8 pad[0x25C0]; u8 *body_moby; } StickingBeaconHeroRef;
extern StickingBeaconHeroRef hero;
__asm__(".extern D_001A4BE0, 16");
extern f32 sticking_beacon_spin_degrees;
extern u32 D_L01_001DF64C, D_L01_001DF650;
__asm__(".extern D_L01_001DF648, 4");
__asm__(".extern D_L01_001DF64C, 4");
__asm__(".extern D_L01_001DF650, 4");
/* Update of a thrown moby that sticks where it lands. In flight it falls, spins and collides
   (the hero excluded); hitting surface type 0, 1 or 11 (probably water) on the way down makes a
   splash and removes it. Once stuck it follows the moby it hit and draws a beam, and it emits
   sparkles throughout. */
void moby_sticking_beacon_update(u8 *moby) {
    extern s32 timer_tick(void *);
    extern void moby_anim_cut(void *, s32, s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 collision_hit_material(void);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void particle_spawn_falling(void *, void *, s32, s32);
    extern void func_L01_003506B8(void);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void matrix_to_angles(void *, void *);
    extern f32 rand_range_signed(f32, f32);
    extern void moby_point_position(void *, s32, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void moby_sticking_beacon_draw_beam(u8 *);
    vu0_v4 point, vector, a, b, c, normal;
    StickingBeaconVars *vars = *(StickingBeaconVars **)(moby + 0x68);
    u8 *ratchet, *particle;
    s32 material, i, j, life, spin, joint, next_joint, sparkle_life;
    f32 angle, speed;
    if (moby[0x20] == 0) {
        if (timer_tick(&vars->timer)) {
            func_L01_003506B8();
            return;
        }
        moby_anim_cut(moby, 0, 0);
        *(u128_t *)&point = *(u128_t *)(moby + 0x10);
        projectile_curve_update(vars->x2C, vars, 0);
        projectile_gravity(moby + 0x10, vars, 0.0044f);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(vars)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(qa));
        }
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), sticking_beacon_spin_degrees * 0.017453292f);
        *(s32 *)(hero.body_moby + 0x98) = 0;

        if (coll_sphere_push(moby + 0x10, 0, moby, 0.2f)) {
            u8 *h = hero.body_moby;
            *(s32 *)(h + 0x98) = *(s32 *)(*(u8 **)(h + 0x24) + 0x10);
            material = collision_hit_material();
            if (((u32)material < 2 || material == 11) && vars->velocity.z < 0.0f) {
                qzero(&vars->velocity);
                vars->velocity.z = -0.030000001f;
                vector.x = *(f32 *)(moby + 0x10);
                vector.y = *(f32 *)(moby + 0x14);
                vector.z = coll_result[0].position.z;
                {
                    u8 *q = fx_ring_spawn_level(&vector, 3, 2.0f, 1.025f);
                    if (q != 0) q[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    angle = rand_angle();
                    speed = rand_range(0.0f, 0.060000002f);
                    a.x = fast_cos(angle) * speed;
                    a.y = fast_sin(angle) * speed;
                    a.z = rand_range(0.060000002f, 0.13000001f);
                    life = rand_int(90, 120);
                    particle_spawn_falling(&vector, &a, rand_below(2), life);
                }
                func_L01_003506B8();
                return;
            }
            if (coll_result[0].hit != 0) {
                vars->owner = coll_result[0].hit;
                *(u128_t *)&vars->anchor = *(u128_t *)(vars->owner + 0x10);
            }
            {
            f32 *pn = (f32 *)&normal;
            f32 *pb = (f32 *)&b;
            *(u128_t *)(moby + 0x10) = *(u128_t *)&coll_result[0].position;
            vec_scale(pn, (f32 *)&coll_result[0].normal, 0.0009765625f);
            vec_set_length(pn, pn, 1.0f);
            vec3_cross((f32 *)&c, (f32 *)(moby + 0xC0), pn);
            vec_set_length((f32 *)&c, (f32 *)&c, 1.0f);
            vec3_cross(pb, pn, (f32 *)&c);
            matrix_to_angles(pb, moby + 0xF0);
            }
            moby[0x20] = 1;
        }
        ratchet = hero.body_moby;
        *(s32 *)(ratchet + 0x98) = *(s32 *)(*(u8 **)(ratchet + 0x24) + 0x10);
    }
    for (j = 0; j < 1; j++) {
        spin = rand_range_signed(2.0f, 5.0f);
        joint = rand_int(1, 3);
        next_joint = joint + 1;
        if (joint == 3) next_joint = 1;
        moby_point_position(moby, joint, &a);
        moby_point_position(moby, next_joint, &b);
        vec3_lerp(&point, &a, &b, rand_range(0.0f, 1.0f));
        *(u128_t *)&c = *(u128_t *)&point;
        c.z += 1.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&vector)) : "m"(*(vu0_v4 *)(&c)), "m"(*(vu0_v4 *)(&point)) : "vf1", "vf2");
        vec_set_length((f32 *)&vector, (f32 *)&vector, rand_range(1.5f, 2.0f) * 0.020000001415610313f);
        sparkle_life = (rand_int(10, 15) * 5 + 2) / 6;
        particle_spawn_sprite(&point, &vector, sparkle_life, D_L01_001DF64C, spin, 0x7F, 0x7F, 46200.0f, 4200.0f, -0.0012f, 1);
        spin = -(spin * 2);
        sparkle_life = (rand_int(10, 15) * 5 + 2) / 6;
        particle = particle_spawn_sprite(&point, &vector, sparkle_life, D_L01_001DF650, spin, 0x30, 0x30, 184800.0f, 8400.0f, -0.0012f, 0);
        if (particle != 0) particle[2] = particle_type_textures[0].pD4[0];
    }
    if (moby[0x20] == 1) {
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.6f;
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 8);
        if (moby[0x60] & 2) *(s32 *)(moby + 0x48) = 0;
        if (vars->owner != 0) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&point)) : "m"(*(vu0_v4 *)(vars->owner + 0x10)), "m"(*(vu0_v4 *)(&vars->anchor)) : "vf1", "vf2");
            *(u128_t *)&vars->anchor = *(u128_t *)(vars->owner + 0x10);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "m"(*(vu0_v4 *)(moby + 0x10)), "m"(*(vu0_v4 *)(&point)) : "vf1", "vf2");
        }
        draw_callback_add(moby_sticking_beacon_draw_beam, moby);
    }
}
/* localdecomp:end func_L01_003E3938 */

/* localdecomp:start func_L01_003E3F08 */
#include "vu0.h"
extern void gravity_up(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Draw callback: draws a scrolling beam from the moby 1.9 units along the level's up. */
void moby_sticking_beacon_draw_beam(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 beam_end;
    vu0_v4 beam_start;

    if (vars != 0) {
        *(f32 *)(vars + 0x28) -= 0.021f;
        if (*(f32 *)(vars + 0x28) <= -8.0f) {
            *(f32 *)(vars + 0x28) += 8.0f;
        }
        gravity_up(moby + 0x10, &beam_end);
        vec_scale(&beam_end, &beam_end, 1.9f);
        vec_add_ba(&beam_end, moby + 0x10, &beam_end);
        beam_start = *(vu0_v4 *)(moby + 0x10);
        fx_beam(&beam_start, &beam_end, 0x1A, 1, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40, 0.55f, 1.0f, *(f32 *)(vars + 0x28));
    }
}
/* localdecomp:end func_L01_003E3F08 */

/* localdecomp:start func_L01_003E4008 */
extern void moby_remove();
 
/* Removes a moby; the arguments are passed straight on to moby_remove. */
void func_L01_003E4008(void) {
    moby_remove();
}
/* localdecomp:end func_L01_003E4008 */

/* localdecomp:start func_L01_003E4028 */
extern Ent1120 camera_player_hero_position[];

/* Copies the hero's position, from the camera record of the player whose index is at
   camera+0x94, to out. */
void camera_hero_position(u8 *camera, u128_t *out) {
    *out = *(u128_t *)&camera_player_hero_position[*(s32 *)(camera + 148)];
}
/* localdecomp:end func_L01_003E4028 */

/* localdecomp:start func_L01_003E4050 */
#include "vu0.h"
typedef vu0_v4 Vec_003E4050;
extern u8 *sphere_table_veldin;
extern Vec_003E4050 coll_resolved_position[];
/* Looks for a camera collision shape holding the point (with the given margin). If there is one,
   writes the contact on its bounding sphere to `coll_resolved_position` - 1 and the point pushed out by
   the margin to `coll_resolved_position`, and returns 1; else returns 0. */
s32 camera_collider_push(q128 *position, f32 margin) {
    extern s32 camera_collider_at(q128 *, f32);
    extern f32 vec_length(f32 *);
    extern void vec_scale(void *, void *, f32);
    struct { q128 copy; Vec_003E4050 delta; } local;
    u8 *collider;
    u8 *shape;
    f32 radius, inverse;
    local.copy = *position;
    collider = (u8 *)camera_collider_at(&local.copy, margin);
    if (collider) {
        shape = sphere_table_veldin + (*(s32 *)(collider + 0x14) << 7);
        vec_sub_ba(&local.delta, position, shape + 0x30);
        radius = vec_length((f32 *)shape);
        inverse = 1.0f / vec_length((f32 *)&local.delta);
        vec_scale(coll_resolved_position, &local.delta, (radius + margin) * inverse);
        vec_scale(coll_resolved_position - 1, &local.delta, radius * inverse);
        vec_add_ba(coll_resolved_position, coll_resolved_position, shape + 0x30);
        vec_add_ba(coll_resolved_position - 1, coll_resolved_position - 1, shape + 0x30);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E4050 */

/* localdecomp:start func_L01_003E4168 */
extern s32 camera_collider_at(q128 *, f32);

/* Returns 1 if a camera collision shape holds the point, with no margin. */
s32 point_in_camera_collider(q128 *point) {
    q128 copy = *point;
    return camera_collider_at(&copy, 0.0f) != 0;
}
/* localdecomp:end func_L01_003E4168 */

/* localdecomp:start func_L01_003E4198 */
#include "vu0.h"

extern u128_t coll_hit_point_l01;
extern void fe_func_0038CE20(void *, void *, f32);
extern int fe_func_003D3CB0(void *, void *, int, int, int);

/* Finds the ground under the hero. Writes his position when on the ground, or lowered by his
   height above it; when that height is 30 or more, or mode is 0, casts a ray 30 units down
   instead. Returns 1, or 0 when the ray hit (out is the hit point), or -1 when it missed (out is
   his position). */
s32 camera_ground_below(u8 *record, void *out_ptr, s32 mode) {
    u128_t *out = out_ptr;
    vu0_v4 position;
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    vu0_v4 offset;
    u8 *hero_info = record + 0x150;
    f32 ground_clearance;

    if (*(s16 *)(hero_info + 0x120) == 0) {
        camera_hero_position(*(u8 **)(record + 0x50), out);
    } else {
    camera_hero_position(*(u8 **)(record + 0x50), (u128_t *)&position);
    ground_clearance = *(f32 *)(hero_info + 0x114);
    if (30.0f <= ground_clearance || mode == 0) {
        fe_func_0038CE20(&offset, record + 0x90, 0.2f);
        vec_add_ab(&ray_start, &position, &offset);
        fe_func_0038CE20(&offset, record + 0x90, -30.0f);
        vec_add_ab(&ray_end, &position, &offset);
        if (fe_func_003D3CB0(&ray_start, &ray_end, 0x12, *(s32 *)(hero_info + 0xF0), 0)) {
            *out = coll_hit_point_l01;
            return 0;
        }
        *out = *(u128_t *)&position;
        return -1;
    }
    fe_func_0038CE20(&ray_start, record + 0x90, -ground_clearance);
    vec_add_ab(out, &position, &ray_start);
    }
    return 1;
}
/* localdecomp:end func_L01_003E4198 */

/* localdecomp:start func_L01_003E42E8 */
#include "vu0.h"
extern CameraCurrentView camera_transform[];
/* Resets the camera's follow data to the ground under the hero: splits that point into
   horizontal and height parts, places the look points above it and clears the vertical mode,
   blend and velocity values. */
void camera_follow_reset(u8 *camera) {
    extern s32 camera_ground_below(u8 *, void *, s32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    vu0_v4 ground, height_part, offset;
    u8 *follow = *(u8 **)(camera + 0x70);
    CameraCurrentView *record = &camera_transform[*(s32 *)(camera + 0x94)];
    u8 *vertical = follow + 0x60;
    u8 *look_data = follow + 0x180;
    vu0_v4 *up;
    vu0_v4 *forward = (vu0_v4 *)((u8 *)record + 0x80);
    camera_ground_below((u8 *)record, &ground, 0);
    up = (vu0_v4 *)((u8 *)record + 0x90);
    {
        f32 dot = vec3_dot((f32 *)&ground, (f32 *)up);
        vec_scale(&height_part, up, dot);
    }
    vec_sub_ba((vu0_v4 *)(follow + 0x60), &ground, &height_part);
    *(vu0_q *)(follow + 0x70) = *(vu0_q *)&height_part;
    vec_add_ba((vu0_v4 *)(follow + 0x60), (vu0_v4 *)(follow + 0x60), (vu0_v4 *)(follow + 0x70));
    vec_scale(&offset, forward, *(f32 *)(vertical + 0xD0));
    vec_add_ba((vu0_v4 *)(follow + 0xA0), &offset, (vu0_v4 *)(follow + 0x60));
    vec_add_ba((vu0_v4 *)(follow + 0x110), &offset, (vu0_v4 *)(follow + 0x60));
    qzero(follow + 0x120);
    *(f32 *)(vertical + 0xE8) = 1.0f;
    vertical[0xE5] = 0;
    *(s16 *)(vertical + 0xE6) = 0;
    vertical[0xE4] = 0;
    qzero(follow + 0xF0);
    qzero(follow + 0x100);
    *(vu0_q *)(follow + 0xC0) = *(vu0_q *)(follow + 0x60);
    vec_scale(&offset, forward, *(f32 *)(look_data + 0x30));
    vec_add_ba((vu0_v4 *)(follow + 0xB0), &offset, (vu0_v4 *)(follow + 0x60));
}
/* localdecomp:end func_L01_003E42E8 */

/* localdecomp:start func_L01_003E4428 */
#include "vu0.h"
/* vu0_s_003E4428: 128-bit struct with TImode, so "m" operands are TImode MEMs (per-offset stack deps) */
typedef struct { vu0_q q; } CameraVu0Quad;

/* lqc2 / sqc2 with a TImode (vu0_s_003E4428) or BLKmode (vu0_v4) memory operand */
static __inline__ vu0_q vec_load_003E4428(void *s) { vu0_q q; __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(CameraVu0Quad *)s)); return q; }
static __inline__ vu0_q vec_load_v_003E4428(void *s) { vu0_q q; __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s)); return q; }
static __inline__ void vec_store_003E4428(void *d, vu0_q q) { __asm__("sqc2 %1, %0" : "=m"(*(CameraVu0Quad *)d) : "j"(q)); }
static __inline__ void vec_store_v_003E4428(void *d, vu0_q q) { __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(q)); }

/* vec_add_lr_003E4428(): x + *b, b loaded and added in one statement; x listed twice so the result takes its register */
static __inline__ vu0_q vec_add_lr_003E4428(vu0_q x, void *b) {
    vu0_q t, r;
    __asm__("lqc2 %1, %3\n\tvadd.xyz %0, %2, %1" : "=j"(r), "=&j"(t) : "j"(x), "m"(*(vu0_v4 *)b), "j"(x));
    return r;
}

/* vec_sub_bs_003E4428(): d = a - b, b loaded first, result in a's register */
static __inline__ void vec_sub_bs_003E4428(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(CameraVu0Quad *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(CameraVu0Quad *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(CameraVu0Quad *)d) : "j"(qa));
}

/* vec_sub_n_003E4428(): d = a - b, a loaded first, result in a new value */
static __inline__ void vec_sub_n_003E4428(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(CameraVu0Quad *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(CameraVu0Quad *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(CameraVu0Quad *)d) : "j"(qr));
}

extern Ent1120 camera_view_blocks[];
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);

/* Returns the signed angle, in radians, between the camera's view axis and the line to a point
   look_height above the hero, measured in the camera's vertical plane; positive is toward the
   camera's up. */
f32 camera_head_angle(u8 *camera, f32 look_height) {
    vu0_v4 pos, head, to_head, side_part, c40, c50;
    u8 *track = (u8 *)&camera_view_blocks[*(s32 *)(camera + 0x94)];
    f32 dot, len, angle;

    camera_hero_position(camera, (u128_t *)&pos);
    vec_scale(&head, track + 0x20, look_height);
    {
        vu0_q qp = vec_load_003E4428(&pos);
        vu0_q qf = vec_load_003E4428(&head);
        vec_store_003E4428(&c50, qp);
        vec_store_v_003E4428(&c40, vec_load_v_003E4428(camera + 0x30));
        qf = vec_add_lr_003E4428(qf, &c50);
        vec_store_v_003E4428(&head, qf);
    }
    vec_sub_bs_003E4428(&to_head, &head, &c40);
    dot = vec3_dot(&to_head, camera + 0x10);
    vec_scale(&side_part, camera + 0x10, dot);
    vec_sub_n_003E4428(&to_head, &to_head, &side_part);
    dot = vec3_dot(&to_head, camera);
    len = vec_length(&to_head);
    if (len == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - fast_asin(dot / len);
    if (vec3_dot(&to_head, camera + 0x20) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
/* localdecomp:end func_L01_003E4428 */

/* localdecomp:start func_L01_003E4580 */
#include "vu0.h"
typedef union { u128_t q; f32 f[4]; } CameraCarryVector;
typedef struct { u8 bytes[0xC0]; } Memory_003E4580;
typedef struct { u8 p0[0x30]; CameraCarryVector pos; u8 p40[0x30]; u8 *follow; u8 p74[0x20]; s32 player; } CameraCarryObject;

extern CameraCurrentView camera_transform[];
extern s32 level_custom_gravity;
/* Carries the camera and its follow points along with a move of the hero, such as a moving
   platform's. While he stands on one, a rise of the ground is added to the move; in hero states
   11 and 12 the horizontal part is replaced by his tracked horizontal movement. */
void camera_platform_ride(CameraCarryObject *camera,CameraCarryVector *move) {
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *,void *,f32);
    CameraCarryVector delta,vertical_move,correction,horizontal_move,old_position,correction_copy;
    u8 *vertical,*hero_info,*record,*track,*follow,*platform;
    f32 platform_rise, dot;
    CameraCarryVector *dv=&delta;
    *dv=*move;
    record=(u8 *)&camera_transform[camera->player];
    follow=camera->follow;
    vertical=follow+0x60;
    hero_info=record+0x150;
    track=record+0x60;
    platform=*(u8 **)(hero_info+0xF8);
    if(platform && !level_custom_gravity) {
        s16 busy;
        do { busy=*(s16 *)(hero_info+0x124); } while(0);
        if(!busy) {
            if(platform==*(u8 **)(vertical+0x118)) {
                platform_rise=*(f32 *)(platform+0x18)-*(f32 *)(vertical+0x11C);
                if(0.0f<platform_rise) {
                    if(dv->f[2]<platform_rise) dv->f[2]=platform_rise;
                }
            } else *(u8 **)(vertical+0x118)=platform;
            *(f32 *)(vertical+0x11C)=*(f32 *)(*(u8 **)(hero_info+0xF8)+0x18);
        } else *(s32 *)(vertical+0x118)=0;
    } else *(s32 *)(vertical+0x118)=0;
    {
        vu0_q a, b, c, t;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(camera->pos));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*dv));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*dv));
        __asm__("sqc2 %1, %0" : "=m"(camera->pos) : "j"(b));
        __asm__("lqc2 %0, %1" : "=j"(t) : "m"(*(CameraCarryVector *)(vertical + 0x60)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(t));
        __asm__("sqc2 %1, %0" : "=m"(*(CameraCarryVector *)(vertical + 0x60)) : "j"(c));
    }
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(vertical)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(vertical+0xB0)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(vertical+0x30)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(follow)) : "m"(*dv) : "vf1","vf2");
    dot=vec3_dot(dv->f,(f32 *)(track+0x30));
    vec_scale(&vertical_move,track+0x30,dot);
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(vertical+0x10)) : "m"(vertical_move) : "vf1","vf2");
    if(!*(s16 *)(hero_info+0x124) && (!*(u8 **)(hero_info+0xF8) || *(s16 *)(*(u8 **)(hero_info+0xF8)+0xAA)!=0x22D || *(s32 *)(record+0x454)>=26))
        *(f32 *)(camera->follow+0x200)=dv->f[3];
    if((u32)(*(s32 *)(hero_info+0x100)-11)<2) {
        u8 *follow_data=camera->follow;
        *(s16 *)(follow_data+0x10)=0;
        vec_scale(&correction,track+0x80,*(f32 *)(track+0xA4));
        dot=vec3_dot((f32 *)(track+0x30),dv->f);
        vec_scale(&horizontal_move,track+0x30,dot);
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf2,$vf2,$vf1\n\tlqc2 $vf1,%3\n\tsqc2 $vf1,%1\n\tsqc2 $vf2,%0" : "+m"(horizontal_move),"=m"(old_position) : "m"(*dv),"m"(camera->pos) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(correction) : "m"(horizontal_move) : "vf1","vf2");
        __asm__("lqc2 $vf1,%2\n\tlqc2 $vf2,%2\n\tsqc2 $vf1,%0\n\tlqc2 $vf1,%3\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%1" : "=m"(correction_copy),"=m"(camera->pos) : "m"(correction),"m"(old_position) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvadd.xyz $vf1,$vf2,$vf1\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(vertical+0x60)) : "m"(correction_copy) : "vf1","vf2");
        __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(vertical)) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(vertical+0xB0)) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%0\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(follow_data)) : "m"(correction) : "vf1","vf2");
    }
}
/* localdecomp:end func_L01_003E4580 */

/* localdecomp:start func_L01_003E4828 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 camera_ground_below(u8 *, void *, s32);

/* Computes the target of a timed camera rise: the height part, along the hero's up, of the point
   height units above the ground under him (or above the hero himself when from_ground is 0). */
void camera_rise_target(CameraCurrentView *record, q128 *target, f32 height, s32 from_ground) {
    u8 *bytes = (u8 *)record;
    u8 *track = bytes + 0x60;
    vu0_q points[2];
    vec_scale(&points[0], bytes + 0x80, height);
    if (from_ground != 0) {
        camera_ground_below(bytes, &points[1], 1);
    } else {
        camera_hero_position(*(u8 **)(bytes + 0x50), &points[1]);
    }
    vec_add_ab(&points[0], &points[0], &points[1]);
    vec_scale(target, track + 0x30, vec3_dot(track + 0x30, &points[0]));
}
/* localdecomp:end func_L01_003E4828 */

/* localdecomp:start func_L01_003E48D8 */
typedef int q128_3E48D8 __attribute__((mode(TI)));

/* CameraFollow from +0x60 */
typedef struct {
    u8 pad0[0x10];
    q128_3E48D8 height;         /* +0x70: the follow point's height, set by the mode */
    q128_3E48D8 height_start;   /* +0x80: the height when a timed rise starts */
    q128_3E48D8 rise_target;    /* +0x90 */
    u8 pad40[0xE4 - 0x40];
    u8 mode;                    /* +0x144: the vertical mode, 0-11 */
    u8 old_mode;                /* +0x145: and the one it blends from */
    s16 blend_frames;           /* +0x146: the blend only changes the spring of a third point */
    f32 blend_rate;
    f32 rise_rate;              /* +0x14C: a timed rise's step, 1 / its frames */
    f32 rise_height;
    s16 rise_frames;            /* +0x154: also the frames mode 10 waits */
    u8 padF6;
    u8 rise_tick;               /* +0x157 */
} CameraVerticalState;

typedef struct {
    u8 pad0[0x20];
    s16 view_ease_frames;       /* the view direction eases back over these frames */
    u8 pad22[0x44 - 0x22];
    f32 view_ease_rate;
    u8 pad48[0x60 - 0x48];
    CameraVerticalState v;
} CameraVerticalFollow;

typedef struct {
    q128_3E48D8 position;
    u8 pad10[0x40 - 0x10];
    q128_3E48D8 view_from;
    u8 pad50[0x70 - 0x50];
    CameraVerticalFollow *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} CameraVerticalObject;

typedef struct {
    u8 pad0[0x104];
    f32 right_y;
} CameraVerticalPadView;

typedef struct {
    u8 pad0[0x100];
    s32 state;                  /* the hero's state and state type (2 fall, 4 jump, 30 jet) */
    s32 type;
    u8 pad108[0x120 - 0x108];
    s16 air_frames;
    u8 pad122[0x126 - 0x122];
    s16 strafe_active;
    u8 pad128[0x12A - 0x128];
    u8 past_apex;
    u8 pad12B[0x134 - 0x12B];
    CameraVerticalPadView *pad;
} CameraVerticalHeroView;

__asm__(".extern D_L01_001DF67C, 4");
extern s32 camera_vertical_skip_frame;
extern CameraCurrentView camera_transform[];
extern void camera_rise_target(CameraCurrentView *entry, q128_3E48D8 *target, f32 height, s32 from_ground);
extern s32 timer_tick_short(u8 *);

/* camera_vertical_modes: the follow point's vertical mode (follow +0x144) by the hero's
   state: 1 falls, 2 jump hold, 3 heli (15), 5 rocket and double jump (13, 14), 6/7 flip (11),
   8 crouch flip (12), 9/10 jump attack (20); 3, 5, 6 and 7 are timed rises. */
void camera_vertical_modes(CameraVerticalObject *cam) {
    CameraVerticalFollow *follow = cam->follow;
    CameraVerticalState *vertical = &follow->v;
    CameraCurrentView *record = &camera_transform[cam->player];
    CameraVerticalHeroView *ratchet = (CameraVerticalHeroView *)((u8 *)record + 0x150);

    if (camera_vertical_skip_frame != 0) { /* skip one frame */
        camera_vertical_skip_frame = 0;
        return;
    }
    if (vertical->mode == 0) {
        if (ratchet->type == 2 || ratchet->type == 30) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 1;
            vertical->blend_frames = 10;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else if (ratchet->state == 15) {
            vertical->old_mode = vertical->mode;
            vertical->rise_tick = 0;
            vertical->mode = 3;
            vertical->rise_frames = 71;
            vertical->rise_rate = 1.0f / vertical->rise_frames;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            vertical->rise_height = 3.0f;
            camera_rise_target(record, &follow->v.rise_target, 3.0f, 1);
            follow->v.height_start = follow->v.height;
        } else if (ratchet->state == 12) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 8;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else if (ratchet->state == 11) {
            /* not while strafing with the right stick's y above 0.3 */
            if (ratchet->strafe_active == 0 || ratchet->pad->right_y <= 0.3f) {
                vertical->old_mode = vertical->mode;
                vertical->rise_tick = 0;
                vertical->mode = 6;
                vertical->rise_frames = 29;
                vertical->rise_rate = 1.0f / vertical->rise_frames;
                vertical->blend_frames = 30;
                vertical->blend_rate = 1.0f / vertical->blend_frames;
                vertical->rise_height = 1.0f;
                camera_rise_target(record, &follow->v.rise_target, 1.0f, 0);
                follow->v.height_start = follow->v.height;
            }
        } else if (ratchet->state == 13 || ratchet->state == 14) {
            vertical->old_mode = vertical->mode;
            vertical->rise_tick = 0;
            vertical->mode = 5;
            vertical->rise_frames = 37;
            vertical->rise_rate = 1.0f / vertical->rise_frames;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            vertical->rise_height = 3.5f;
            camera_rise_target(record, &follow->v.rise_target, 3.5f, 1);
            follow->v.height_start = follow->v.height;
        } else if (ratchet->type == 4) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 2;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        }
        return;
    }
    if (vertical->mode == 2 && (ratchet->state == 134 || ratchet->state == 95)) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 1;
        vertical->blend_frames = 10;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode != 9 && vertical->mode != 1 && ratchet->state == 20) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 9;
        vertical->blend_frames = 0;
        vertical->rise_tick = 0;
        vertical->rise_frames = 25;
        vertical->rise_rate = 1.0f / vertical->rise_frames;
        vertical->blend_rate = 1.0f;
        vertical->rise_height = 1.5f;
        camera_rise_target(record, &vertical->rise_target, 1.5f, 1);
        vertical->height_start = vertical->height;
        return;
    }
    if ((vertical->mode == 1 || vertical->mode == 2) && ratchet->type != 4 && ratchet->type != 2 && ratchet->type != 30 &&
        ratchet->state != 134) {
        vertical->mode = 0;
        vertical->blend_frames = 0;
        vertical->blend_rate = 1.0f;
        return;
    }
    if (vertical->mode == 7) { /* a flip's way back down */
        if (ratchet->past_apex == 0) {
            goto flip;
        }
        if (ratchet->type == 2) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 1;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            return;
        }
    }
    if (vertical->mode == 4 && ratchet->type != 4) {
        if (ratchet->type == 2) {
            vertical->old_mode = 4;
            vertical->mode = 1;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else {
            vertical->old_mode = 4;
            vertical->mode = 0;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        }
        return;
    }
    if (vertical->mode == 3 && ratchet->state == 11) {
    flip:
        vertical->old_mode = vertical->mode;
        vertical->rise_tick = 0;
        vertical->mode = 6;
        vertical->rise_frames = 29;
        vertical->rise_rate = 1.0f / vertical->rise_frames;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        vertical->rise_height = 1.0f;
        camera_rise_target(record, &vertical->rise_target, 1.0f, 1);
        vertical->height_start = vertical->height;
        return;
    }
    if (vertical->mode == 5 && ratchet->state == 12) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 8;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 8 && ratchet->state != 12) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 6 && ratchet->state != 11) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if ((vertical->mode == 3 || vertical->mode == 5) && ratchet->type != 4) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    /* a jump attack ends falling or after 46 frames off the ground */
    if ((vertical->mode == 9 && (ratchet->type == 2 || ratchet->air_frames >= 46)) ||
        (vertical->mode == 10 && (ratchet->type == 2 || ratchet->air_frames >= 46))) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 1;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        {
            CameraVerticalFollow *f = cam->follow;
            f->view_ease_frames = 75;
            f->view_ease_rate = 1.0f / f->view_ease_frames;
        }
        cam->view_from = cam->position;
        return;
    }
    if (vertical->mode == 9 && ratchet->state != 20) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 10;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 10 && timer_tick_short((u8 *)&vertical->rise_frames)) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
    }
}
/* localdecomp:end func_L01_003E48D8 */

/* localdecomp:start func_L01_003E4F20 */
#include "vu0.h"
extern s32 camera_up_tilt_hold_frames, camera_custom_gravity_hold_frames;
__asm__(".extern D_L01_001DF658, 4");
__asm__(".extern D_L01_001DF660, 4");
static __inline__ void vsubst_3E4F20(void *d, vu0_q a, vu0_q b) {
    __asm__("vsub.xyz %0, %1, %2" : "=j"(a) : "j"(a), "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(a));
}
extern s32 level_custom_gravity;
extern CameraCurrentView camera_transform[];
/* camera vertical follow step: per-frame update of the follow point's vertical motion
   (cam->follow + 0x60, mode byte +0xE4) from the hero's state; writes the follow point to *out */
void camera_follow_vertical(u8 *camera, u128_t *follow_point) {
    extern s32 camera_ground_below(u8 *, void *, s32);
    extern void camera_hero_position(u8 *, u128_t *);
    extern f32 camera_head_angle(u8 *, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    vu0_v4 ratchet_position, scratch;
    u8 *record = (u8 *)&camera_transform[*(s32 *)(camera + 0x94)];
    u8 *vertical = *(u8 **)(camera + 0x70) + 0x60;
    u8 *hero_info = record + 0x150;
    u8 *track = record + 0x60;
    u8 *up;
    s32 mode, flag, lim, n;
    f32 dot, a, b, ang;

    if (vec3_dot(record + 0x80, record + 0x90) < 0.99900001f || level_custom_gravity != 0) {
        vertical[0x10E] = 1;
        if (level_custom_gravity != 0) {
            vertical[0x10F] = (camera_custom_gravity_hold_frames * 5 + 2) / 6;
        } else {
            n = vertical[0x10F];
            if ((s8)vertical[0x10F] <= 0) {
                vertical[0x10F] = (camera_up_tilt_hold_frames * 5 + 2) / 6;
            } else {
                n += 2;
                vertical[0x10F] = n;
                lim = (camera_up_tilt_hold_frames * 5 + 2) / 6;
                if (lim < (s8)n) vertical[0x10F] = lim;
            }
        }
    }
    if (*(s16 *)(hero_info + 0x124) != 0 || level_custom_gravity != 0 ||
        (vertical[0x10E] != 0 && *(s16 *)(hero_info + 0x122) != 0)) {
        dot = vec3_dot(vertical, track + 0x30);
        vec_scale(vertical + 0x10, track + 0x30, dot);
        *(u128_t *)(vertical + 0x20) = *(u128_t *)(vertical + 0x10);
        *follow_point = *(u128_t *)(vertical + 0x10);
        mode = vertical[0xE4];
        if ((u32)(mode - 5) < 3 || mode == 3)
            camera_rise_target((CameraCurrentView *)record, (void *)(vertical + 0x30), 1.5f, 1);
    }
    up = track + 0x30;
    camera_hero_position(camera, (u128_t *)&ratchet_position);

    if (*(s32 *)(hero_info + 0x100) == 0x79) {
        dot = vec3_dot(vertical, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vertical)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        dot = vec3_dot(up, vertical + 0x60);
        vec_scale(follow_point, up, dot);
        *(u128_t *)(vertical + 0x10) = *follow_point;
        if (vertical[0xE4] != 0xB) {
            u8 *follow;
            vertical[0xE4] = 0xB;
            *(u128_t *)(camera + 0x40) = *(u128_t *)camera;
            follow = *(u8 **)(camera + 0x70);
            *(s16 *)(follow + 0x20) = 0x4B;
            *(f32 *)(follow + 0x44) = 0.013333334f;
        }
        return;
    }
    switch (vertical[0xE4]) {
    case 2:
        if (*(s32 *)(hero_info + 0x100) == 17 ||
            (hero_info[0x12A] != 0 && 0.2f < *(f32 *)(hero_info + 0x114) &&
             ((ang = camera_head_angle(camera, *(f32 *)(vertical + 0xD0))) < -0.01f || 1.57079637f < ang))) {
            vertical[0xE4] = 1;
            *(s16 *)(vertical + 0xE6) = 10;
            *(f32 *)(vertical + 0xE8) = 0.1f;
        }
        flag = 0;
        if (*(s16 *)(hero_info + 0x120) != 0 && (hero_info[0x12A] == 0 || *(s16 *)(hero_info + 0x128) >= 16)) {
            flag = 1;
        } else {
            if (camera_ground_below(record, &scratch, 1) != 1) {
                flag = 1;
            } else {
                a = vec3_dot(&scratch, up);
                b = vec_length(vertical + 0x10);
                if (a < b) flag = 1;
            }
        }
        if (flag) {
            *follow_point = *(u128_t *)(vertical + 0x10);
            dot = vec3_dot(&ratchet_position, up);
            vec_scale(&scratch, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&ratchet_position)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(vertical, qa, qb);
            }
        } else {
            camera_ground_below(record, &scratch, 1);
            dot = vec3_dot(&scratch, up);
            vec_scale(follow_point, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(vertical, qa, qb);
            }
        }
        break;
    case 3: case 5: case 6: case 7:
        vec3_lerp(vertical + 0x10, vertical + 0x30, vertical + 0x20, (f32)*(s16 *)(vertical + 0xF4) * *(f32 *)(vertical + 0xEC));
        if (vertical[0xF7] == 0) {
            if (coll_sphere_push(camera + 0x30, 18, 0, 0.2f)) {
                vertical[0xF7] = 1;
                *(u128_t *)(vertical + 0x30) = *(u128_t *)(vertical + 0x10);
            }
        }
        *follow_point = *(u128_t *)(vertical + 0x10);
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&ratchet_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        if (timer_tick_short(vertical + 0xF4)) {
            mode = vertical[0xE4];
            if (mode == 9) {
                u128_t q = *(u128_t *)(vertical + 0x10);
                vertical[0xE4] = 10;
                *(s16 *)(vertical + 0xF4) = 0x19;
                *(u128_t *)(vertical + 0x20) = q;
                vec_scale(&scratch, up, *(f32 *)(vertical + 0xF0));
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vertical + 0x20)));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                    vsubst_3E4F20(vertical + 0x30, qa, qb);
                }
            } else if (mode == 6) {
                u128_t old20 = *(u128_t *)(vertical + 0x20);
                u128_t cur10 = *(u128_t *)(vertical + 0x10);
                vertical[0xE4] = 7;
                *(s16 *)(vertical + 0xF4) = 0x1D;
                *(u128_t *)(vertical + 0x30) = old20;
                *(u128_t *)(vertical + 0x20) = cur10;
            } else {
                vertical[0xE4] = 4;
                *(s16 *)(vertical + 0xE6) = 20;
                *(f32 *)(vertical + 0xE8) = 0.05f;
            }
        }
        break;
    case 8:
        *follow_point = *(u128_t *)(vertical + 0x10);
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&ratchet_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    case 9: case 10:
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&ratchet_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        vec3_lerp(follow_point, follow_point, vertical + 0x20, 0.5f);
        break;
    default:
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&ratchet_position)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    }
}
/* localdecomp:end func_L01_003E4F20 */

/* localdecomp:start func_L01_003E5578 */
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
/* Moves each of the three components of value toward target with the camera's damped spring,
   keeping the per-axis speeds in the follow data at +0x120. */
void camera_spring_vec(SpringCameraObject *camera, f32 *value, f32 *target, f32 stiffness, f32 damping, f32 max_speed) {
    SpringFollowData *follow = camera->x70;
    value[0] = camera_spring(&follow->x120[0], value[0], target[0], stiffness, damping, max_speed);
    value[1] = camera_spring(&follow->x120[1], value[1], target[1], stiffness, damping, max_speed);
    value[2] = camera_spring(&follow->x120[2], value[2], target[2], stiffness, damping, max_speed);
}
/* localdecomp:end func_L01_003E5578 */
