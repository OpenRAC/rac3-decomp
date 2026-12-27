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
#include "pvars/shared_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/camera_types.h"
#include "structs/particle.h"

typedef struct {
    /* 0x000 */ u8 pad[0x120];
    /* 0x120 */ f32 unk_120[3];
} SpringFollowData;
typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ SpringFollowData *follow;
} SpringCameraObject;


LINKER_REMNANT("asm/levels", func_L01_003E3930);

/* localdecomp:start func_L01_003E3938 */
#include "vu0.h"
extern struct CollResult coll_result[1];
extern struct ParticleTypeTextures particle_type_textures[1];
extern struct Hero hero;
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
void moby_sticking_beacon_update(struct Moby *moby) {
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
    extern void fade_object_remove(void);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void matrix_to_angles(void *, void *);
    extern f32 rand_range_signed(f32, f32);
    extern void moby_point_position(void *, s32, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void moby_sticking_beacon_draw_beam(struct Moby *);
    vu0_v4 point, vector, a, b, c, normal;
    struct MobyStickingBeaconVars *vars = moby->pvar;
    struct MobyStickingBeaconRatchet *ratchet; struct Particle *particle;
    s32 material, i, j, life, spin, joint, next_joint, sparkle_life;
    f32 angle, speed;
    if (moby->state == 0) {
        if (timer_tick(vars->unk_20)) {
            fade_object_remove();
            return;
        }
        moby_anim_cut(moby, 0, 0);
        point = moby->position;
        projectile_curve_update(vars->unk_2C, vars, 0);
        projectile_gravity(&moby->position, vars, 0.0044f);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(vars->velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(qa));
        }
        moby->rotation.z = angle_add(moby->rotation.z, sticking_beacon_spin_degrees * 0.017453292f);
        hero.body_moby->collision = 0;

        if (coll_sphere_push(&moby->position, 0, moby, 0.2f)) {
            struct MobyStickingBeaconRecord *h = (struct MobyStickingBeaconRecord *)hero.body_moby;
            h->unk_98 = ((MobyStickingBeaconRecordUnk24 *)h->unk_24)->unk_10;
            material = collision_hit_material();
            if (((u32)material < 2 || material == 11) && vars->velocity.z < 0.0f) {
                qzero(&vars->velocity);
                vars->velocity.z = -0.030000001f;
                vector.x = moby->position.x;
                vector.y = moby->position.y;
                vector.z = coll_result[0].pos.z;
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
                fade_object_remove();
                return;
            }
            if (coll_result[0].moby != 0) {
                vars->owner = coll_result[0].moby;
                *(vu0_q *)&vars->anchor = ((MobyStickingBeaconVarsOwner *)vars->owner)->unk_10;
            }
            {
            f32 *pn = (f32 *)&normal;
            f32 *pb = (f32 *)&b;
            moby->position = coll_result[0].pos;
            vec_scale(pn, &coll_result[0].normal, 0.0009765625f);
            vec_set_length(pn, pn, 1.0f);
            vec3_cross((f32 *)&c, &moby->matrix[0].x, pn);
            vec_set_length((f32 *)&c, (f32 *)&c, 1.0f);
            vec3_cross(pb, pn, (f32 *)&c);
            matrix_to_angles(pb, &moby->rotation);
            }
            moby->state = 1;
        }
        ratchet = (struct MobyStickingBeaconRatchet *)hero.body_moby;
        ratchet->unk_98 = ((MobyStickingBeaconRatchetUnk24 *)ratchet->unk_24)->unk_10;
    }
    for (j = 0; j < 1; j++) {
        spin = rand_range_signed(2.0f, 5.0f);
        joint = rand_int(1, 3);
        next_joint = joint + 1;
        if (joint == 3) next_joint = 1;
        moby_point_position(moby, joint, &a);
        moby_point_position(moby, next_joint, &b);
        vec3_lerp(&point, &a, &b, rand_range(0.0f, 1.0f));
        c = point;
        c.z += 1.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)&vector) : "m"(*(vu0_v4 *)&c), "m"(*(vu0_v4 *)&point) : "vf1", "vf2");
        vec_set_length((f32 *)&vector, (f32 *)&vector, rand_range(1.5f, 2.0f) * 0.020000001415610313f);
        sparkle_life = (rand_int(10, 15) * 5 + 2) / 6;
        particle_spawn_sprite(&point, &vector, sparkle_life, D_L01_001DF64C, spin, 0x7F, 0x7F, 46200.0f, 4200.0f, -0.0012f, 1);
        spin = -(spin * 2);
        sparkle_life = (rand_int(10, 15) * 5 + 2) / 6;
        particle = particle_spawn_sprite(&point, &vector, sparkle_life, D_L01_001DF650, spin, 0x30, 0x30, 184800.0f, 8400.0f, -0.0012f, 0);
        if (particle != 0) particle->texture = particle_type_textures[0].texture[0];
    }
    if (moby->state == 1) {
        moby->scale = moby->pclass->scale * 1.6f;
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
        if (moby->anim_flags & 2) *(s32 *)&moby->anim_speed = 0;
        if (vars->owner != 0) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)&point) : "m"(*(vu0_v4 *)&((MobyStickingBeaconVarsOwner *)vars->owner)->unk_10), "m"(vars->anchor) : "vf1", "vf2");
            *(vu0_q *)&vars->anchor = ((MobyStickingBeaconVarsOwner *)vars->owner)->unk_10;
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(moby->position) : "m"(moby->position), "m"(*(vu0_v4 *)&point) : "vf1", "vf2");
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
void moby_sticking_beacon_draw_beam(struct Moby *moby) {
    struct MobyStickingBeaconDrawBeamVars *vars = moby->pvar;
    vu0_v4 beam_end;
    vu0_v4 beam_start;

    if (vars != 0) {
        vars->unk_28 -= 0.021f;
        if (vars->unk_28 <= -8.0f) {
            vars->unk_28 += 8.0f;
        }
        gravity_up(&moby->position, &beam_end);
        vec_scale(&beam_end, &beam_end, 1.9f);
        vec_add_ba(&beam_end, &moby->position, &beam_end);
        beam_start = moby->position;
        fx_beam(&beam_start, &beam_end, 0x1A, 1, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40, 0.55f, 1.0f, vars->unk_28);
    }
}
/* localdecomp:end func_L01_003E3F08 */

