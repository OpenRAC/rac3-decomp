/* p11 (2026-12-07, nobetter, 9): the blend again, with the compiler source (EE gcc global.c, jump.c, haifa-sched.c).
 * - global.c find_reg: pass 1 never takes a register nobody has used yet and pass 2 takes the lowest one without
 *   a conflict, so retail's sp in $f5 needs a real conflict with dot's $f4 (no preference route).
 * - dbr's backward scan can lift an insn from above the compare into the bc1f slot, so retail's slot order (sp's
 *   load in the bc1f slot, ac's in the `b` slot) fits `sp = D_L01_001DE3D4` standing before the test. The matched
 *   twin func_L01_003C7D38 (src/levels/shared/L01_003C7560.c) has its then arm as `t3 = ...; a = ...;` and its
 *   slots in that order, which points the same way. But with the default before the test cse1 reuses sp for the
 *   else arm's load (x.c.cse: one D_L01_001DE3D4 left), and retail reloads it. Not stopped by: ternary clamps
 *   (4 forms, 478-481), a clamp through a pointer (inline helper, local pointer, scale+clamp helper: 478).
 * - The twin's form (dot variable reused for the first result, `k` temporary copied at the end) does not carry
 *   over: retail keeps dot in $f4 and the result in $f5. Temporary-then-copy forms: 9, 9, 9, 15.
 * - Not available here: jump.c's `x = a` hoists (single-insn arms only; the `t = exp` forms need BRANCH_COST 3,
 *   the 5900 has 1); interblock scheduling (regions are inner loops or a whole loopless function of at most 10
 *   blocks). In block 9 sched1 cannot put the sp add above ac's mul without a dependence (identical chains). */
/* w16x (2026-12-03): 9 diff at all 12 places (tools/check.py, file line), now with the HONEST prototype order.
 * The old 9 depended on a steering form: the alias func_L01_003ABE88_003AC000 declared with the f32 BEFORE the
 * out pointer (ABI-equivalent reorder). With the matched/majority order (u8 *, Points *, s32, void *out, f32 t;
 * sibling func_L05_0032A360 and func_0038CDF8 take the f32 last) the old draft is 39 (o/o+0x10 in s4/s3).
 * Fix: the end-of-chain mode code written without gotos, with the mode-1 body written out in its own arm:
 *   if (o[0x20] == 5 && C58 != 0) { MODE1 } else if (o[0x20] != 5 && seg >= ...) { ARM2 }
 *   else if (CHECK) { MODE1 } else { ARM3 }
 * jump2 cross-jumps the two MODE1 copies back into retail's one block; before reload the copy adds 2 refs and
 * 28 insns to o (o 4*23/486 = 0.189 beats the o + 0x10 temp 10/54 = 0.185, so o gets s3 like retail).
 * Left (9 rows): arm-3 vec_sub (4 rows, p-pointer form) and sp in $f4 instead of $f5 (5 rows).
 * - Arm 3 with the two-add form (retail's addu + move) is 23: path 4*17/225 = 0.302 beats the pts temp
 *   (path + 0x10, C54 arm) 3/10 = 0.300; retail needs path live >= 227 or pts <= 9. Live lengths are taken
 *   after sched1. Tried (no change or worse): C54 then/else statement orders (36 perms; D60 copy first in the
 *   else arm gives pts 9 and the right registers but sched order differs: 14), top statement orders,
 *   end-flag forms (else-arm `end = 0` gives path 227 but a bnel and loses the 1.0 $f20 cse; with a `one`
 *   variable it keeps $f20 but path still swaps: 29), tails written in both C54 arms (393), then/else swapped
 *   (44+), Points-style base pointer q->b/q->a (one path ref, no copy: 500), do{}while(0) around C54 parts
 *   (395+, block layout changes), normalise call written in each top arm (527), g reuse for the D14 tail (29).
 * - sp $f5: in retail sp must conflict with dot. Block-9 sched1 always issues both dot muls before the sp add,
 *   so the conflict must come from the then-arm sp load sitting before the `dot <= 0` branch (retail has it
 *   in the bc1f delay slot and ac's load in the `b` slot; ours has the reverse). sched1 does no interblock
 *   motion in a loopless function, so the original probably loaded the sp default before the branch in a
 *   form cse does not reuse for the else-arm lerp (retail reloads D_L01_001DE3D4 there). Not found. */
