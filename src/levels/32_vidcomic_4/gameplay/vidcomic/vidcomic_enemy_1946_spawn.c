#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_0039FE78 */
#include "vu0.h"
typedef int u128_0039FE78 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void vidcomic_enemy_1946_init_vars(u8 *, s32);
extern void vidcomic_enemy_set_state(u8 *, s32);
extern s32 vidcomic4_counted_enemy_count;
__asm__(".extern D_L32_001DE4EC, 4");
extern s32 vidcomic4_counted_enemy_limit;
__asm__(".extern D_L32_001DE4F0, 4");

/* Spawns a vid-comic enemy of class 0x1946 at pos following the given path shapes, optionally
   overriding two settings. With flag 1 it counts against a limit. Returns the moby, or 0. */
u8 *vidcomic_enemy_1946_spawn(u128_0039FE78 *pos, s32 shapes, s32 flags, f32 *value_78, f32 *value_74) {
    u8 *moby;
    u8 *pvars;

    if ((flags & 1) && !(vidcomic4_counted_enemy_count < vidcomic4_counted_enemy_limit)) {
        return 0;
    }
    moby = moby_spawn(0x1946, 0x190);
    if (moby == 0) {
        return 0;
    }
    if (flags & 1) {
        vidcomic4_counted_enemy_count++;
    }
    *(u128_0039FE78 *)(moby + 0x10) = *pos;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    pvars = *(u8 **)(moby + 0x68);
    qzero(pvars + 0x20);
    *(f32 *)(pvars + 0x28) = -1.0f;
    *(u128_0039FE78 *)(pvars + 0x30) = *(u128_0039FE78 *)(moby + 0x10);
    *(s32 *)(pvars + 0x54) = flags;
    vidcomic_enemy_1946_init_vars(moby, shapes);
    if (value_78) {
        *(f32 *)(pvars + 0x78) = *value_78;
    }
    if (value_74) {
        *(f32 *)(pvars + 0x74) = *value_74;
    }
    if (*(s32 *)(pvars + 0x54) & 0x10) {
        vidcomic_enemy_set_state(moby, 4);
    } else {
        vidcomic_enemy_set_state(moby, 2);
    }
    return moby;
}
/* localdecomp:end func_L32_0039FE78 */
