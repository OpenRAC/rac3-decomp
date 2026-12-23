#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003ADE98 (src/levels/shared/L03_003AD8C8.c): 0.125664 -> 0.10472 */
typedef struct { u8 p0[0x34]; u16 h34; } RingTintMoby;
extern void func_003C1A40(RingTintMoby *, s32, s32, s32, s32);

/* localdecomp:start func_L03_003AC560 */
extern f32 func_00389380(f32, f32);
extern s32 PulseColor(s32, s32, f32);

/* Advances a phase angle in the moby's state block and recolours two render commands with
 * PulseColor from the two given colours and that phase. */
void ring_game_pulse_ring_us(u8 *a0, s32 a1, s32 a2) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    f32 x = func_00389380(*(f32 *)(pv + 0x10), 0.104719765f);
    *(f32 *)(pv + 0x10) = x;
    func_003C1A40(*(RingTintMoby **)pv, PulseColor(a1, a2, x), 14, 14, 14);
    func_003C1A40(*(RingTintMoby **)(pv + 0x30), PulseColor(a1, a2, *(f32 *)(pv + 0x10)), 14, 14, 14);
}
/* localdecomp:end func_L03_003AC560 */
