#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_0039F010 (src/levels/28_aquatos_sewers/L28_0039D530.c): 0.153589 -> 0.127991 */
/* localdecomp:start func_L28_0039D150 */
extern u8 D_L28_001E1540_0039D150[];
extern void draw_callback2_add(void *, void *);
extern void splitter_medium_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, u32);

/* Steps a glowing moby: counts frames in +0x96, registers a draw callback while drawn, advances a
 * phase angle at +0x1DC and sets its colour at +0x78 from the sine of it; also calls
 * `moby_ground_probe` when it is within 1024 of a fixed point. */
void amoeboid_medium_tick(u8 *a0) {
    u8 *d = *(u8 **)(a0 + 0x68);
    f32 t;
    if (*(u16 *)(a0 + 0x96) <= 0xFFFE) *(u16 *)(a0 + 0x96) = *(u16 *)(a0 + 0x96) + 1;
    if (a0[0x31] != 0) {
        if (vec_distance_squared(D_L28_001E1540_0039D150, a0 + 0x10) < 1024.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x1E;
        }
    }
    if (a0[0x20] != 1 && a0[0x31] != 0) draw_callback2_add(splitter_medium_glows_draw, a0);
    t = func_0038DAB8(*(f32 *)(d + 0x1DC), 0.127990812f);
    *(f32 *)(d + 0x1DC) = t;
    *(s32 *)(a0 + 0x78) = func_0038DBD8((func_0038D0B0(t) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039D150 */
