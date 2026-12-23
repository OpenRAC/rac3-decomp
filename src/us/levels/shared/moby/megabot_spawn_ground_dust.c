#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L06_00353B28 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E1B88;
typedef struct { u8 pad[0x5C]; u8 *p5C; } RangerSmokeTextureView;

extern RangerSmokeTextureView D_L06_0021E4D8;
__asm__(".extern D_L06_0021E4D8, 16");
extern f32 func_003BE7F0(void *, s32, void *, f32);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a_3 flame particles at a2 when it is within 20 units above the ground below it, with fewer
 * and fainter ones the higher it is; returns without spawning below a minimum count. */
void megabot_spawn_ground_dust(s32 a0, s32 a1, V4_003E1B88 *a2, s32 a3) {
    V4_003E1B88 s;
    V4_003E1B88 p;
    V4_003E1B88 q;
    V4_003E1B88 *pp;
    V4_003E1B88 *qq;
    f32 d;
    f32 r;
    f32 t;
    s32 n;
    u8 *b;

    s = *a2;
    p = *a2;
    t = func_003BE7F0(&s, 0, 0, 0.5f);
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
                q.x = func_00388960(func_0037E2A8()) * 0.050000004f;
                q.y = func_00388978(func_0037E2A8()) * 0.050000004f;
                q.z = z;
                b = particle_spawn_flame(pp, qq, 0x3C, 0x303234, func_0037E1D8(3), n, 0, 0, 157500.0f, 315000.0f, 0.0f);
                if (b != 0) {
                    b[2] = *D_L06_0021E4D8.p5C;
                    b[3] = 0x48;
                }
                a3--;
            } while (a3 != 0);
        }
    }
}
/* localdecomp:end func_L06_00353B28 */
