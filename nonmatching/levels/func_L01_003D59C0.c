/* c7 (2026-12-06): where retail's record copies come from. Not cse (it folds plain copies): combine, after cse,
 * splits an address `(vars + off) + t` into `vars + t` plus the offset, one new pseudo per store, and reload_cse
 * then turns the equal sums into copies of the first (as in matched func_L01_003FF4E8, D_L01_001E6850[idx].v[k]).
 * `p = (u8 *)vars + off; *(vu0_v4 *)(p + index * 0x60) = ...` gives the copies (a1 -> a2, a3, a0), but split as
 * vars + t where retail has t + vars, and store 0 shares record's pseudo (s0): 82; with record set after the
 * call 83; no record at all (every field through p + index * 0x60) 77, t then crosses the calls. Retail's li 0x60
 * in the call's delay slot is reorg filling it from after the call ($s0 is not call-clobbered). Forms where fold
 * sees the constant (vars + 0x20 + index * 0x60, struct arrays, &field + stride) reassociate it: 83-86. */
/* r2h (2026-11-30, nobetter, 80 with the divs row): retail's five record stores use five copies of the record pointer
 * (a1, s0, a0, a2, a3); tried: an inline (r, off, src) store helper (81), the record as a struct of five vectors (80),
 * a by-value vector helper (96), one helper storing all five (80), an inline record accessor per store (83) and an
 * identity inline around record (80): cse always folds the copies into one base. */
/* PAL near miss (Codex wave 10): near miss: 80 words differ with the file's flags.
 * Worker's note: 80 diff c07.log with injected divs 1: branch bodies reproduce PAL; residual GPR allocation, repeated vector-copy address temporaries and tail scheduling/length; c01/c02/c05 detailed logs; no MATCH
 */
#include "common.h"
/* localdecomp:start func_L01_003D59C0 */
#include "vu0.h"
void func_L01_003D59C0(M_3D41E8 *obj, s32 index, void *position, void *matrix,
                       f32 speed, f32 radius, f32 duration, f32 size, f32 acceleration) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_L01_00443B18(void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    V_3D41E8 *vars = obj->x68;
    u8 *record;
    switch (vars->x3D0) {
    case 1:
        velocity.x = func_003824E0(2.0f, 4.0f) * speed * 0.0200000014f;
        velocity.y = func_003824E0(3.0f, vars->x3D2 + 4.0f) * speed * 0.0200000014f * 0.5f;
        if (func_00382468(2)) velocity.y = -velocity.y;
        velocity.z = func_003824E0(0, 1.0f) * 0.0200000014f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        func_L01_00443B18(&velocity, speed * 4.0f * 0.0200000014f);
        velocity.z = func_003824E0(0, 4.0f) * 0.0200000014f;
        func_L01_00443B18(&point, radius);
        point.z = func_003824E0(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    record = (u8 *)vars + index * 0x60;
    func_0038D000(&velocity, &velocity, matrix);
    *(vu0_v4 *)(record + 0) = point;
    *(vu0_v4 *)(record + 0x20) = point;
    *(vu0_v4 *)(record + 0x30) = velocity;
    *(vu0_v4 *)(record + 0x10) = velocity;
    *(vu0_v4 *)(record + 0x40) = *(vu0_v4 *)((u8 *)obj + 0xF0);
    *(f32 *)(record + 0xC) = func_003824E0(duration * 0.75f, duration * 1.25f) * 2.0f * 3.14159274f / 50.3333321f;
    *(f32 *)(record + 0x1C) = func_003824E0(acceleration * 0.75f, acceleration * 2.0f);
    *(f32 *)(record + 0x4C) = func_003824E0(size * 0.5f, size * 1.5f);
    *(s32 *)(record + 0x50) = 0;
    record[0x54] = 0;
    *(s32 *)(record + 0x5C) = 0;
    *(s32 *)(record + 0x58) = 0;
    *(s32 *)(record + 0x38) = 0;
    record[0x55] = 0x7F;
    func_0038CF68((vu0_v4 *)(record + 0x30), (vu0_v4 *)(record + 0x30), 1.0f);
}
/* localdecomp:end func_L01_003D59C0 */
