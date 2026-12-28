#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_003856B0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003856B0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} N90BulletFizzleState;

/* Sprays embers towards the camera side where an N90 bullet fizzles out: five, or two once it has
   bounced twice or more. */
void n90_bullet_fizzle_us(struct Moby *obj, vu0_v4 *pos) {
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(vu0_v4 *, f32, f32, f32);
    extern void particle_spawn_ember_us(vu0_v4 *, vu0_v4 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 delta, velocity, origin;
    N90BulletFizzleState *state;
    f32 angle;
    s32 count;
    s32 i;
    state = obj->pvar;
    vec_sub_ab(&delta, &D_L01_001E2A40_003856B0, pos);
    angle = fast_atan2_us(delta.x, delta.y);
    count = 2;
    if (state->unk_3C <= 1) {
        count = 5;
    }
    for (i = 0; i < count; i++) {
        f32 speed = rand_range_us(0.5f, 1.0f);
        s32 type = (s32)rand_range_signed_us(1.0f, 2.0f);
        f32 spread;
        f32 yaw;
        f32 duration;
        duration = rand_range_us(0.05f, 0.2f) * 210000.0f;
        spread = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(angle, yaw);
        dir_from_angles_us(&velocity, speed * NTSC_FRAME_TIME, yaw, spread);
        origin.x = pos->x + rand_range_signed_us(0.0f, 0.1f);
        origin.y = pos->y + rand_range_signed_us(0.0f, 0.1f);
        origin.z = pos->z + rand_range_signed_us(0.0f, 0.1f);
        duration = rand_range_us(0.05f, 0.2f) * 210000.0f;
        particle_spawn_ember_us(&origin, &velocity, 30, 127, 0x7F7F7F, type, duration, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L01_003856B0 */
