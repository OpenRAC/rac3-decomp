#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00461E88 */
extern u8 *particle_alloc(s32);
extern s32 rand_int(s32, s32);
extern void particle_update_custom(u8 *);
extern u8 *custom_particle_textures_l03[];

/* Spawns a type 0x75 particle, which runs its own routine with the given data, calls that
   routine once with a first-frame flag set and returns the particle, or 0. */
u8 *particle_spawn_custom(void *routine, u8 *data, s32 life, s32 texture) {
    u8 *particle = particle_alloc(0x75);
    u8 *q;
    s16 *s;
    s32 i;
    s32 j;
    if (particle == 0) {
        return 0;
    }
    *(s32 *)(particle + 4) = 0;
    particle[9] = 0x44;
    particle[1] = 0;
    q = particle + 0x20;
    *(s32 *)(particle + 0xC) = 0;
    particle[8] = 0;
    particle[2] = custom_particle_textures_l03[0][texture];
    *(void **)(q + 0) = routine;
    *(s16 *)(particle + 0xA) = life;
    *(u8 **)(q + 4) = data;
    particle[3] = data[0x10];
    *(s16 *)(q + 8) = life;
    for (i = 3; i >= 0; i--) {
        ((s32 *)(particle + 0x30))[i] = 0;
    }
    s = (s16 *)(q + 0xC);
    for (j = 0; j < 2; j++) {
        s[j] = rand_int(0, 0x7FFF);
        if (rand_int(0, 1) != 0) {
            s[j] *= -1;
        }
    }
    *(s16 *)(q + 0xA) = 1;
    particle_update_custom(particle);
    *(u16 *)(q + 0xA) &= 0xFFFE;
    return particle;
}
/* localdecomp:end func_L03_00461E88 */
