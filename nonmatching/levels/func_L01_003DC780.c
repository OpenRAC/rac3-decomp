/* r2g (2026-11-30, no closer): the early branch's rate as if/else (33) or `== 0 ? :` order (33), rate / 2.0f (33), an `m = obj + 0xC0` local for the two calls (189). regalloc.py: obj 11 refs/146 insns (0.226) vs hero 8/110 (0.218); retail's order needs hero >= 9 refs or obj live >= 152 insns outside hero's range. */
/* w3b (2026-11-30): the explicit func_L01_003DC690 prototype above Vars_003DC780 lets the snippet check see the
 * f32 parameter (33 diff with the divs row; without it the call was unprototyped, fptodp, 51). */
/* func_L01_003DC780 (Claude wave 14 r74, 2026-11-28). Replaces the earlier draft of this function (Codex wave 10 near miss). */
/* r74 wave 14 (2026-11-28), from the Codex wave 10 draft (which no longer compiled in L01_003D9510.c: its own
 * func_L01_003DC690 prototype conflicted with the file's definition). Changes: the file's func_L01_003DC690(u8 *, u8 *,
 * vu0_q *, f32) prototype; func_L01_00448690 with the sibling 003DC690's prototype (f32 (void *, s32, f32, f32));
 * one function-scope `rate` used by both the early branch and the final call (retail keeps it in f0 and moves it to
 * f12 with mov.s, because the same pseudo must not be f12 while -pi/2 is loaded there in the first branch).
 * With the metadata row `func_L01_003DC780 0 1` (divs_nops; retail has one nop before the second div.s only) it is
 * 33 diff (93 without it). Left: obj/hero in s2/s3 swapped (global allocation order; a hero pointer local, the
 * prototypes and statement order do not change it), and the VU0 copy block's order: retail loads target into vf1
 * before the temp1 copy and stores temp2 from vf2 (sub1 result in vf2), here the copies come first and sub1's result
 * is in vf1 (vec_sub_ab/vec_sub_ba give the same schedule). */
#include "common.h"
/* localdecomp:start func_L01_003DC780 */
#include "vu0.h"
extern s32 D_001A71A0[];
typedef struct { u8 pad[0xD0]; vu0_v4 pos; u8 padE0[0x25C0-0xE0]; u8 *target; u8 pad25C4[0x2850-0x25C4]; s32 alive; } Hero_003DC780;
extern Hero_003DC780 D_001A4BE0_003DC780;
extern f32 D_001DF520_sda __attribute__((section(".sdata")));
extern f32 D_001DF524_sda __attribute__((section(".sdata")));
extern s32 D_001DF510_sda __attribute__((section(".sdata")));
extern s32 D_001DF50C_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DF520_sda, 4");
__asm__(".extern D_001DF524_sda, 4");
__asm__(".extern D_001DF510_sda, 4");
__asm__(".extern D_001DF50C_sda, 4");
extern void func_L01_003DC690(u8 *, u8 *, vu0_q *, f32);
typedef struct { vu0_v4 dir; f32 life; s32 ticks; u8 *target; s32 state; f32 speed; } Vars_003DC780;
void func_L01_003DC780(u8 *obj, Vars_003DC780 *vars) {
    extern f32 func_L01_00448690(void *, s32, f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern u8 *func_00382348(void);
    extern s32 func_00382498(s32, s32);
    vu0_v4 gravity, delta, target, copy, half;
    vu0_v4 temp0, temp1, temp2, temp3;
    u8 *state;
    f32 rate;
    if (vars->target == 0) {
        rate = D_001A71A0[0] ? D_001DF524_sda : D_001DF520_sda;
        func_L01_00448690(obj + 0xF4, 0, -1.5707964f, rate * 0.5f);
        func_0038D308(obj + 0xC0, obj + 0xF0);
        func_0038CE20(vars, obj + 0xC0, vars->speed);
        return;
    }
    if (vars->target == D_001A4BE0_003DC780.target) {
        if (D_001A4BE0_003DC780.alive <= 0) {
            vars->target = 0;
            return;
        }
        qzero(&gravity);
        gravity.z = -0.120000005f;
        { f32 distance=func_0038CF00(&D_001A4BE0_003DC780.pos,obj + 0x10);
        func_0038CE20(&delta,&gravity,distance / vars->speed); }
        vec_add_ba(&target,&D_001A4BE0_003DC780.pos,&delta);
        func_0038CE20(&half,D_001A4BE0_003DC780.target + 0xC0,0.5f);
        vec_add_ba(&target,&half,&target);
        vec_copy(&temp0,obj + 0x10);
        vec_copy(&temp3,&D_001A4BE0_003DC780.pos);
        vec_copy(&temp1,obj + 0x10);
        vec_sub_ab(&temp2,&target,&temp0);
        vec_sub_ab(&temp3,&temp3,&temp1);
        vec_copy(&delta,&temp2);
        vec_copy(&gravity,&temp3);
        if (func_0038CE68(&delta,&gravity) < 0.3f) {
            *(vu0_q *)&target = *(vu0_q *)(&D_001A4BE0_003DC780.pos);
        }
    } else {
        state=func_00382348();
        if (state && *(f32 *)state <= 0.0f) {
            vars->target = 0;
            return;
        }
        if (vars->target == 0 || (vars->target)[0x20] == 0xFE || (vars->target)[0x20] == 0xFD) {
            vars->target = 0;
            return;
        }
        *(vu0_q *)&target=*(vu0_q *)(vars->target + 0x10);
        if (state) target.z += *(f32 *)(state + 0x10);
        qzero(&gravity);
        gravity.z = -0.120000005f;
        { f32 distance=func_0038CF00(&target,obj + 0x10);
        func_0038CE20(&delta,&gravity,distance / vars->speed); }
        vec_add_ab(&target,&target,&delta);
    }
    vec_sub_ab(&delta,&target,obj + 0x10);
    if (*(f32 *)(vars->target + 0x18) - 10.0f < *(f32 *)(obj + 0x18)) {
        if (vars->ticks > D_001DF510_sda) vars->ticks=func_00382498(D_001DF50C_sda,D_001DF510_sda);
    } else if (target.z < *(f32 *)(obj + 0x18)) {
        vars->target = 0;
    }
    *(vu0_q *)&copy=*(vu0_q *)&target;
    if (vars->target == D_001A4BE0_003DC780.target) rate = D_001DF520_sda; else rate = D_001DF524_sda;
    func_L01_003DC690(obj, (u8 *)vars, (vu0_q *)&copy, rate);
}
/* localdecomp:end func_L01_003DC780 */