/* w12c round 2: no rac1/rac2/rac4 port found (searched seg+1 point subs, 0xD6C, remaining-distance loops;
 * rac2 L15_00435B68 gorn path code is different). Sibling func_L05_0032A4D8 has the same arm-3 asm.
 * sp $f5: all 32 forms of the two lerps (a+(b-a)*t, (b-a)*t+a, a+t*(b-a), t*(b-a)+a, each order) give
 * 9-11; an inline clamp helper, sp = A before the if (cse then reuses sp for A), and a separate weight
 * variable all give 478+. Path +2 insns (would allow the two-add arm 3): end-flag else-arm forms give the
 * right priorities but break the 1.0f reuse in $f20 (430); == 0 / ++ / reversed test: no change;
 * then-arm copy via a struct copy of path->pts[0]: no change. func_L01_003ABE88's body passes $f12
 * through to func_0038CDF8 untouched, so adding `f32 t` (in either position) to its definition keeps
 * it matching; the alias is used here so the file is unchanged. */
/* w12c (2026-12-02): 9 diff at all 12 places (tools/check.py; was 201 measured with the per-caller
 * prototype). Changes from the previous draft, each measured with the .lreg priorities:
 * - no `op` variable: `o + 0x10` written at each use (gcse makes the temp; retail's s3/s4 shape).
 * - func_L01_003ABE88 called through the alias func_L01_003ABE88_003AC000 with the f32 BEFORE the
 *   pointer: (u8 *, Points *, s32 index, f32 t, void *out) - same registers, but the $f12 move is
 *   emitted before $a3, so the o + 0x10 temp lives one insn longer: 1818 < o's 1834 (o gets s3).
 * - func_L01_003ABF48 called through the alias func_L01_003ABF48_003AC000: in level 16 this code calls
 *   0x3C1048 (func_L01_003C7C80's identical copy), not ABF48's place there (3 jal rows at level 16).
 * - C54 path order: D14 update, D60 copy, D6C = dist (retail's block order); copy first gives the
 *   right pts/path registers (pts len 9) but a different block order (14 diff).
 * - top arm 3 as `p = &path->pts[seg]; vec_sub_ba(&dir, p + 1, p)`: one path ref fewer (16: path
 *   2844 < pts 3000, retail's s2/s1), but its 4 rows differ (addiu+addu instead of retail's
 *   addu + move, which the two-add form `&path->pts[seg + 1], &path->pts[seg]` gives with 17 refs).
 *   With the two-add form: 23 diff (path/pts s1/s2 swapped). Retail probably has 17 refs and path
 *   live 2+ insns longer from something not found (tried: top statement orders, end flag forms,
 *   C54 statement orders/duplicated tails, mode-chain forms).
 * Left (5 rows): sp in $f4 instead of $f5 (retail's sp conflicts with dot: sp born before dot's
 * last use). In sched1 the ac mul (dot's last use) always issues before the sp add in the else
 * block (latencies), so no source order fixes it. Tried: then/else swapped, defaults before the if,
 * ac first, lerp inline helpers (value and pointer out), separate weight variable, +=/stepwise forms. */
