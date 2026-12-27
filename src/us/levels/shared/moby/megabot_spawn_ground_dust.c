#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L06_00353B28 */
typedef struct {
    /* 0x00 */ u8 pad[0x5C];
    /* 0x5C */ u8 *unk_5C;
} RangerSmokeTextureView;

extern RangerSmokeTextureView D_L06_0021E4D8;
__asm__(".extern D_L06_0021E4D8, 16");
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a_3 flame particles at a2 when it is within 20 units above the ground below it, with fewer
 * and fainter ones the higher it is; returns without spawning below a minimum count. */
void megabot_spawn_ground_dust_us(s32 a0, s32 a1, vu0_v4 *a2, s32 a3) {
    vu0_v4 s;
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 *pp;
    vu0_v4 *qq;
    f32 d;
    f32 r;
    f32 t;
    s32 n;
    struct Particle *b;

    s = *a2;
    p = *a2;
    t = raycast_down_height_us(&s, 0, 0, 0.5f);
    d = s.z - t;
    p.z = t;
    if (d > 0.0f && d < 20.0f) {
        r = (d - 10.0f) / 10.0f;
        if (r > 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
        n = 64 - (s32)(r * 64.0f);
        if (n < 15) return;
        { f32 r2 = (d-10.0f)/10.0f; if(r2>1.0f) r2=1.0f; else if(r2<0)r2=0; }
        if (a3 > 0) {
            f32 z = 0.008333334f;
            pp = &p;
            qq = &q;
            do {
                q.x = fast_cos_us(rand_angle_us()) * 0.050000004f;
                q.y = fast_sin_us(rand_angle_us()) * 0.050000004f;
                q.z = z;
                b = particle_spawn_flame(pp, qq, 0x3C, 0x303234, rand_below_us(3), n, 0, 0, 157500.0f, 315000.0f, 0.0f);
                if (b != 0) {
                    b->texture = *D_L06_0021E4D8.unk_5C;
                    b->blend = 0x48;
                }
                a3--;
            } while (a3 != 0);
        }
    }
}
/* localdecomp:end func_L06_00353B28 */
