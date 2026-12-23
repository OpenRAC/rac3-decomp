#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_0044DB78 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0044DB78;
extern u8 *particle_alloc(s32);
extern f32 rand_range(f32, f32);
extern u8 *snowflake_texture_lists_holostar[];

/* Spawns one particle of system 0x49 at pos carrying the vector vec, in one of two kinds
   (opacity, size and texture differ) with a random spin. */
void particle_spawn_snowflake(u128_t *pos, s32 kind, V4_0044DB78 velocity, f32 scale)
{
    u8 *particle = particle_alloc(0x49);
    f32 size;
    s32 alpha;

    if (particle != 0) {
        size = 0.0f;
        alpha = 0;
        switch (kind) {
        case 0:
            size = 0.12f;
            rand_range(0.25f, 0.25f);
            alpha = 0x20;
            break;
        case 1:
            size = 0.5f;
            rand_range(1.0f, 1.0f);
            alpha = 0xD;
            break;
        }
        *(s16 *)(particle + 0xA) = 0x2E;
        *(u32 *)(particle + 4) = (alpha << 24) | 0xFFFFFF;
        particle[9] = 0x24;
        particle[3] = 0x48;
        particle[1] = 0;
        particle[2] = snowflake_texture_lists_holostar[1][kind];
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[8] = (s32)rand_range(0.0f, 360.0f);
        *(u128_t *)(particle + 0x10) = *pos;
        *(V4_0044DB78 *)(particle + 0x20) = velocity;
        *(f32 *)(particle + 0x2C) = scale;
    }
}
/* localdecomp:end func_L13_0044DB78 */