/* localdecomp:start func_L01_003E4008 */
extern void moby_remove();
 
/* Removes a moby; the arguments are passed straight on to moby_remove. */
void moby_remove_forward(void) {
    moby_remove();
}
/* localdecomp:end func_L01_003E4008 */

/* localdecomp:start func_L01_003E4028 */
extern struct CameraViewBlocks camera_player_hero_position[];

/* Copies the hero's position, from the camera record of the player whose index is at
   camera+0x94, to out. */
void camera_hero_position(struct Camera *camera, vu0_q *out) {
    *out = *(vu0_q *)&camera_player_hero_position[camera->camera_transform_index];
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
s32 camera_collider_push(vu0_q *position, f32 margin) {
    extern s32 camera_collider_at(vu0_q *, f32);
    extern f32 vec_length(f32 *);
    extern void vec_scale(void *, void *, f32);
    struct { vu0_q copy; Vec_003E4050 delta; } local;
    struct CameraColliderVolume *collider;
    u8 *shape;
    f32 radius, inverse;
    local.copy = *position;
    collider = (struct CameraColliderVolume *)camera_collider_at(&local.copy, margin);
    if (collider) {
        shape = sphere_table_veldin + (collider->cuboid_index << 7);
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
extern s32 camera_collider_at(vu0_q *, f32);

/* Returns 1 if a camera collision shape holds the point, with no margin. */
s32 point_in_camera_collider(vu0_q *point) {
    vu0_q copy = *point;
    return camera_collider_at(&copy, 0.0f) != 0;
}
/* localdecomp:end func_L01_003E4168 */

/* localdecomp:start func_L01_003E4198 */
#include "vu0.h"

extern vu0_q coll_hit_point_l01;
extern void vec_scale_front(void *, void *, f32);
extern int coll_line(void *, void *, int, int, int);

/* Finds the ground under the hero. Writes his position when on the ground, or lowered by his
   height above it; when that height is 30 or more, or mode is 0, casts a ray 30 units down
   instead. Returns 1, or 0 when the ray hit (out is the hit point), or -1 when it missed (out is
   his position). */
s32 camera_ground_below(struct CameraGroundBelowRecord *record, void *out_ptr, s32 mode) {
    vu0_q *out = out_ptr;
    vu0_v4 position;
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    vu0_v4 offset;
    struct CameraGroundBelowHeroInfo *hero_info = record->unk_150;
    f32 ground_clearance;

    if (hero_info->unk_120 == 0) {
        camera_hero_position(record->camera, out);
    } else {
    camera_hero_position(record->camera, (vu0_q *)&position);
    ground_clearance = hero_info->ground_clearance;
    if (30.0f <= ground_clearance || mode == 0) {
        vec_scale_front(&offset, record->unk_90, 0.2f);
        vec_add_ab(&ray_start, &position, &offset);
        vec_scale_front(&offset, record->unk_90, -30.0f);
        vec_add_ab(&ray_end, &position, &offset);
        if (coll_line(&ray_start, &ray_end, 0x12, hero_info->unk_F0, 0)) {
            *out = coll_hit_point_l01;
            return 0;
        }
        *out = *(vu0_q *)&position;
        return -1;
    }
    vec_scale_front(&ray_start, record->unk_90, -ground_clearance);
    vec_add_ab(out, &position, &ray_start);
    }
    return 1;
}
/* localdecomp:end func_L01_003E4198 */

/* localdecomp:start func_L01_003E42E8 */
#include "vu0.h"
extern struct CameraTransform camera_transform[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 scale;
} CameraHeroPositionLookData;

/* Resets the camera's follow data to the ground under the hero: splits that point into
   horizontal and height parts, places the look points above it and clears the vertical mode,
   blend and velocity values. */
void camera_follow_reset(struct CameraFollowCameraObj *camera) {
    extern s32 camera_ground_below(struct CameraGroundBelowRecord *, void *, s32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    vu0_v4 ground, height_part, offset;
    struct CameraFollowRecord *follow = camera->follow;
    struct CameraTransform *record = &camera_transform[camera->player];
    struct CameraFollowResetVertical *vertical = &follow->unk_60;
    CameraHeroPositionLookData *look_data = &follow->unk_130[80];
    vu0_v4 *up;
    vu0_v4 *forward = (vu0_v4 *)(record->unk_80);
    camera_ground_below(record, &ground, 0);
    up = (vu0_v4 *)&record->unk_90;
    {
        f32 dot = vec3_dot(&ground, up);
        vec_scale(&height_part, up, dot);
    }
    vec_sub_ba(&follow->unk_60, &ground, &height_part);
    follow->height_part = height_part;
    vec_add_ba(&follow->unk_60, &follow->unk_60, &follow->height_part);
    vec_scale(&offset, forward, vertical->scale);
    vec_add_ba(&follow->unk_A0, &offset, &follow->unk_60);
    vec_add_ba(&follow->unk_110, &offset, &follow->unk_60);
    qzero(&follow->unk_120);
    vertical->unk_E8 = 1.0f;
    vertical->unk_E5 = 0;
    vertical->unk_E6 = 0;
    vertical->unk_E4 = 0;
    qzero(&follow->unk_F0);
    qzero(&follow->unk_100);
    follow->unk_C0 = follow->unk_60;
    vec_scale(&offset, forward, look_data->scale);
    vec_add_ba(&follow->unk_B0, &offset, &follow->unk_60);
}
/* localdecomp:end func_L01_003E42E8 */

/* localdecomp:start func_L01_003E4428 */
#include "vu0.h"
/* vu0_s_003E4428: 128-bit struct with TImode, so "m" operands are TImode MEMs (per-offset stack deps) */
typedef struct {
    /* 0x00 */ vu0_q q;
} CameraVu0Quad;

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

extern struct CameraViewBlocks camera_view_blocks[];
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);

/* Returns the signed angle, in radians, between the camera's view axis and the line to a point
   look_height above the hero, measured in the camera's vertical plane; positive is toward the
   camera's up. */
f32 camera_head_angle(struct Camera *camera, f32 look_height) {
    vu0_v4 pos, head, to_head, side_part, c40, c50;
    u8 *track = (u8 *)&camera_view_blocks[camera->camera_transform_index];
    f32 dot, len, angle;

    camera_hero_position(camera, &pos);
    vec_scale(&head, track + 0x20, look_height);
    {
        vu0_q qp = vec_load_003E4428(&pos);
        vu0_q qf = vec_load_003E4428(&head);
        vec_store_003E4428(&c50, qp);
        vec_store_v_003E4428(&c40, vec_load_v_003E4428(&camera->target));
        qf = vec_add_lr_003E4428(qf, &c50);
        vec_store_v_003E4428(&head, qf);
    }
    vec_sub_bs_003E4428(&to_head, &head, &c40);
    dot = vec3_dot(&to_head, &camera->target2);
    vec_scale(&side_part, &camera->target2, dot);
    vec_sub_n_003E4428(&to_head, &to_head, &side_part);
    dot = vec3_dot(&to_head, camera);
    len = vec_length(&to_head);
    if (len == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - fast_asin(dot / len);
    if (vec3_dot(&to_head, &camera->target3) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
/* localdecomp:end func_L01_003E4428 */

/* localdecomp:start func_L01_003E4580 */
#include "vu0.h"

extern s32 level_custom_gravity;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 unk_10;
} CameraHeroPositionFollowData;


/* Carries the camera and its follow points along with a move of the hero, such as a moving
   platform's. While he stands on one, a rise of the ground is added to the move; in hero states
   11 and 12 the horizontal part is replaced by his tracked horizontal movement. */
void camera_platform_ride(CameraCarryObject *camera,CameraCarryVector *move) {
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *,void *,f32);
    CameraCarryVector delta,vertical_move,correction,horizontal_move,old_position,correction_copy;
    struct CameraPlatformRideVertical *vertical;
    struct CameraPlatformRideHeroInfo *hero_info;
    struct CameraGroundBelowRecord *record;
    struct CameraPlatformRideTrack *track;
    u8 *follow;
    struct CameraPlatformRidePlatform *platform;
    f32 platform_rise, dot;
    CameraCarryVector *dv=&delta;
    *dv=*move;
    record=(struct CameraGroundBelowRecord *)&camera_transform[camera->player];
    follow=camera->follow;
    vertical=follow+0x60;
    hero_info=(u8 *)record+0x150;
    track=(u8 *)record+0x60;
    platform=hero_info->platform;
    if(platform && !level_custom_gravity) {
        s16 busy;
        do { busy=hero_info->busy; } while(0);
        if(!busy) {
            if(platform==vertical->platform) {
                platform_rise=platform->unk_18-vertical->unk_11C;
                if(0.0f<platform_rise) {
                    if(dv->f[2]<platform_rise) dv->f[2]=platform_rise;
                }
            } else vertical->platform=platform;
            vertical->unk_11C=((struct CameraPlatformRidePlatform *)hero_info->platform)->unk_18;
        } else vertical->platform=0;
    } else vertical->platform=0;
    {
        vu0_q a, b, c, t;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(camera->pos));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*dv));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*dv));
        __asm__("sqc2 %1, %0" : "=m"(camera->pos) : "j"(b));
        __asm__("lqc2 %0, %1" : "=j"(t) : "m"(*(CameraCarryVector *)&vertical->unk_60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(t));
        __asm__("sqc2 %1, %0" : "=m"(*(CameraCarryVector *)&vertical->unk_60) : "j"(c));
    }
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_00) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_B0) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_30) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(follow)) : "m"(*dv) : "vf1","vf2");
    dot=vec3_dot(dv->f,&track->unk_30.x);
    vec_scale(&vertical_move,&track->unk_30,dot);
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_10) : "m"(vertical_move) : "vf1","vf2");
    if(!hero_info->busy && (!hero_info->platform || ((struct CameraPlatformRidePlatform *)hero_info->platform)->oclass!=0x22D || record->unk_454>=26))
        ((CameraCarryObjectFollow *)camera->follow)->unk_200=dv->f[3];
    if((u32)(hero_info->unk_100-11)<2) {
        CameraHeroPositionFollowData *follow_data=camera->follow;
        follow_data->unk_10=0;
        vec_scale(&correction,&track->unk_80,track->scale);
        dot=vec3_dot(&track->unk_30.x,dv->f);
        vec_scale(&horizontal_move,&track->unk_30,dot);
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf2,$vf2,$vf1\n\tlqc2 $vf1,%3\n\tsqc2 $vf1,%1\n\tsqc2 $vf2,%0" : "+m"(horizontal_move),"=m"(old_position) : "m"(*dv),"m"(camera->pos) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(correction) : "m"(horizontal_move) : "vf1","vf2");
        __asm__("lqc2 $vf1,%2\n\tlqc2 $vf2,%2\n\tsqc2 $vf1,%0\n\tlqc2 $vf1,%3\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%1" : "=m"(correction_copy),"=m"(camera->pos) : "m"(correction),"m"(old_position) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvadd.xyz $vf1,$vf2,$vf1\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_60) : "m"(correction_copy) : "vf1","vf2");
        __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_00) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)&vertical->unk_B0) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%0\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(follow_data)) : "m"(correction) : "vf1","vf2");
    }
}
/* localdecomp:end func_L01_003E4580 */

