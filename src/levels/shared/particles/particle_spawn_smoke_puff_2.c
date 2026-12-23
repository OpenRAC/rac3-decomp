#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005C5FC8 */
extern void *part_alloc(s32);
extern s32 mp_rand();
extern u8 *smoke_puff_textures_mp[];
/* Spawns a type 4 particle at a position with a second vector (probably its velocity), color and
   lifetime; the last argument picks blend 0x48 over 0x44. Returns the particle, or 0 if none is
   free. */
void *func_L39_005C5FC8(u128_t *position, u128_t *velocity, s32 color, s32 d, s32 life, s32 f, s32 g, s32 additive) {
    u8 *particle = part_alloc(4);
    u8 *data;
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *position;
        particle[9] = 0xA4;
        *(s32 *)(particle + 4) = color;
        particle[3] = additive ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = smoke_puff_textures_mp[0][0];
        particle[8] = mp_rand();
        data = particle + 0x20;
        *(s32 *)(particle + 0xC) = 0;
        *(u128_t *)(particle + 0x10) = *position;
        *(u128_t *)(particle + 0x20) = *velocity;
        *(s16 *)(particle + 0xA) = life;
        *(s32 *)(data + 0x1C) = life;
        *(s32 *)(data + 0x10) = color;
        *(s32 *)(data + 0x14) = d;
        *(s16 *)(data + 0x18) = g;
        *(s16 *)(data + 0x1A) = f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C5FC8 */
