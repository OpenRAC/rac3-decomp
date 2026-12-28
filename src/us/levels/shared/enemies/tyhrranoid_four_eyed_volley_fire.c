#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/shared_enemies_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_four_eyed_volley_fire` in
 * src/levels/shared/enemies/tyhrranoid_aim_joint.c: 60 Hz step (1/60.0f against 0.02f).
 */
/* localdecomp:start func_L13_003AD5D0 */
#include "vu0.h"

__asm__(".extern D_L13_001DE7F8, 4");
__asm__(".extern D_L13_001DE7F4, 4");
extern f32 tyhrranoid_volley_aim_cone_us;
extern f32 tyhrranoid_volley_shot_speed_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void tyhrranoid_four_eyed_shot_spawn_us(void *, void *, void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);

/* On level 16 it holds fire if the line back through the muzzle is blocked. */
void tyhrranoid_four_eyed_volley_fire_us(struct Moby *self) {
    vu0_v4 m[4];
    vu0_v4 d;
    vu0_v4 e;
    struct TyhrranoidFourEyedRecord *t;
    f32 pitch;
    f32 yaw;
    f32 base;
    f32 lim;
    s32 flags;

    t = self->pvar;
    moby_joint_matrix_us(self, 2, m);
    vec_sub_ba(&d, &t->target_info.position, &m[3]);
    base = fast_atan2_us(vec_length_xy_us(&m[0]), m[0].z);
    pitch = angle_sub_us(fast_atan2_us(vec_length_xy_us(&d), d.z), base);
    lim = tyhrranoid_volley_aim_cone_us * DEG_TO_RAD(1.0f);
    if (lim < pitch) {
        pitch = lim;
    } else if (pitch < -lim) {
        pitch = -lim;
    }
    pitch = angle_add_us(pitch, base);
    base = fast_atan2_us(m[0].x, m[0].y);
    yaw = angle_sub_us(fast_atan2_us(d.x, d.y), base);
    lim = tyhrranoid_volley_aim_cone_us * DEG_TO_RAD(1.0f);
    if (lim < yaw) {
        yaw = lim;
    } else if (yaw < -lim) {
        yaw = -lim;
    }
    yaw = angle_add_us(yaw, base);
    dir_from_angles_us(&d, tyhrranoid_volley_shot_speed_us * NTSC_FRAME_TIME, yaw, pitch);
    flags = 0x08000001;
    if (t->damage.infected) {
        flags = 0x08010001;
    }
    vec_set_length_us(&e, m, -1.0f);
    vec_add_ab(&e, &e, &m[3]);
    if (coll_line_us(&e, &m[3], 0x12, self, 0) == 0 || level_current_us != 0x10) {
        tyhrranoid_four_eyed_shot_spawn_us(self, &m[3], &d, t->damage.damage, flags);
    }
}
/* localdecomp:end func_L13_003AD5D0 */
