#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_drifting_puff_mp.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CEC38 */
extern char *part_alloc(int);
extern int rand_below_mp(int);
extern float rand_angle_mp(void);
extern float rand_range_mp(float, float);
extern float fast_cos(float);
extern float fast_sin(float);
extern int mp_rand(void);
extern unsigned char *drifting_puff_textures[];

/* Spawns a type 66 particle that lasts 4 frames with one of two textures and a small random
   horizontal velocity; a color of -1 picks gray with a random low alpha. Returns the particle,
   or 0 if none is free. */
void *particle_spawn_drifting_puff_mp(void *position, int color, float size, float f)
{
    char *particle;
    char *data;
    float angle;
    float speed;
    int rgba;

    particle = part_alloc(0x42);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        if (color == -1)
            rgba = ((rand_below_mp(6) + 0x14) << 24) | 0x808080;
        else
            rgba = color;
        *(int *)(particle + 4) = rgba;
        *(unsigned char *)(particle + 9) = 0x21;
        *(unsigned char *)(particle + 3) = 0x48;
        *(unsigned char *)(particle + 1) = 1;
        if (rand_below_mp(0x100) & 1)
            *(unsigned char *)(particle + 2) = (*drifting_puff_textures)[0];
        else
            *(unsigned char *)(particle + 2) = (*drifting_puff_textures)[1];
        *(unsigned char *)(particle + 8) = mp_rand();
        data = particle + 0x20;
        *(float *)(particle + 0xC) = size * 210000.0f;
        *(short *)(particle + 0xA) = 4;
        angle = rand_angle_mp();
        speed = rand_range_mp(0.0015f, 0.0025f);
        *(float *)data = fast_cos(angle) * speed;
        *(float *)(data + 4) = fast_sin(angle) * speed;
        *(float *)(data + 0x10) = f;
        *(int *)(data + 8) = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CEC38 */
