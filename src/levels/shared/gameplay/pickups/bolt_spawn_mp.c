#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00565750 */
typedef int u128_t __attribute__((mode(TI)));

extern char *moby_spawn(s32, s32);

/* from rac2-decomp's func_L11_004349F8 */
char *bolt_spawn_mp(char *owner, void *start, void *direction, s32 ember_color, s32 impact_color, f32 damage, f32 scale, f32 speed) {
    u128_t t[2];
    u128_t *saved = &t[1];
    char *moby;
    char *pvars;

    t[0] = *(u128_t *)start;
    *saved = *(u128_t *)direction;
    moby = moby_spawn(0x1B79, 0x80);
    if (moby != 0) {
        *(u8 *)(moby + 0x30) = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x31) = 1;
        *(u8 *)(moby + 0x20) = 0;
        *(char **)(moby + 0xB8) = owner;
        pvars = *(char **)(moby + 0x68);
        *(long *)(moby + 0x38) = *(long *)(owner + 0x38);
        *(u128_t *)(moby + 0x10) = *(u128_t *)pvars;
        *(u128_t *)pvars = t[0];
        *(u128_t *)(pvars + 0x20) = *saved;
        *(f32 *)(pvars + 0x4C) = speed;
        *(f32 *)(pvars + 0x3C) = damage;
        *(s32 *)(pvars + 0x44) = ember_color;
        *(s32 *)(pvars + 0x48) = impact_color;
        *(s32 *)(pvars + 0x38) = 0;
        *(s32 *)(pvars + 0x34) = 0;
        *(f32 *)(moby + 0x2C) = scale;
    }
    return moby;
}
/* localdecomp:end func_L39_00565750 */
