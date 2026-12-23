#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003D7AD0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A1EB0;

typedef struct {
    u8 pad0[0x164];
    u8 *sounds;
} ParticleTextureTable;
extern ParticleTextureTable phoenix_particle_textures;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws one or two short-lived spark particles from a point in random upward directions, each
   drawn as a colored particle with a smaller white one over it. */
void shock_trap_sparks_spawn(void *point) {
    V4_003A1EB0 *origin = point;
    V4_003A1EB0 pos;
    V4_003A1EB0 velocity;
    s32 count;
    s32 i;
    s32 spin;
    s32 life;
    u8 tint;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    u8 *particle;

    count = rand_int(1, 3);
    for (i = 0; i < count; i++) {
        pos = *origin;
        vec_jitter(&pos, 0.3f);
        tint = 0;
        speed = rand_range(3.0f, 5.5f) * 0.020000001f;
        heading = rand_angle();
        elevation = rand_range(1.0471976f, 3.1415927f);
        dir_from_angles(&velocity, speed, heading, elevation);
        spin = rand_below(2) == 0 ? 3 : 0xFD;
        life = (rand_int(20, 40) * 5 + 2) / 6;
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        particle = particle_spawn_flame(&pos, &velocity, life, 0xFF8020, spin, 0x7F, 0, size, size, 0.00392f, 0);
        if (particle != 0) {
            particle[2] = phoenix_particle_textures.sounds[0];
            tint = particle[8] + 0x20;
        }
        size *= 0.3f;
        particle = particle_spawn_flame(&pos, &velocity, life, 0xFFFFFF, spin, 0x7F, 0x40, size, size, 0.00392f, 0);
        if (particle != 0) {
            particle[8] = tint;
            particle[2] = phoenix_particle_textures.sounds[0];
        }
    }
}
/* localdecomp:end func_L07_003D7AD0 */
