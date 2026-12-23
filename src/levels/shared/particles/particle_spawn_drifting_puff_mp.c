#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CEC38 */
extern char *func_003CD108(int);
extern int func_L39_005B4398(int);
extern float func_L39_005B44C8(void);
extern float func_L39_005B4410(float, float);
extern float func_0038D098(float);
extern float func_0038D0B0(float);
extern int func_19D510(void);
extern unsigned char *D_L39_00296920[];

/* Spawns a type 66 particle that lasts 4 frames with one of two textures and a small random
   horizontal velocity; a color of -1 picks gray with a random low alpha. Returns the particle,
   or 0 if none is free. */
void *func_L39_005CEC38(void *position, int color, float size, float f)
{
    char *particle;
    char *data;
    float angle;
    float speed;
    int rgba;

    particle = func_003CD108(0x42);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        if (color == -1)
            rgba = ((func_L39_005B4398(6) + 0x14) << 24) | 0x808080;
        else
            rgba = color;
        *(int *)(particle + 4) = rgba;
        *(unsigned char *)(particle + 9) = 0x21;
        *(unsigned char *)(particle + 3) = 0x48;
        *(unsigned char *)(particle + 1) = 1;
        if (func_L39_005B4398(0x100) & 1)
            *(unsigned char *)(particle + 2) = (*D_L39_00296920)[0];
        else
            *(unsigned char *)(particle + 2) = (*D_L39_00296920)[1];
        *(unsigned char *)(particle + 8) = func_19D510();
        data = particle + 0x20;
        *(float *)(particle + 0xC) = size * 210000.0f;
        *(short *)(particle + 0xA) = 4;
        angle = func_L39_005B44C8();
        speed = func_L39_005B4410(0.0015f, 0.0025f);
        *(float *)data = func_0038D098(angle) * speed;
        *(float *)(data + 4) = func_0038D0B0(angle) * speed;
        *(float *)(data + 0x10) = f;
        *(int *)(data + 8) = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CEC38 */
