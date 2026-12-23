#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"

/* localdecomp:start func_L03_003A1D48 */
typedef int u128_003A1D48 __attribute__((mode(TI)));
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
void cuboid_flame_bursts_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    f32 point[4];
    u8 *cuboid;
    s32 n;
    s32 count;
    f32 r;
    switch (moby[0x20]) {
    case 0:
        if (pvars[0] == -1) {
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
        cuboid = cuboids + (pvars[0] << 7);
        count = (s32)(r * r * (f32)pvars[1]);
        if (count > 0) {
            n = count;
            do {
                f32 x;
                f32 y;
                f32 z;
                *(u128_003A1D48 *)point = *(u128_003A1D48 *)(cuboid + 0x30);
                x = *(f32 *)(cuboid + 0x0);
                y = *(f32 *)(cuboid + 0x14);
                z = *(f32 *)(cuboid + 0x28);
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
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A1EB0;

typedef struct {
    u8 pad0[0x164];
    u8 *sounds;
} FlameParticleTextures;
extern FlameParticleTextures phoenix_particle_textures;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns one to three pairs of flame particles near a point, shot in a random upward direction:
   a tinted one and a white one on top. */
void flame_burst_spawn(void *point) {
    V4_003A1EB0 *origin = point;
    V4_003A1EB0 pos;
    V4_003A1EB0 vel;
    s32 n;
    s32 i;
    s32 roll;
    s32 life;
    u8 roll_angle;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    u8 *p;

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
            p[2] = phoenix_particle_textures.sounds[0];
            roll_angle = p[8] + 0x20;
        }
        size *= 0.3f;
        p = particle_spawn_flame(&pos, &vel, life, 0xFFFFFF, roll, 0x7F, 0x40, size, size, 0.00392f, 0);
        if (p != 0) {
            p[8] = roll_angle;
            p[2] = phoenix_particle_textures.sounds[0];
        }
    }
}
/* localdecomp:end func_L03_003A1EB0 */
