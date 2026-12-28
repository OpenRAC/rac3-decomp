#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"

void func_L01_004450F0_0032AA98(s32, s32, s32);
void daxx_particle_cloud_burst_us(u8 *);

/* localdecomp:start func_L05_0032AA98 */
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_jitter_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_rippling_drift_daxx(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} TopplingStructureUpdate2Data;


/* Spawns a random batch (80 to 110) of particles around the moby, each with random speed,
 * direction, size and colour, some larger, via `particle_spawn_rippling_drift_daxx`. */
void daxx_particle_cloud_burst_us(u8 *o) {
    vu0_v4 v;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 *pp;
    vu0_v4 *vp;
    s32 n;
    s32 cnt;
    s32 sgn;
    s32 big;
    s32 cnt2;
    s32 col;
    s32 a;
    f32 sp;
    f32 r;
    f32 f;

    *(vu0_q *)&v = ((TopplingStructureUpdate2Data *)o)->unk_E0;
    vec_set_length_us(&v, &v, 1.2f);
    vec_add_ba(&v, o + 0x10, &v);
    n = rand_int_us(0x50, 0x6E);
    if (n > 0) {
        cnt = n;
        vp = &vel;
        pp = &pos;
        do {
            sgn = 1;
            big = 0;
            sp = rand_range_us(4.0f, 15.0f) * NTSC_FRAME_TIME;
            r = rand_angle_us();
            dir_from_angles_us(vp, sp, r, rand_range_us(DEG_TO_RAD(30.0f), DEG_TO_RAD(90.0f)));
            *(vu0_q *)&pos = ((TopplingStructureUpdate2Data *)o)->unk_E0;
            vec_set_length_us(pp, pp, rand_range_us(0.0f, 4.0f));
            vec_jitter_us(pp, 0.5f);
            vec_add_ba(&pos, o + 0x10, &pos);
            pos.z -= 0.5f;
            cnt2 = (vel.z + vel.z) / 0.005f;
            if (rand_below_us(2) != 0) {
                sgn = -1;
            }
            if (rand_below_us(3) == 0) {
                big = rand_int_us(1, 3);
            }
            a = 0x7F;
            col = 0x806060;
            f = rand_range_us(0.1f, 0.7f) * 210000.0f;
            if (big != 0) {
                f *= 0.5f;
                a = 0x60;
                col = 0x606060;
            }
            particle_spawn_rippling_drift_daxx(pp, vp, cnt2, col, sgn, a, a, f, 21000.0f, 0.005f, big, 0);
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_0032AA98 */