/* localdecomp:start func_L01_003E4828 */
#include "vu0.h"
extern s32 camera_ground_below(struct CameraGroundBelowRecord *, void *, s32);

/* Computes the target of a timed camera rise: the height part, along the hero's up, of the point
   height units above the ground under him (or above the hero himself when from_ground is 0). */
void camera_rise_target(struct CameraTransform *record, vu0_q *target, f32 height, s32 from_ground) {
    struct CameraGroundBelowRecord *bytes = record;
    u8 *track = bytes->unk_60;
    vu0_q points[2];
    vec_scale(&points[0], bytes->unk_80, height);
    if (from_ground != 0) {
        camera_ground_below(bytes, &points[1], 1);
    } else {
        camera_hero_position(bytes->camera, &points[1]);
    }
    vec_add_ab(&points[0], &points[0], &points[1]);
    vec_scale(target, track + 0x30, vec3_dot(track + 0x30, &points[0]));
}
/* localdecomp:end func_L01_003E4828 */

/* localdecomp:start func_L01_003E48D8 */

/* CameraFollow from +0x60 */


__asm__(".extern D_L01_001DF67C, 4");
extern s32 camera_vertical_skip_frame;
extern void camera_rise_target(struct CameraTransform *entry, vu0_q *target, f32 height, s32 from_ground);
extern s32 timer_tick_short(u8 *);

