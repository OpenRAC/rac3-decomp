#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void flame_burst_spawn_us(void *);

/* localdecomp:start func_L03_003A06C8 */

extern struct ParticleTextureLists particle_texture_lists_l03_us;
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_jitter_us(void *, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns one to three pairs of flame particles near a point, shot in a random upward direction: a
   tinted one and a white one on top. */
void flame_burst_spawn_us(void *arg) {
    vu0_v4 *origin = arg;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 n;
    s32 i;
    s32 spin;
    s32 life;
    u8 tint;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    struct Particle *p;

    n = rand_int_us(1, 3);
    for (i = 0; i < n; i++) {
        pos = *origin;
        vec_jitter_us(&pos, 0.3f);
        tint = 0;
        speed = rand_range_us(3.0f, 5.5f) * NTSC_FRAME_TIME;
        heading = rand_angle_us();
        elevation = rand_range_us(DEG_TO_RAD(60.0f), 3.1415927f);
        dir_from_angles_us(&vel, speed, heading, elevation);
        spin = rand_below_us(2) == 0 ? 3 : 0xFD;
        life = (rand_int_us(20, 40));
        size = rand_range_us(0.25f, 0.75f) * 210000.0f;
        p = particle_spawn_flame(&pos, &vel, life, 0x808020, spin, 0x7F, 0, size, size, 0.00272222236f, 0);
        if (p != 0) {
            p->texture = particle_texture_lists_l03_us.texture[0];
            tint = p->spin + 0x20;
        }
        size *= 0.3f;
        p = particle_spawn_flame(&pos, &vel, life, 0xFFFFFF, spin, 0x7F, 0x40, size, size, 0.00272222236f, 0);
        if (p != 0) {
            p->spin = tint;
            p->texture = particle_texture_lists_l03_us.texture[0];
        }
    }
}
/* localdecomp:end func_L03_003A06C8 */
