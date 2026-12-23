#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L16_003E8580 */
extern float kerwan_boss_shot_scale;
__asm__(".extern D_001DF618, 4");
extern char *moby_spawn(s32, s32);
extern void moby_follow_parent(char *, char *);
extern float rand_angle(void);

/* Spawns the boss's shot (class 0x1D29) at a start point, facing as its owner does, and records
   the target, drift and two tuning values; returns it, or 0 if it could not spawn. */
char *kerwan_boss_shot_spawn(char *owner, char *start, char *target, char *drift, float f12, float f13) {
    char *shot = moby_spawn(0x1D29, 0x80);
    char *pvars;

    if (shot != 0) {
        *(u8 *)(shot + 0x30) = 0xFF;
        *(u16 *)(shot + 0x32) = 0xFF;
        *(u8 *)(shot + 0x31) = 1;
        *(char **)(shot + 0xB8) = owner;
        pvars = *(char **)(shot + 0x68);
        *(long *)(shot + 0x38) = *(long *)(owner + 0x38);
        moby_follow_parent(shot, owner);
        *(float *)(shot + 0x2C) = *(float *)(shot + 0x2C) * kerwan_boss_shot_scale;
        *(u128_t *)(shot + 0xC0) = *(u128_t *)(owner + 0xC0);
        *(u128_t *)(shot + 0xD0) = *(u128_t *)(owner + 0xD0);
        *(u128_t *)(shot + 0xE0) = *(u128_t *)(owner + 0xE0);
        *(u128_t *)(shot + 0x10) = *(u128_t *)start;
        *(char **)(pvars + 0x20) = owner;
        *(float *)(pvars + 0x28) = f12;
        *(float *)(pvars + 0x30) = f13;
        *(s32 *)(pvars + 0x24) = 0;
        *(u128_t *)(pvars + 0x10) = *(u128_t *)drift;
        *(u128_t *)pvars = *(u128_t *)target;
        *(float *)(pvars + 0x2C) = rand_angle();
    }
    return shot;
}
/* localdecomp:end func_L16_003E8580 */
