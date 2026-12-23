#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005C8990 */
extern void *func_003CD108(int);
extern int func_19D510(void);
extern unsigned char *D_L39_0029686C[];

/* Spawns a type 21 particle with a position, velocity, color, lifetime and size. Returns the
   particle, or 0 if the lifetime is 0 or none is free. */
void *func_L39_005C8990(void *position, void *velocity, int color, int a3, int life, int a5, float size)
{
    char *particle;
    char *data;

    if (life == 0)
        return 0;
    particle = func_003CD108(0x15);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        *(int *)(particle + 4) = color;
        *(unsigned char *)(particle + 1) = 0;
        *(float *)(particle + 0xC) = size;
        *(unsigned char *)(particle + 9) = 0xA4;
        *(unsigned char *)(particle + 3) = 0x48;
        *(unsigned char *)(particle + 8) = func_19D510();
        data = particle + 0x20;
        *(unsigned char *)(particle + 2) = **D_L39_0029686C;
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
