#include "common.h"

/* localdecomp:start func_L18_004614F8 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4840(f32 *q, void *axis, f32 angle);
extern void func_0038D850(void *out, void *a, void *b);

/* Wobbles a moby by tilting its rotation rows: turns rows 1 and 2 about row 0 and rows 0 and 2
   about row 1 by small angles taken from two phases, then advances the phases. */
void func_L18_004614F8(u8 *moby, f32 *phase_a, f32 *phase_b, f32 amplitude, f32 speed_a, f32 speed_b) {
    f32 turn[4];
    f32 angle;

    angle = amplitude * func_0038D0B0(*phase_a) * func_0038D0B0(*phase_b);
    func_003C4840(turn, moby + 0xC0, angle);
    func_0038D850(moby + 0xD0, moby + 0xD0, turn);
    func_0038D850(moby + 0xE0, moby + 0xE0, turn);
    angle = amplitude * func_0038D0B0(*phase_a) * func_0038D098(*phase_b);
    func_003C4840(turn, moby + 0xD0, angle);
    func_0038D850(moby + 0xC0, moby + 0xC0, turn);
    func_0038D850(moby + 0xE0, moby + 0xE0, turn);
    *phase_a = func_0038DAB8(*phase_a, speed_a);
    *phase_b = func_0038DAB8(*phase_b, speed_b);
}
/* localdecomp:end func_L18_004614F8 */
