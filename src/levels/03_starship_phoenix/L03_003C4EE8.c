#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } V4_003B5710;

/* localdecomp:start func_L03_003C4EE8 */
extern u8 D_L03_001E2440[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void func_L03_003C4EE8(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    V4_003B5710 to_camera;
    V4_003B5710 up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    u8 *particle;
    vec_sub_ab(&to_camera, D_L03_001E2440, center);
    func_0038CF68(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    speed_scale = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = func_003824E0(0.5f, 2.0f);
        spin = func_00382468(2);
        if (!spin) spin--;
        angle = func_003824E0(-1.0471976f, 1.0471976f);
        func_0038D890(velocity, &to_camera, &up_axis, angle);
        func_0038CF68(velocity, velocity, func_003824E0(0.05f, 3.0f) * speed_scale);
        velocity[2] = func_003824E0(1.0f, 5.0f) * speed_scale;
        vec_add_ab(origin, center, camera_offset);
        center[0] += func_L01_00443A18(zero, 0.15f);
        center[1] += func_L01_00443A18(zero, 0.15f);
        center[2] += func_L01_00443A18(zero, 0.15f);
        particle = func_L01_0046B458(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C4EE8 */

/* localdecomp:start func_L03_003C5190 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } S_003C5190;
extern s32 D_L03_001DF4C0;
extern f32 D_L03_001DEDB4;
__asm__(".extern D_L03_001DEDB4, 4");
extern f32 D_L03_001DEDB8;
__asm__(".extern D_L03_001DEDB8, 4");
extern f32 D_L03_001DEDBC;
__asm__(".extern D_L03_001DEDBC, 4");
extern f32 D_L03_001DEDC0;
__asm__(".extern D_L03_001DEDC0, 4");
extern s32 D_L03_001DEDC4;
__asm__(".extern D_L03_001DEDC4, 4");
extern s32 D_L03_001DEDC8;
__asm__(".extern D_L03_001DEDC8, 4");
extern s32 D_L03_001DEDCC;
__asm__(".extern D_L03_001DEDCC, 4");
extern f32 D_L03_001DEDD0;
__asm__(".extern D_L03_001DEDD0, 4");
extern f32 D_L03_001DEDD4;
__asm__(".extern D_L03_001DEDD4, 4");
extern s32 D_L03_001DEDD8;
__asm__(".extern D_L03_001DEDD8, 4");
extern s32 D_L03_001DEDDC;
__asm__(".extern D_L03_001DEDDC, 4");
extern f32 D_L03_001DEDE0;
__asm__(".extern D_L03_001DEDE0, 4");
extern f32 D_L03_001DEDE4;
__asm__(".extern D_L03_001DEDE4, 4");
extern s32 D_L03_001DEDE8;
__asm__(".extern D_L03_001DEDE8, 4");
extern s32 D_L03_001DEDEC;
__asm__(".extern D_L03_001DEDEC, 4");
extern s32 D_L03_001DEDF0;
__asm__(".extern D_L03_001DEDF0, 4");
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_0038DBD8(s32, s32, f32);

/* Converts a time in 60 Hz frames to 50 Hz frames, rounding. */
static inline s32 pal_time_003C5190(s32 frames) { return (frames * 5 + 2) / 6; }
/* Returns ring j's color blend weight (0 to 0.5): a triangle wave over an 8-bit phase of the
   frame counter, offset by 20 per ring and scaled to 50 Hz time. */
static inline f32 pulse_003C5190(s32 ring) {
    s32 phase = (D_L03_001DF4C0 + ring * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time_003C5190(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size: a base plus a step per ring, scaled by the moby's scale over its
   class's scale. */
static inline f32 ring_scale_003C5190(S_003C5190 *moby, s32 ring) {
    f32 base = D_L03_001DEDE0 + (f32)ring * D_L03_001DEDE4;
    {
        f32 scale_ratio = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * scale_ratio;
    }
}
#define LERPCOL_003C5190(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE_003C5190(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the step vector to the position in place. */
static inline void vstep_003C5190(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha from the low byte of the frame counter: rings 2 and 3 cycle twice as
   fast and odd rings run backwards. */
static inline s32 ring_alpha_003C5190(s32 ring) {
    s32 alpha = (u8)D_L03_001DF4C0;
    if (ring & 2) alpha = alpha << 1;
    if (ring & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the collectible's glow: now and then a burst of four drifting sparkles at a point fixed
   in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as
   seen from the camera, scaled with the moby. */
void func_L03_003C5190(S_003C5190 *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 velocity_jitter;
    vu0_v4 ring_position;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    func_0038D000(&pos, &D_L03_001DEDF0, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (func_00382468(4) == 0) {
        func_L01_00443B88(&vel, D_L03_001DEDB4 * 0.020000001f, D_L03_001DEDB8 * 0.020000001f);
        func_L01_0046C470(&pos, &vel, D_L03_001DEDC8, D_L03_001DEDD0, D_L03_001DEDC4, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            func_L01_00443B88(&velocity_jitter, D_L03_001DEDBC * 0.020000001f, D_L03_001DEDC0 * 0.020000001f);
            vec_add_ab(&vel, &vel, &velocity_jitter);
            func_L01_0046C470(&pos, &vel, D_L03_001DEDCC, D_L03_001DEDD4, D_L03_001DEDC4, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_position, D_L03_001E2440, &pos);
    func_0038CF68(&ring_position, &ring_position, -0.300000012f);
    func_0038CF68(&ring_step, &ring_position, 0.100000001f);
    vec_add_ab(&ring_position, &ring_position, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL_003C5190(D_L03_001DEDD8, D_L03_001DEDDC, pulse_003C5190(j));
        SPRITE_003C5190(&ring_position, color, ring_alpha_003C5190(j), D_L03_001DEDEC, D_L03_001DEDE8, ring_scale_003C5190(moby, j));
        vstep_003C5190(&ring_position, &ring_step);
    }
}
/* localdecomp:end func_L03_003C5190 */
