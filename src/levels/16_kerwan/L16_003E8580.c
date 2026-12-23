#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L16_003E8580 */
extern float D_001DF618;
__asm__(".extern D_001DF618, 4");
extern char *func_003C24B0(s32, s32);
extern void func_L01_00456160(char *, char *);
extern float func_00382538(void);

/* Spawns the boss's shot (class 0x1D29) at a start point, facing as its owner does, and records
   the target, drift and two tuning values; returns it, or 0 if it could not spawn. */
char *func_L16_003E8580(char *owner, char *start, char *target, char *drift, float f12, float f13) {
    char *shot = func_003C24B0(0x1D29, 0x80);
    char *pvars;

    if (shot != 0) {
        *(u8 *)(shot + 0x30) = 0xFF;
        *(u16 *)(shot + 0x32) = 0xFF;
        *(u8 *)(shot + 0x31) = 1;
        *(char **)(shot + 0xB8) = owner;
        pvars = *(char **)(shot + 0x68);
        *(long *)(shot + 0x38) = *(long *)(owner + 0x38);
        func_L01_00456160(shot, owner);
        *(float *)(shot + 0x2C) = *(float *)(shot + 0x2C) * D_001DF618;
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
        *(float *)(pvars + 0x2C) = func_00382538();
    }
    return shot;
}
/* localdecomp:end func_L16_003E8580 */
