#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_003A1D48 */
extern u8 *cuboids;
__asm__(".extern D_L03_001DFA80, 16");
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern f32 rand_range(f32, f32);
extern void flame_burst_spawn(void *);

/* Now and then (one frame in ten) plays a sound and lights a random number of flame bursts at
   random points around the cuboid numbered at pvars +0; pvars +4 is the largest number. */
void cuboid_flame_bursts_update(struct Moby *moby) {
    struct CuboidFlameBurstsVars *pvars = moby->pvar;
    f32 point[4];
    struct CuboidFlameBurstsRecord *cuboid;
    s32 n;
    s32 count;
    f32 r;
    switch (moby->state) {
    case 0:
        if (pvars->cuboid_index == -1) {
            /* BUG: the state set below writes over the state of the removed moby. */
            moby_remove(moby);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (rand_below(10) != 0) {
            break;
        }
        class_sound_play(0, 0, moby, 0x19A0);
        r = rand_range(0.0f, 1.0f);
        cuboid = cuboids + (pvars->cuboid_index << 7);
        count = (s32)(r * r * (f32)pvars->unk_04);
        if (count > 0) {
            n = count;
            do {
                f32 x;
                f32 y;
                f32 z;
                *(vu0_q *)point = *(vu0_q *)&cuboid->unk_30;
                x = cuboid->unk_00;
                y = cuboid->unk_14;
                z = cuboid->unk_28;
                point[0] += rand_range(-x, x);
                point[1] += rand_range(-y, y);
                point[2] += rand_range(-z, z);
                flame_burst_spawn(point);
            } while (--n != 0);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A1D48 */

/* localdecomp:start func_L03_003A1EB0 */

extern struct PhoenixParticleTextures phoenix_particle_textures;
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns one to three pairs of flame particles near a point, shot in a random upward direction:
   a tinted one and a white one on top. */
void flame_burst_spawn(void *point) {
    vu0_v4 *origin = point;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 n;
    s32 i;
    s32 roll;
    s32 life;
    u8 roll_angle;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    struct Particle *p;

    n = rand_int(1, 3);
    for (i = 0; i < n; i++) {
        pos = *origin;
        vec_jitter(&pos, 0.3f);
        roll_angle = 0;
        speed = rand_range(3.0f, 5.5f) * 0.020000001f;
        heading = rand_angle();
        elevation = rand_range(1.0471976f, 3.1415927f);
        dir_from_angles(&vel, speed, heading, elevation);
        roll = rand_below(2) == 0 ? 3 : 0xFD;
        life = (rand_int(20, 40) * 5 + 2) / 6;
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        p = particle_spawn_flame(&pos, &vel, life, 0x808020, roll, 0x7F, 0, size, size, 0.00392f, 0);
        if (p != 0) {
            p->texture = phoenix_particle_textures.sounds[0];
            roll_angle = p->spin + 0x20;
        }
        size *= 0.3f;
        p = particle_spawn_flame(&pos, &vel, life, 0xFFFFFF, roll, 0x7F, 0x40, size, size, 0.00392f, 0);
        if (p != 0) {
            p->spin = roll_angle;
            p->texture = phoenix_particle_textures.sounds[0];
        }
    }
}
/* localdecomp:end func_L03_003A1EB0 */
