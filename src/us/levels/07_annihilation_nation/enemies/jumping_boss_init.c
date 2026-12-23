#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003B5CC8 (src/levels/07_annihilation_nation/L07_003AF398.c) */
#include "structs/moby.h"
#include "vu0.h"
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);

/* localdecomp:start func_L07_003B43D8 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void jumping_boss_start(u8 *);
extern void jumping_boss_reset(u8 *);

void jumping_boss_init_us(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    u16 t;

    p[0x58] = 0x14;
    p[0x5A] = 0xE;
    *(f32 *)(p + 0x40) = 1.0f;
    p[0x3E] = 3;
    *(u16 *)(p + 0x32C) = *(u16 *)(p + 0x34);
    p[0x3F] = 0;
    p[0x64] = 0;
    t = *(u16 *)(a0 + 0xB6);
    p[0x39] = 0;
    *(f32 *)(p + 0xA0) = 3.0f;
    *(f32 *)(p + 0xA4) = 1.2f;
    *(f32 *)(p + 0xA8) = 1.2f;
    *(f32 *)(p + 0xAC) = 1.2f;
    *(f32 *)(p + 0xB0) = 3.1415927f;
    *(f32 *)(p + 0xD0) = 0.7853982f;
    *(f32 *)(p + 0xCC) = 0.0027222223579883575f;
    *(f32 *)(p + 0xD4) = 0.2f;
    *(u16 *)(p + 0x32E) = t;
    walker_set_params(a0, 0.05000000074505806f, 0.3333333432674408f, 0.0008726646774448454f, 0.05235988274216652f);
    *(void **)(p + 0x194) = jumping_boss_start;
    *(void **)(p + 0x198) = jumping_boss_reset;
    *(u8 *)(p + 0x1AD) = 0xFF;
    *(s16 *)(p + 0x19C) = -1;
    *(s32 *)(p + 0x33C) = moby_get_colour_packed(a0);
    jumping_boss_reset(a0);
}
/* localdecomp:end func_L07_003B43D8 */
