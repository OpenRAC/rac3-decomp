#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_003DFC50 */

extern struct ParticleTypeTextures particle_type_textures_marcadia_us;
__asm__(".extern D_L04_0021FC98, 16");
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns up to `count` flame particles with particle_spawn_flame at the ground point below the
 * given position, with random small velocities, when the position is 0 to 12 units above the
 * ground; fewer or none as it gets higher. */
void ground_smoke_puffs_spawn_marcadia_us(s32 a0, s32 a1, vu0_v4 *a2, s32 a3) {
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
    if (d > 0.0f && d < 12.0f) {
        r = (d - 6.0f) / 6.0f;
        if (r > 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
        n = 127 - (s32)(r * 127.0f);
        if (n >= 15 && a3 > 0) {
            pp = &p;
            qq = &q;
            do {
                q.x = fast_cos_us(rand_angle_us()) * 0.033333335f;
                q.y = fast_sin_us(rand_angle_us()) * 0.033333335f;
                q.z = 0.0050000004f;
                b = particle_spawn_flame(pp, qq, 0x3C, 0x303234, rand_below_us(3), n, 7, 0, 63000.004f, 105000.0f, 0.0f);
                if (b != 0) {
                    b->texture = *particle_type_textures_marcadia_us.id;
                    b->blend = 0x48;
                }
                a3--;
            } while (a3 != 0);
        }
    }
}
/* localdecomp:end func_L04_003DFC50 */
