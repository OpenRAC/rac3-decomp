#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L04_00477498 */
extern char *func_L01_004618E0(int);
extern int func_13D3E0(void);
extern unsigned char *D_L04_0021FC84[];

/* Spawns a particle of type 0x1B at pos with velocity dir, the given color and size, and a3
   stored twice (probably its lifetime). Returns the particle, or 0 if none is free. */
void *func_L04_00477498(void *pos, void *dir, int color, int duration, float size)
{
    char *particle;
    char *particle_data;

    particle = func_L01_004618E0(0x1B);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)pos;
        particle_data = particle + 0x20;
        *(unsigned char *)(particle + 8) = func_13D3E0();
        *(unsigned char *)(particle + 9) = 0x74;
        *(unsigned char *)(particle + 3) = 0x48;
        *(float *)(particle + 0xC) = size;
        *(int *)(particle + 4) = color;
        *(unsigned char *)(particle + 1) = 0;
        *(unsigned char *)(particle + 2) = **D_L04_0021FC84;
        *(int *)(particle_data + 0x18) = color >> 24;
        *(u128_t *)particle_data = *(u128_t *)dir;
        *(int *)(particle_data + 0x10) = duration;
        *(int *)(particle_data + 0x14) = duration;
    }
    return particle;
}
/* localdecomp:end func_L04_00477498 */
