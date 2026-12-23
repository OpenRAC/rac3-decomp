#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005CEC38 (src/levels/shared/L39_005CEC38.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CC828 */
extern char *func_003CD108_005CC828(int);
extern int rand_below_mp_us(int);
extern float func_L39_005B25C8_005CC828(void);
extern float rand_range_mp_us(float, float);
extern float func_0038D098_005CC828(float);
extern float func_0038D0B0_005CC828(float);
extern int func_0019D650(void);
extern unsigned char *drifting_puff_textures_mp_us[];

/* Spawns a particle (type 0x42) at the given position with the given or a random colour, size and
 * random drift direction, and returns it, or 0 if none could be allocated. */
void *particle_spawn_drifting_puff_mp_us(void *pos, int color, float size, float f)
{
    char *e;
    char *p;
    float ang;
    float mag;
    int c;

    e = func_003CD108_005CC828(0x42);
    if (e != 0) {
        *(u128_t *)(e + 0x10) = *(u128_t *)pos;
        if (color == -1)
            c = ((rand_below_mp_us(6) + 0x14) << 24) | 0x808080;
        else
            c = color;
        *(int *)(e + 4) = c;
        *(unsigned char *)(e + 9) = 0x21;
        *(unsigned char *)(e + 3) = 0x48;
        *(unsigned char *)(e + 1) = 1;
        if (rand_below_mp_us(0x100) & 1)
            *(unsigned char *)(e + 2) = (*drifting_puff_textures_mp_us)[0];
        else
            *(unsigned char *)(e + 2) = (*drifting_puff_textures_mp_us)[1];
        *(unsigned char *)(e + 8) = func_0019D650();
        p = e + 0x20;
        *(float *)(e + 0xC) = size * 210000.0f;
        *(short *)(e + 0xA) = 4;
        ang = func_L39_005B25C8_005CC828();
        mag = rand_range_mp_us(0.0015f, 0.0025f);
        *(float *)p = func_0038D098_005CC828(ang) * mag;
        *(float *)(p + 4) = func_0038D0B0_005CC828(ang) * mag;
        *(float *)(p + 0x10) = f;
        *(int *)(p + 8) = 0;
    }
    return e;
}
/* localdecomp:end func_L39_005CC828 */
