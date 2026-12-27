#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"

typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} ActorClassTable;
typedef void (*Fn_335C70)(u8 *);

typedef void (*Callback_00335AD0)(u8 *, s32, s32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/moby_types.h"
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(vu0_v4 *out, f32 length, f32 yaw, f32 pitch);
extern f32 rand_range_signed_us(f32, f32);


/* localdecomp:start func_L01_00337BD8 */
#include "vu0.h"
extern struct CollResult coll_result_us;
extern vu0_v4 coll_hit_point_us_l01;
extern vu0_v4 D_L01_001E2A40_00337BD8;
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_fire_streak(void *, void *);
extern void particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s16 unk_78;
} WrenchSparksVarsView2View;

/* Sprays 20 sparks from the last line test's hit point, angled back towards the camera, then 10
   small flashes around it, and adds a spark burst when the swing is the jump attack. Purely
   visual. */
void wrench_sparks_us(struct Moby *m)
{
    vu0_v4 velocity;
    vu0_v4 at;
    f32 angle, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    struct CollResult *state;

    vec_sub_ab(&velocity, &D_L01_001E2A40_00337BD8, &coll_hit_point_us_l01);
    angle = -fast_atan2_us(vec_length_xy_us(&velocity), velocity.z);
    fast_atan2_us(velocity.x, velocity.y);
    for (i = 0; i < 20; i++) {
        zero = 0.0f;
        spread = 3.1415927f;
        pitch = angle_add_us(rand_range_signed_us(zero, spread), angle);
        yaw = angle_add_us(rand_range_signed_us(zero, spread), angle);
        dir_from_angles_us(&velocity, 0.2f, yaw, pitch);
        vec_scale_us(&at, &velocity, rand_range_us(1.0f, 3.0f));
        vec_add_ab(&at, &at, &coll_hit_point_us_l01);
        particle_spawn_fire_streak(&at, &velocity);
    }
    state = &coll_result_us;
    for (i = 0; i < 10; i++) {
        zero2 = 0.0f;
        jitter = 0.1f;
        spread = 3.1415927f;
        at.x = state->pos.x + rand_range_signed_us(zero2, jitter);
        at.y = state->pos.y + rand_range_signed_us(zero2, jitter);
        at.z = state->pos.z + rand_range_signed_us(zero2, jitter);
        pitch = angle_add_us(rand_range_signed_us(zero2, spread), angle);
        yaw = angle_add_us(rand_range_signed_us(zero2, spread), angle);
        dir_from_angles_us(&velocity, 0.05f, yaw, pitch);
        particle_spawn_trailing_spark(&at, &velocity, 0x4F007FFF, 0x1FFFFFFF, rand_int_us(10, 20), 1, 20000.0f);
    }
    if (((WrenchSparksVarsView2View *)m->pvar)->unk_78 == 40) wrench_spark_burst_us(&coll_hit_point_us_l01, 10);
}
/* localdecomp:end func_L01_00337BD8 */
