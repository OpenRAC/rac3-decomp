#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003F1958 (src/levels/shared/L40_003F1958.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L40_003F14B0 */
extern f32 D_001DB760_sda;
__asm__(".extern D_001DB760_sda, 4");
extern f32 D_001DB764_sda;
__asm__(".extern D_001DB764_sda, 4");
extern void game_spring(void *, void *, f32, f32, f32, f32);
extern s32 unit_position_is_clear(void *, void *);

/* Moves the moby's z (+0x18) toward the target at d+0x268 with game_spring, and restores the old
 * value if `unit_position_is_clear` rejects the new position. */
void ranger_bot_height_spring(u8 *a0) {
    u128_t v;
    f32 saved;
    u8 *d;
    f32 x;

    saved = *(f32 *)(a0 + 0x18);
    d = *(u8 **)(a0 + 0x68);
    x = D_001DB760_sda * 0.000277777785f;
    game_spring(a0 + 0x18, d + 0x268, *(f32 *)(d + 0x2E8), x, x, D_001DB764_sda * 0.0166666675f);
    v = *(u128_t *)(a0 + 0x10);
    if (unit_position_is_clear(a0, &v) == 0) {
        *(f32 *)(a0 + 0x18) = saved;
    }
}
/* localdecomp:end func_L40_003F14B0 */
