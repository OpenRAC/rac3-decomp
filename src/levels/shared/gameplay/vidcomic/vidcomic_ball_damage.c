#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

typedef struct {
    GatlingVec4 v;
    u8 *attacker;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 unk_1C;
    s32 unk_20;
} VidcomicDamageRecord;

/* localdecomp:start func_L30_0034CB68 */
extern void damage_record_init(VidcomicDamageRecord *s, struct Moby *o, GatlingVec4 *pos, s32 a3, s32 a4, f32 f);
extern void moby_point_position(u8 *a0, s32 a1, vu0_q *a2);
extern s32 ball_damage(vu0_q *a0, s32 a1, u8 *a2, s32 a3, f32 f12);
extern void vidcomic_damage_targets(u8 *a0, vu0_q *a1, u8 *a2, s32 a3);
/* Builds a damage record for the attacker and applies ball damage at the given joint, or at the
   given position (the moby's own when none), then reports any hits. */
void vidcomic_ball_damage(struct Moby *attacker, s32 push, s32 kind_flag, s32 joint, vu0_q *position, s32 kind, f32 damage, f32 radius) {
    vu0_q record[3];
    vu0_q center;
    s32 hit_count;
    ((void (*)(vu0_q *attacker, u8 *push, s32 kind_flag, s32 joint, s32 position, f32 damage))damage_record_init)(record, attacker, push, kind_flag, kind, damage);
    if (joint < 0) {
        if (position != 0) {
            center = *position;
        } else {
            center = *(vu0_q *)&attacker->position;
        }
    } else {
        moby_point_position((u8 *)attacker, joint, &center);
    }
    hit_count = ball_damage(&center, 0, (u8 *)attacker, 0, radius);
    if (hit_count != 0) {
        vidcomic_damage_targets((u8 *)attacker, record, &attacker->position, hit_count);
    }
}
/* localdecomp:end func_L30_0034CB68 */

/* localdecomp:start func_L30_0034CC28 */


extern void vec_set_length(VidcomicDamageRecord *, VidcomicDamageRecord *, f32);

/* Fills a damage record: attacker, hit flags chosen by the two kind arguments, amount,
   normalized push direction and the attacker's class. */
void damage_record_init(VidcomicDamageRecord *record, struct Moby *attacker, GatlingVec4 *push, s32 kind, s32 kind_flag, f32 amount) {
    record->attacker = attacker;
    if (kind != 0) {
        record->flags = 0x1000001;
        if (kind_flag != 0) {
            record->flags = 0x1020001;
        }
    } else {
        record->flags = 0x1010000;
    }
    record->unk_1C = amount;
    record->unk_20 = 1;
    record->v.q = push->q;
    vec_set_length(record, record, 1.0f);
    record->v.f[3] = 5627.9248046875f;
    record->unk_18 = 3;
    record->unk_19 = 2;
    record->oclass = attacker->oclass;
}
/* localdecomp:end func_L30_0034CC28 */

/* localdecomp:start func_L30_0034CCD0 */

extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gives the x and z limits of a cuboid from its two opposite corners transformed by its matrix
   and position. Any output pointer may be 0. */
void cuboid_xz_bounds(struct CameraBoomCollideCam *cuboid, f32 *x_min, f32 *x_max, f32 *z_min, f32 *z_max) {
    vu0_v4 hi, lo, pos;

    if (cuboid != 0) {
        hi.x = 1.0f;
        hi.y = 1.0f;
        hi.z = 1.0f;
        lo.x = -1.0f;
        lo.y = -1.0f;
        lo.z = -1.0f;
        vec_rotate_by_matrix(&hi, &hi, cuboid);
        vec_rotate_by_matrix(&lo, &lo, cuboid);
        __asm__ __volatile__(
            "lqc2 $vf1, %3\n"
            "lqc2 $vf2, %1\n"
            "sqc2 $vf1, %2\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "sqc2 $vf2, %1\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(hi), "+m"(lo), "=m"(pos)
            : "m"(cuboid->unk_30));
        if (x_min != 0) {
            *x_min = lo.x;
        }
        if (x_max != 0) {
            *x_max = hi.x;
        }
        if (z_min != 0) {
            *z_min = lo.z;
        }
        if (z_max != 0) {
            *z_max = hi.z;
        }
    }
}
/* localdecomp:end func_L30_0034CCD0 */

/* localdecomp:start func_L30_0034CDC0 */

extern struct VidcomicCamera vidcomic_camera;
extern f32 hero_position_y __attribute__((section(".data")));
extern f32 vidcomic_view_half_width_ratio __attribute__((section(".data")));
extern f32 vidcomic_view_half_height_ratio __attribute__((section(".data")));

/* Gives the left, right, bottom and top edges of the vid-comic camera's view at the hero's
   depth, scaled by s. Any output pointer may be 0. */
void vidcomic_view_bounds(f32 scale, f32 *left, f32 *right, f32 *bottom, f32 *top) {
    f32 depth = hero_position_y - vidcomic_camera.y;

    if (left != 0) {
        *left = vidcomic_camera.x - scale * vidcomic_view_half_width_ratio * depth;
    }
    if (right != 0) {
        *right = vidcomic_camera.x + scale * vidcomic_view_half_width_ratio * depth;
    }
    if (bottom != 0) {
        *bottom = vidcomic_camera.z - scale * vidcomic_view_half_height_ratio * depth;
    }
    if (top != 0) {
        *top = vidcomic_camera.z + scale * vidcomic_view_half_height_ratio * depth;
    }
}
/* localdecomp:end func_L30_0034CDC0 */
