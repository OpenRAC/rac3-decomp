#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_0034C300 */
extern char *moby_spawn(s32, s32);
extern float fast_atan2(float, float);
extern float vec_length_xy(char *);

/* Spawns a vid-comic shot (class 0x1614) at a position with the given velocity, shooter, two
   light colors and damage, facing the way it flies. Returns the moby, or 0 when no slot is free. */
char *vidcomic_shot_spawn(char *shooter, char *velocity, char *position, s32 color_a, s32 color_b, float damage) {
    char *moby = moby_spawn(0x1614, 0x80);
    char *pvars;
    float horizontal;

    if (moby != 0) {
        *(u8 *)(moby + 0x30) = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x31) = 1;
        *(u8 *)(moby + 0x20) = 0;
        pvars = *(char **)(moby + 0x68);
        *(long *)(moby + 0x38) = *(long *)(shooter + 0x38);
        *(u128_t *)(moby + 0x10) = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(s32 *)(pvars + 0x10) = 200;
        *(s32 *)(pvars + 0x1C) = -1;
        *(char **)(pvars + 0x14) = shooter;
        *(float *)(pvars + 0x18) = damage;
        *(s32 *)(pvars + 0x20) = color_a;
        *(s32 *)(pvars + 0x24) = color_b;
        *(s32 *)(pvars + 0x28) = -1;
        *(s32 *)(pvars + 0x2C) = 0;
        *(float *)(moby + 0xF8) = fast_atan2(*(float *)velocity, *(float *)(velocity + 4));
        horizontal = vec_length_xy(velocity);
        *(float *)(moby + 0xF4) = -fast_atan2(horizontal, *(float *)(velocity + 8));
    }
    return moby;
}
/* localdecomp:end func_L30_0034C300 */
