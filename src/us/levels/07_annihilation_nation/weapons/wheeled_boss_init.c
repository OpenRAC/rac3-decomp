#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003B3028 (src/levels/07_annihilation_nation/L07_003AF398.c) */
/* localdecomp:start func_L07_003B1768 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void wheeled_boss_reset(u8 *);
extern void wheeled_boss_start(u8 *);

/* Initialises a walker moby's vars: sets speeds and limits, calls walker_set_params, installs two
 * callbacks (`wheeled_boss_start` and `wheeled_boss_reset`), stores an id and then calls
 * `wheeled_boss_reset`. */
void wheeled_boss_init(u8 *a0)
{
    u8 *p = *(u8 **)(a0 + 0x68);
    u16 t;

    *(f32 *)(p + 0x40) = 1.0f;
    p[0x58] = 0x14;
    p[0x5A] = 0xE;
    p[0x3E] = 3;
    *(u16 *)(p + 0x672) = *(u16 *)(p + 0x34);
    p[0x3F] = 0;
    p[0x64] = 0;
    t = *(u16 *)(a0 + 0xB6);
    p[0x39] = 0;
    *(s32 *)(p + 0xD4) = 0;
    *(f32 *)(p + 0xA0) = 3.0f;
    *(f32 *)(p + 0xA4) = 1.0f;
    *(f32 *)(p + 0xA8) = 1.5f;
    *(f32 *)(p + 0xAC) = 0.25f;
    *(f32 *)(p + 0xB0) = 3.1415927f;
    *(f32 *)(p + 0xD0) = 0.17453292f;
    *(f32 *)(p + 0xCC) = 0.0027222224f;
    *(u16 *)(p + 0x674) = t;
    walker_set_params(a0, 0.0055555557f, 0.16666667f, 0.0017453294f, 0.052359883f);
    *(void **)(p + 0x194) = wheeled_boss_start;
    *(void **)(p + 0x198) = wheeled_boss_reset;
    *(u8 *)(p + 0x1AD) = 0xFF;
    *(s16 *)(p + 0x19C) = -1;
    *(s32 *)(p + 0x67C) = moby_get_colour_packed(a0);
    wheeled_boss_reset(a0);
}
/* localdecomp:end func_L07_003B1768 */