/* s3 (2026-11-30): 30 -> 24 aligned differences: the s[] arrays read through a struct (((State_003AC000 *)s)->xC80[...]), which gives retail's addu $v0, $s0, $v0 operand order. A variant without the op variable (o + 0x10 everywhere, `if (C58 == 0) goto check; goto mode1;`) is structurally closer (every row a register rename or one of five float rows) but counts higher: two priority near-ties (path 3022 against pts 3000; the o + 0x10 temporary 1852 against o 1834; retail has the other order in both) and sp in $f5 against $f4. */
/* func_L01_003AC000 (Claude wave 14 r60, 2026-11-28). First draft kept here. */
/* w6b (2026-11-30): 203 diff (tools/check.py, level 01, from 428). Needs the file's func_L01_003ABE88_003AC000 to take
 * the fifth f32 (`void func_L01_003ABE88_003AC000(u8 *, Points_003ABE88 *, s32, void *out, f32 t)`, passed on as
 * func_0038CDF8(out, &a, &b, t), the prototype the other files give func_0038CDF8): that definition still
 * MATCHes with it (checked at level 01), and this draft is measured with it in the file. New here: the call
 * result goes into u and is copied to g (`u = call; *(D14) = u; ... g = u; u = u - seg;`, retail's f12/f2),
 * and a named `op = o + 0x10` set before `end = 0` plus again in the r = 2 arm (retail rebuilds s4 there),
 * which gives retail's o/op (s3/s4) and path/pts (s2/s1) registers. Left: op's addiu is scheduled above the
 * func_003C41A0 call (retail sets it just before `beqz end`; set there, the s3/s4 pair swaps back: 290),
 * f3/f4/f5 in the speed/accel terms, a0/a1 order at the third call. */
#include "common.h"

/* func_L01_003AC000 (fresh entry, first draft; sibling of func_L05_0032A4D8, whose draft it follows).
 * Under the file's line and context: 428 positional differences (p10/check.py, level 01), but only 78
 * rows LCS-aligned. Part of that is a prototype the file has wrong: func_L01_003ABE88_003AC000 (defined earlier in
 * this file) takes a fifth f32 that it passes through in $f12 to func_0038CDF8 (its body never touches
 * $f12, so the matched definition still matches with `f32 t` added and passed on); retail sets $f12 for
 * both calls here (u = g - seg, 1.0 on the end path, h - seg), and with the file's 4-argument prototype
 * those computations are dead. With the 5-argument prototype (tools/check.py --no-context, same C) it is
 * 64 aligned rows, and what is left is register allocation: o/o+0x10 in s4/s3 where retail has s3/s4,
 * path/path+0x10 in s1/s2 where retail has s2/s1, the speed term in $f4 instead of $f5, and g kept in
 * $f12 with a copy in $f2 in retail. Structure that matched: the mode selection as a goto chain (retail
 * has no mode variable: st == 5 jumps straight to the check or to the end-of-path aiming), the clamp
 * limits written inline (D * 0.017453292f, negated in place), 0.00040000002f (0x39D1B718), fabs_asm,
 * the three vec_sub helpers in retail's load orders. */

