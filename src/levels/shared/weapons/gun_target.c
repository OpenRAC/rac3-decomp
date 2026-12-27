#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/gun_target.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00450BB0 */
typedef struct {
    u8 b[16];
} GunSkipClasses;

extern struct Hero hero_00450BB0;
extern GunSkipClasses gun_target_skip_classes;
extern struct DamageRecord *moby_damage_record(u8 *moby);
extern u8 *gun_aim_target(void *from, void *aim, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch,
                             f32 near_yaw, Vec4f *at, s32 a3, s32 t0, s32 t1, s32 kind,
                             GunSkipClasses *skip, s32 s0, s32 s8, s32 s10);

/*
 * The gun's target: the live lock-on target, else none in the lock-strafe camera, else
 * gun_aim_target's pick (never the classes listed at 0x1D7C30). `kind` comes after the cone's
 * floats (it is still the third integer argument).
 */
u8 *gun_target(void *from, void *aim, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch, f32 near_yaw, s32 kind) {
    struct Hero *ratchet = &hero_00450BB0;
    u8 *target = ratchet->lockon_target;
    GunSkipClasses skip;
    Vec4f at;

    if (target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
        struct DamageRecord *health = moby_damage_record(target);
        if (health != 0 && 0.0f < health->health) return ratchet->lockon_target;
    }
    skip = gun_target_skip_classes;
    if (hero_00450BB0.look_cam_mode == 1) return 0;
    return gun_aim_target(from, aim, far_yaw, far_pitch, range, near_pitch, near_yaw, &at, 0, 0, 0, kind, &skip, 1, -1, 0);
}
/* localdecomp:end func_L01_00450BB0 */

/* localdecomp:start func_L01_00450D20 */
extern struct Hero hero;
extern void vec_scale(void *, void *, f32);
extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);

/* Picks the gun's target as seen from 0.75 along the hero moby's up axis above the hero's
   position. The floats are the cone and range passed on to gun_target. */
u8 *gun_target_from_hero(void *aim, s32 kind, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch, f32 near_yaw) {
    vu0_v4 from;
    struct Hero *ratchet = &hero;
    vec_scale(&from, &ratchet->body_moby->matrix[2], 0.75f);
    vec_add_ab(&from, &ratchet->pos, &from);
    return gun_target(&from, aim, far_yaw, far_pitch, range, near_pitch, near_yaw, kind);
}
/* localdecomp:end func_L01_00450D20 */

/* localdecomp:start func_L01_00450DE8 */
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);

/* Gives in out the world position of the point (x, y, z) in the moby's frame. */
void moby_point_local(struct Moby *moby, f32 *out, f32 x, f32 y, f32 z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vec_rotate_by_matrix(out, out, moby->matrix);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L01_00450DE8 */

LINKER_REMNANT("asm/levels", func_L01_00450E40);

/* localdecomp:start func_L01_00450E48 */

/* Turns the offset (x, y, z) by the moby's matrix and adds it to the vector in out. */
void moby_add_local_offset(struct Moby *moby, f32 *out, f32 x, f32 y, f32 z) {
    vu0_v4 offset;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    vec_rotate_by_matrix(&offset.x, &offset.x, moby->matrix);
    vec_add_ab(out, out, &offset);
}
/* localdecomp:end func_L01_00450E48 */
