#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AF0D0 */
extern s32 D_L07_001DEF40_003AF0D0;
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_growing_puff_us(vu0_v4 *, vu0_v4 *, s32, s32, f32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 pos;
} BeamTurretSmokeData;


/* Every fourth frame or so (when the frame counter has low bits set), spawns a small grey smoke
 * particle just above the moby at a random offset with random upward velocity and life. */
void beam_turret_smoke_us(BeamTurretSmokeData *a0) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 tmp;
    f32 ang;
    f32 r;
    f32 sa;
    f32 sb;
    f32 life;
    s32 c;
    s32 color;
    vu0_v4 *pv;

    if (D_L07_001DEF40_003AF0D0 & 3) {
        pos = a0->pos;
        pos.z += 0.5f;
        ang = rand_angle_us();
        r = rand_range_us(0.0f, 0.5f);
        pos.x += fast_cos_us(ang) * r;
        pos.y += fast_sin_us(ang) * r;
        sa = rand_range_us(0.0083333338f, 0.033333335f);
        sb = rand_range_us(0.033333335f, 0.066666670f);
        tmp = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        tmp.x = sa * fast_cos_us(ang);
        tmp.y = sa * fast_sin_us(ang);
        tmp.z = sb;
        vel = tmp;
        c = rand_int_us(8, 16) & 0xFF;
        color = 0x80000000 | (c << 16) | (c << 8) | c;
        pv = &vel;
        life = rand_range_us(315000.0f, 630000.0f);
        particle_spawn_growing_puff_us(&pos, pv, color, 0x101010, life, rand_int_us(0x3C, 0x50));
    }
}
/* localdecomp:end func_L07_003AF0D0 */