/* localdecomp:start func_L01_003AC000 */
#include "vu0.h"
extern u8 *D_L01_0021F6C0[];
extern u8 *D_L01_001E0100;
extern f32 D_L01_001DE3C4 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C4, 4");
__asm__(".extern D_L01_001DE3C8, 4");
extern f32 D_L01_001DE3C8;
__asm__(".extern D_L01_001DE3D0, 4");
extern f32 D_L01_001DE3D0;
__asm__(".extern D_L01_001DE3D4, 4");
extern f32 D_L01_001DE3D4;
__asm__(".extern D_L01_001DE3D8, 4");
extern f32 D_L01_001DE3D8;
__asm__(".extern D_L01_001DE3DC, 4");
extern f32 D_L01_001DE3DC;
__asm__(".extern D_L01_001DE3E0, 4");
extern f32 D_L01_001DE3E0;
__asm__(".extern D_L01_001DE3E4, 4");
extern f32 D_L01_001DE3E4;
__asm__(".extern D_L01_001DE3E8, 4");
extern f32 D_L01_001DE3E8;
__asm__(".extern D_L01_001DE3EC, 4");
extern f32 D_L01_001DE3EC;
__asm__(".extern D_L01_001DE3F0, 4");
extern f32 D_L01_001DE3F0;
__asm__(".extern D_L01_001DE3F4, 4");
extern f32 D_L01_001DE3F4;
__asm__(".extern D_L01_001DE3F8, 4");
extern f32 D_L01_001DE3F8;
__asm__(".extern D_L01_001DE3FC, 4");
extern f32 D_L01_001DE3FC;
__asm__(".extern D_L01_001DE400, 4");
extern f32 D_L01_001DE400;
__asm__(".extern D_L01_001DE404, 4");
extern f32 D_L01_001DE404;
__asm__(".extern D_L01_001DE408, 4");
extern f32 D_L01_001DE408;
__asm__(".extern D_L01_001DE40C, 4");
extern f32 D_L01_001DE40C;
__asm__(".extern D_L01_001DE410, 4");
extern f32 D_L01_001DE410;
extern void func_0038CF68(u8 *, Vec4 *, f32);
extern f32 func_0038CE68(Vec4 *, u8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_L01_003ABD10(u8 *object, u8 *state, f32 value);
extern f32 func_L01_003ABD60(u8 *object, Path_003ABD60 *path, s32 *index, f32 position, f32 distance);
extern void func_L01_003ABE88_003AC000(u8 *object, Points_003ABE88 *points, s32 index, void *out, f32 t);
extern void func_L01_003ABF48_003AC000(u8 *obj, s32 unused, Vec4 *a2, f32 *out1, f32 *out2);

typedef struct {
    u8 pad0[0xC80];
    s32 xC80[4];
    u8 padC90[0x10];
    s32 xCA0[4];
    u8 padCB0[0xD0C - 0xCB0];
    s32 xD0C;
} State_003AC000;
s32 func_L01_003AC000(u8 *o, u8 *s) {
    extern f32 func_0038CED8(void *);
    extern f32 func_0038CF00(void *, void *);
    Vec4 dir;
    Vec4 pos;
    Vec4 rot;
    Vec4 tgt;
    Vec4 d2;
    f32 tmp;
    s32 seg;
    Path_003ABD60 *path;
    u8 *t;
    f32 f;
    f32 g;
    f32 h;
    f32 dot;
    f32 lim;
    f32 sp;
    f32 ac;
    f32 k;
    f32 u;
    s32 r;
    s32 end;

    path = (Path_003ABD60 *)D_L01_0021F6C0[*(s32 *)(s + 0xD10)];
    t = D_L01_001E0100 + (((State_003AC000 *)s)->xC80[((State_003AC000 *)s)->xD0C] << 7);
    pos.q = *(u128_t *)(o + 0x10);
    f = func_L01_003ABD10(o, s, D_L01_001DE3C8 * *(f32 *)(s + 0xC6C));
    if (*(f32 *)(s + 0xD14) < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], s + 0xD60);
    } else {
        seg = *(f32 *)(s + 0xD14);
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, s + 0xD70, &path->pts[seg]);
        } else {
            Vec4_003AB448 *p = &path->pts[seg];
            vec_sub_ba(&dir, p + 1, p);
        }
    }
    func_0038CF68((u8 *)&dir, &dir, 1.0f);
    dot = func_0038CE68(&dir, o + 0xC0);
    if (dot <= 0.0f) {
        sp = D_L01_001DE3D4;
        ac = D_L01_001DE3DC;
    } else {
        dot = dot * D_L01_001DE3D0;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        sp = D_L01_001DE3D4 + (D_L01_001DE3C8 - D_L01_001DE3D4) * dot;
        ac = D_L01_001DE3DC + (D_L01_001DE3D8 - D_L01_001DE3DC) * dot;
    }
    k = *(f32 *)(s + 0xC6C);
    sp = sp * k;
    ac = ac * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    func_003C41A0(&tmp, s + 0xD18, f, ac * 0.00040000002f, ac * 0.00040000002f, sp * 0.020000001f);
    r = 0;
    u = func_L01_003ABD60(s, path, &seg, *(f32 *)(s + 0xD14), *(f32 *)(s + 0xD18));
    *(f32 *)(s + 0xD14) = u;
    end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        end = 1;
    }
    g = u;
    u = u - seg;
    if (end && 1.0f <= u) {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC54) != 0) {
            if (func_0038CF00(o + 0x10, &path->pts[0]) < D_L01_001DE3C4) {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)(path->count - 1);
                *(u128_t *)(s + 0xD60) = *(u128_t *)&path->pts[0];
                *(f32 *)(s + 0xD6C) = -1.0f;
            } else {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)path->count;
                *(u128_t *)(s + 0xD60) = *(u128_t *)(o + 0x10);
                *(f32 *)(s + 0xD6C) = func_0038CF00(o + 0x10, &path->pts[0]);
            }
            seg = *(f32 *)(s + 0xD14);
            u = *(f32 *)(s + 0xD14) - seg;
        } else {
            r = 2;
            u = 1.0f;
            *(f32 *)(s + 0xD14) = g - *(f32 *)(s + 0xD18) / path->pts[seg].v[3];
        }
    }
    func_L01_003ABE88_003AC000(s, (Points_003ABE88 *)path, seg, o + 0x10, u);
    if (*(s32 *)(s + 0xC4C) != 0 && *(s16 *)(s + 0x44) == 1) {
        vec_sub_ba(&dir, s + 0x30, o + 0x10);
        func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = func_0038DAB8(rot.f[1], -func_0038D160(func_0038CED8(&dir), dir.f[2]));
        if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
            rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
        } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
            rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
        }
        rot.f[2] = func_0038D160(dir.f[0], dir.f[1]);
    } else {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC58) != 0) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else if (o[0x20] != 5 && seg >= path->count - ((State_003AC000 *)s)->xCA0[((State_003AC000 *)s)->xD0C]) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(t + 0x78);
        } else if (((0.0f < *(f32 *)(s + 0xD6C) && seg == -1) || (*(f32 *)(s + 0xD6C) < 0.0f && seg == 0)) && !(o[0x20] == 5 && *(s32 *)(s + 0xC70) == -1 && seg == -1)) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else {
            lim = *(f32 *)(s + 0xD18) * D_L01_001DE3E0;
            if (D_L01_001DE3E4 < lim) {
                lim = D_L01_001DE3E4;
            } else if (lim < D_L01_001DE3E8) {
                lim = D_L01_001DE3E8;
            }
            h = func_L01_003ABD60(s, path, &seg, *(f32 *)(s + 0xD14), lim);
            seg = h;
            func_L01_003ABE88_003AC000(s, (Points_003ABE88 *)path, seg, &tgt, h - seg);
            vec_sub_ab(&d2, &tgt, o + 0x10);
            rot.f[0] = 0.0f;
            rot.f[1] = -func_0038D160(func_0038CED8(&d2), d2.f[2]);
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[2] = func_0038D160(d2.f[0], d2.f[1]);
        }
    }
    func_L01_00448890(o + 0xF4, rot.f[1], s + 0xD54, D_L01_001DE3F4 * 0.017453292f * 0.00040000002f,
                      D_L01_001DE3F4 * 0.017453292f * 0.00040000002f, D_L01_001DE3F8 * 0.017453292f * 0.020000001f, 0);
    func_L01_00448890(o + 0xF8, rot.f[2], s + 0xD58, D_L01_001DE3FC * 0.017453292f * 0.00040000002f,
                      D_L01_001DE3FC * 0.017453292f * 0.00040000002f, D_L01_001DE400 * 0.017453292f * 0.020000001f, 0);
    rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(s + 0xD58) * *(f32 *)(s + 0xD18) * D_L01_001DE410);
    if (D_L01_001DE404 * 0.017453292f < rot.f[0]) {
        rot.f[0] = D_L01_001DE404 * 0.017453292f;
    } else if (rot.f[0] < -(D_L01_001DE404 * 0.017453292f)) {
        rot.f[0] = -(D_L01_001DE404 * 0.017453292f);
    }
    func_L01_00448890(o + 0xF0, rot.f[0], s + 0xD50, D_L01_001DE40C * 0.017453292f * 0.00040000002f,
                      D_L01_001DE40C * 0.017453292f * 0.00040000002f, D_L01_001DE408 * 0.017453292f * 0.020000001f, 0);
    rot.q = *(u128_t *)(t + 0x70);
    if (r == 2) {
        if (D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF0), rot.f[0]))
            || D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF4), rot.f[1]))
            || D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF8), rot.f[2]))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003AC000 */