/*
 * The follow point's vertical mode (follow +0x144) by the hero's state: 1 falls, 2 jump hold, 3
 * heli (15), 5 rocket and double jump (13, 14), 6/7 flip (11), 8 crouch flip (12), 9/10 jump
 * attack (20); 3, 5, 6 and 7 are timed rises.
 */
void camera_vertical_modes(CameraVerticalObject *cam) {
    CameraVerticalFollow *follow = cam->follow;
    CameraVerticalState *vertical = &follow->v;
    struct CameraTransform *record = &camera_transform[cam->player];
    CameraVerticalHeroView *ratchet = (CameraVerticalHeroView *)(record->hero_data);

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
/* camera vertical follow step: per-frame update of the follow point's vertical motion
   (cam->follow + 0x60, mode byte +0xE4) from the hero's state; writes the follow point to *out */
void camera_follow_vertical(struct Camera *camera, vu0_q *follow_point) {
    extern s32 camera_ground_below(struct CameraGroundBelowRecord *, void *, s32);
    extern void camera_hero_position(struct Camera *, vu0_q *);
    extern f32 camera_head_angle(struct Camera *, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    vu0_v4 ratchet_position, scratch;
    u8 *record = (u8 *)&camera_transform[camera->camera_transform_index];
    struct Camera *vertical = (camera->follow + 0x60);
    struct CameraFollowVerticalHeroInfo2 *hero_info = (struct CameraFollowVerticalHeroInfo2 *)(record + 0x150);
    u8 *track = record + 0x60;
    u8 *up;
    s32 mode, flag, lim, n;
    f32 dot, a, b, ang;

    if (vec3_dot(record + 0x80, record + 0x90) < 0.99900001f || level_custom_gravity != 0) {
        vertical->unk_10E = 1;
        if (level_custom_gravity != 0) {
            vertical->lim = (camera_custom_gravity_hold_frames * 5 + 2) / 6;
        } else {
            n = vertical->lim;
            if ((s8)vertical->lim <= 0) {
                vertical->lim = (camera_up_tilt_hold_frames * 5 + 2) / 6;
            } else {
                n += 2;
                vertical->lim = n;
                lim = (camera_up_tilt_hold_frames * 5 + 2) / 6;
                if (lim < (s8)n) vertical->lim = lim;
            }
        }
    }
    if (hero_info->unk_124 != 0 || level_custom_gravity != 0 ||
        (vertical->unk_10E != 0 && hero_info->unk_122 != 0)) {
        dot = vec3_dot(vertical, track + 0x30);
        vec_scale(&vertical->target2, track + 0x30, dot);
        vertical->target3 = vertical->target2;
        *follow_point = *(vu0_q *)&vertical->target2;
        mode = vertical->state;
        if ((u32)(mode - 5) < 3 || mode == 3)
            camera_rise_target((struct CameraTransform *)record, (void *)&vertical->target, 1.5f, 1);
    }
    up = track + 0x30;
    camera_hero_position(camera, &ratchet_position);

    if (hero_info->state == 0x79) {
        dot = vec3_dot(vertical, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vertical)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        dot = vec3_dot(up, vertical->unk_60);
        vec_scale(follow_point, up, dot);
        *(vu0_q *)&vertical->target2 = *follow_point;
        if (vertical->state != 0xB) {
            struct CameraFollowVerticalFollow *follow;
            vertical->state = 0xB;
            *(vu0_q *)&camera->camera2 = *(vu0_q *)camera;
            follow = camera->follow;
            follow->view_ease_frames = 0x4B;
            follow->view_ease_rate = 0.013333334f;
        }
        return;
    }
    switch (vertical->state) {
    case 2:
        if (hero_info->state == 17 ||
            (hero_info->unk_12A != 0 && 0.2f < hero_info->unk_114 &&
             ((ang = camera_head_angle(camera, vertical->look_height)) < -0.01f || 1.57079637f < ang))) {
            vertical->state = 1;
            vertical->blend_frames = 10;
            vertical->blend_rate = 0.1f;
        }
        flag = 0;
        if (hero_info->unk_120 != 0 && (hero_info->unk_12A == 0 || hero_info->unk_128 >= 16)) {
            flag = 1;
        } else {
            if (camera_ground_below(record, &scratch, 1) != 1) {
                flag = 1;
            } else {
                a = vec3_dot(&scratch, up);
                b = vec_length(&vertical->target2);
                if (a < b) flag = 1;
            }
        }
        if (flag) {
            *follow_point = *(vu0_q *)&vertical->target2;
            dot = vec3_dot(&ratchet_position, up);
            vec_scale(&scratch, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&ratchet_position));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&scratch));
                vsubst_3E4F20(vertical, qa, qb);
            }
        } else {
            camera_ground_below(record, &scratch, 1);
            dot = vec3_dot(&scratch, up);
            vec_scale(follow_point, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&scratch));
                vsubst_3E4F20(vertical, qa, qb);
            }
        }
        break;
    case 3: case 5: case 6: case 7:
        vec3_lerp(&vertical->target2, &vertical->target, &vertical->target3, (f32)*(s16 *)&vertical->timer * vertical->rise_rate);
        if (vertical->rise_tick == 0) {
            if (coll_sphere_push(&camera->target, 18, 0, 0.2f)) {
                vertical->rise_tick = 1;
                vertical->target = vertical->target2;
            }
        }
        *follow_point = *(vu0_q *)&vertical->target2;
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&ratchet_position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&scratch));
            vsubst_3E4F20(vertical, qa, qb);
        }
        if (timer_tick_short(&vertical->timer)) {
            mode = vertical->state;
            if (mode == 9) {
                vu0_q q = *(vu0_q *)&vertical->target2;
                vertical->state = 10;
                vertical->timer = 0x19;
                *(vu0_q *)&vertical->target3 = q;
                vec_scale(&scratch, up, vertical->scale);
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(vertical->target3));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&scratch));
                    vsubst_3E4F20(&vertical->target, qa, qb);
                }
            } else if (mode == 6) {
                vu0_q old20 = *(vu0_q *)&vertical->target3;
                vu0_q cur10 = *(vu0_q *)&vertical->target2;
                vertical->state = 7;
                vertical->timer = 0x1D;
                *(vu0_q *)&vertical->target = old20;
                *(vu0_q *)&vertical->target3 = cur10;
            } else {
                vertical->state = 4;
                vertical->blend_frames = 20;
                vertical->blend_rate = 0.05f;
            }
        }
        break;
    case 8:
        *follow_point = *(vu0_q *)&vertical->target2;
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&ratchet_position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&scratch));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    case 9: case 10:
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&ratchet_position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        vec3_lerp(follow_point, follow_point, &vertical->target3, 0.5f);
        break;
    default:
        dot = vec3_dot(&ratchet_position, up);
        vec_scale(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&ratchet_position));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    }
}
/* localdecomp:end func_L01_003E4F20 */

/* localdecomp:start func_L01_003E5578 */
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
/*
 * Moves each of the three components of value toward target with the camera's damped spring,
 * keeping the per-axis speeds in the follow data.
 */
void camera_spring_vec(SpringCameraObject *camera, f32 *value, f32 *target, f32 stiffness, f32 damping, f32 max_speed) {
    SpringFollowData *follow = camera->follow;
    value[0] = camera_spring(&follow->unk_120[0], value[0], target[0], stiffness, damping, max_speed);
    value[1] = camera_spring(&follow->unk_120[1], value[1], target[1], stiffness, damping, max_speed);
    value[2] = camera_spring(&follow->unk_120[2], value[2], target[2], stiffness, damping, max_speed);
}
/* localdecomp:end func_L01_003E5578 */
