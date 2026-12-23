#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_003A0DC0 (src/levels/28_aquatos_sewers/L28_0039F2C0.c): 0.153589 -> 0.127991 */
/* localdecomp:start func_L28_0039ED48 */
extern u8 D_L28_001E1540_0039ED48[];
extern void draw_callback2_add(void *, void *);
extern void splitter_small_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, u32);

/* Per-frame update of a moby: counts up a u16 timer, registers a draw callback while visible, makes
 * a nearby moby (within 32 units) do something via `moby_ground_probe`, and pulses its colour with a
 * sine. */
void amoeboid_large_tick(u8 *a0) {
    u8 *d = *(u8 **)(a0 + 0x68);
    f32 t;
    if (*(u16 *)(a0 + 0x96) <= 0xFFFE) *(u16 *)(a0 + 0x96) = *(u16 *)(a0 + 0x96) + 1;
    if (a0[0x20] != 1 && a0[0x31] != 0) draw_callback2_add(splitter_small_glows_draw, a0);
    if (a0[0x31] != 0) {
        if (vec_distance_squared(D_L28_001E1540_0039ED48, a0 + 0x10) < 1024.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x1E;
        }
    }
    t = func_0038DAB8(*(f32 *)(d + 0x30C), 0.127990812f);
    *(f32 *)(d + 0x30C) = t;
    *(s32 *)(a0 + 0x78) = func_0038DBD8((func_0038D0B0(t) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039ED48 */
