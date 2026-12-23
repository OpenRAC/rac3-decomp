#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_type_21_mp.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005C8990 */
extern void *part_alloc(int);
extern int mp_rand(void);
extern unsigned char *particle_type_21_texture_mp[];

/* Spawns a type 21 particle with a position, velocity, color, lifetime and size. Returns the
   particle, or 0 if the lifetime is 0 or none is free. */
void *particle_spawn_type_21_mp(void *position, void *velocity, int color, int a3, int life, int a5, float size)
{
    char *particle;
    char *data;

    if (life == 0)
        return 0;
    particle = part_alloc(0x15);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        *(int *)(particle + 4) = color;
        *(unsigned char *)(particle + 1) = 0;
        *(float *)(particle + 0xC) = size;
        *(unsigned char *)(particle + 9) = 0xA4;
        *(unsigned char *)(particle + 3) = 0x48;
        *(unsigned char *)(particle + 8) = mp_rand();
        data = particle + 0x20;
        *(unsigned char *)(particle + 2) = **particle_type_21_texture_mp;
        *(short *)(particle + 0xA) = life;
        *(short *)(data + 0x18) = life;
        *(float *)(data + 0x1C) = size;
        *(int *)(data + 0x10) = color;
        *(int *)(data + 0x14) = a3;
        *(short *)(data + 0x1A) = a5;
        *(u128_t *)data = *(u128_t *)velocity;
    }
    return particle;
}
/* localdecomp:end func_L39_005C8990 */
