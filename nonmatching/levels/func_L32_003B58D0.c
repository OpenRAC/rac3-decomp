/* p13 (2026-12-07): MATCH (242/242) under the line '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division
 * @ps2as'. What closed the last 27 rows:
 * - the fade stored as a wrap, `a0->alpha = (s32)func_003C4088(f21, f20, f0) % 256;` (27 -> 22, the family's lever);
 * - func_L03_0034B440 called float-first with the age before the life, as the matched func_L32_003A7F48 does
 *   (22 -> 15: retail loads the age into $f12, the life into $f13);
 * - the particle as a struct (P_003B58D0) instead of `*(f32 *)(a0 + N)` casts (15 -> 0). A store through a cast
 *   is a scalar at a varying address, and gcc 2.95's true_dependence() then lets nothing fixed cross it; a store
 *   to a struct member at a varying address cannot alias a scalar at a fixed address, so the loads of
 *   D_L32_001DEE90 and D_L32_001DEEAC move above the x/z and colour stores, as retail has them.
 * The file's line is still the plain estimate; func_L32_003B5828 (the file's other function) matches under the
 * two-flag line too, so the whole file can take it, no cut: the line is the user's decision, not changed here. */
/* s3 (2026-11-30): 15 -> 12 aligned differences (check.py --flags='-mvu0-use-vf0-vf2 @ps2as'): the life argument of func_L03_0034B440 converted into a block-scoped local before the call and the age converted in the argument (`f32 life = (f32)*(s16 *)(a1 + 8); vol = f(1, 0, 0, (f32)*(s16 *)(a0 + 0xA), life, 1.0f);`): the two conversions are then in retail's order (age into $f12 first). Left: age / life in $v1 / $v0 (retail $v0 / $v1), addiu $a0, 1 issued early, and the D_L32_001DEE90 / D_L32_001DEEAC loads later than retail's. No gain: age and life both as s32 locals, age alone as a local, cur and life both float locals, the (f32, f32, f32, s32, s32, s32) prototype, D_L32_001DEE90 read into a local after the call (15 each); a sweep of every extern's .sdata attribute, .extern size, return type and parameter order (15). */
/* Wave 13 (r29, 2026-11-28) replaces the earlier draft of this function (shared-2 worker draft (2026-11-16); round 12 (s4) notes). */
/* w4c (2026-11-30): 27 diff (24 aligned) under '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division
 * @ps2as' (tools/check.py --flags "-mvu0-use-vf0-vf2 @ps2as"; the divs row 'func_L32_003B58D0 2' is now in
 * config/levels/divs_nops.txt). Changes: vec_add_ab from vu0.h for the position add (the asm block: 88 there, the
 * helper 81), and D_L32_001DEE90 passed straight to func_0038DBD8 (81 -> 27; r = D_L32_001DEE90 cost a move).
 * Left: the join block's argument conversions (retail lh a0+0xA first, so it fills the beql slot, then 1.0, then
 * a1+8; ours a1+8 first, the cur local makes no difference), and the D_L32_001DEE90 / f20 / 0x3B80 constant
 * placement around func_0038DBD8. Needs a cut: this is the last function of L32_003B5828.c (no @ps2as); the next
 * file L32_003B5C98.c is @ps2as without -mvu0-use-vf0-vf2, so it needs its own file at 0x003B58D0. */
/* func_L32_003B58D0, wave 13 (r29): plain C under its file's own line (-O2 -G8 -fopt-stack
   -mno-check-zero-division): 213 diff positional with an injected divs row 'func_L32_003B58D0 2'
   (wave10/p10/check.py, first placement); 29 words when both sides are aligned with difflib (the
   wave 12 r04 version was 216 positional / 47 aligned). Changed against the wave 12 version: the
   table byte is read as r = D_L32_001DEEC8[func_00382498(0, 2)]; *(D_0021FAEC[0] + r) (retail's
   v1/v0 registers); the core pointer is D_0021FAEC (the name level C uses); a0+0xA is converted
   into a local before the func_L03_0034B440 call; D_L32_001DEE90 is read into r right after that
   call (retail's early gp load and the join block's load order, both exact now); the tail is
   f21 = lo; f20 = f21 + D * x * hi * (1/256) (retail's mul before the jal and add.s f20,f21,f20 in
   its delay slot). Still differs: 6.2831855f and 0.2f become .lit4 gp loads where retail has
   lui/ori/mtc1 at (SN Ps2EeAs li.s: the file needs @ps2as on its line), so every word after
   +0x74 is shifted; mtc1 zero,f21 sits inside retail's VU0 sequence (one asm block cannot take it;
   the vu0.h helpers need -mvu0-use-vf0-vf2); addiu a0,1 is scheduled six insns early before
   func_L03_0034B440; r's register (v1) gives lw v1 + move a1 and f3/f1 for the a0+0x10 sum where
   retail loads a1 directly and uses f1/f0; the 1/256 constant is loaded before D_L32_001DEEAC.
   NEEDS divs row 'func_L32_003B58D0 2' and the line '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack
   -mno-check-zero-division @ps2as' (or a file of its own with it). */
#include "common.h"

/* localdecomp:start func_L32_003B58D0 */
#include "vu0.h"
extern f32 D_L32_001DEEC0;
__asm__(".extern D_L32_001DEEC0, 4");
extern f32 D_L32_001DEEC4;
__asm__(".extern D_L32_001DEEC4, 4");
extern s32 D_L32_001DEEC8[2];
__asm__(".extern D_L32_001DEEC8, 8");
extern f32 D_L32_001DEED4;
__asm__(".extern D_L32_001DEED4, 4");
extern f32 D_L32_001DEED8;
__asm__(".extern D_L32_001DEED8, 4");
extern f32 D_L32_001DEEDC;
__asm__(".extern D_L32_001DEEDC, 4");
extern s32 D_L32_001DEE90;
__asm__(".extern D_L32_001DEE90, 4");
extern s32 D_L32_001DEE94;
__asm__(".extern D_L32_001DEE94, 4");
extern s32 D_L32_001DEE98;
__asm__(".extern D_L32_001DEE98, 4");
extern f32 D_L32_001DEEB0;
__asm__(".extern D_L32_001DEEB0, 4");
extern f32 D_L32_001DEEB4;
__asm__(".extern D_L32_001DEEB4, 4");
extern f32 D_L32_001DEEAC;
__asm__(".extern D_L32_001DEEAC, 4");
extern u8 *D_0021FAEC[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_003B58D0;

typedef struct { u8 b0, b1, b2, b3; s32 color; u8 alpha; u8 pad9; s16 age; f32 size; f32 x, y, z, w; } P_003B58D0;
void func_L32_003B58D0(P_003B58D0 *a0, u8 *a1) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_L32_003B6618(void *);
    extern void func_003C2F58(void *, s32, void *);
    extern f32 func_0038CEA8(f32 *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_L30_0034DBA0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_0038DBD8(f32, s32, s32);
    extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    f32 vec[4] __attribute__((aligned(16)));
    u8 *m;
    u8 *n;
    u8 *v;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 ang;
    f32 len;
    f32 cur;
    f32 vol;
    s32 r;
    f32 f0;

    if (a1 != 0) {
        m = *(u8 **)a1;
        n = *(u8 **)(a1 + 4);
        v = *(u8 **)(m + 0x68);
        if (m != 0 && v != 0 && n != 0) {
            if (*(u16 *)(a1 + 0xA) & 1) {
                f22 = func_003824E0(0.0f, D_L32_001DEEC0);
                ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
                vec[0] = func_0038D098(ang) * f22;
                vec[2] = func_0038D0B0(ang) * f22;
                vec[1] = 0.0f;
                r = func_L32_003B6618(m);
                if (r == -2) {
                    a0->age = 0;
                    return;
                }
                if (r == -1) {
                    func_003C2F58(m, 1, &a0->x);
                } else {
                    func_003C2F58(m, r % 8 + 2, &a0->x);
                }
                vec_add_ab(&a0->x, &a0->x, vec);
                a0->y = a0->y + D_L32_001DEEDC;
                f0 = func_003824E0(0.0f, 1.0f);
                if (D_L32_001DEEC4 < f0) {
                    f0 = func_003824E0(D_L32_001DEED8, D_L32_001DEED4);
                    *(f32 *)(a1 + 0x10) = f0 * *(f32 *)(v + 0x140);
                    *(f32 *)(a1 + 0x14) = f0 * *(f32 *)(v + 0x148);
                } else {
                    len = func_0038CEA8((f32 *)(v + 0x140));
                    func_0038CF68(vec, vec, len * func_003824E0(0.0f, 0.2f));
                    *(f32 *)(a1 + 0x10) = *(f32 *)(v + 0x140) + vec[0];
                    *(f32 *)(a1 + 0x14) = *(f32 *)(v + 0x148) + vec[2];
                }
                *(s32 *)(a1 + 0x18) = func_L30_0034DBA0(D_L32_001DEE94, D_L32_001DEE98);
                a0->size = func_003824E0(D_L32_001DEEB4, D_L32_001DEEB0);
                a0->b3 = n[0x10];
                r = D_L32_001DEEC8[func_00382498(0, 2)];
                a0->b2 = *(D_0021FAEC[0] + r);
                if (func_003824E0(0.0f, 1.0f) < 0.5f) {
                    a0->b3 = 0x48;
                    a0->size = a0->size * 1.5f;
                } else {
                    a0->b3 = 0x44;
                }
            }
            vol = func_L03_0034B440((f32)a0->age, (f32)*(s16 *)(a1 + 8), 1.0f, 1, 0, 0);
            a0->x = a0->x + *(f32 *)(a1 + 0x10);
            a0->z = a0->z + *(f32 *)(a1 + 0x14);
            a0->color = func_0038DBD8(vol, *(s32 *)(a1 + 0x18), D_L32_001DEE90);
            f21 = (f32)(*(u16 *)(a1 + 0xE) & 0xFF);
            f20 = f21 + D_L32_001DEEAC * (f32)*(s16 *)(a1 + 8) * (f32)(*(u16 *)(a1 + 0xE) >> 8) * 0.00390625f;
            f0 = func_L03_0034B148(a0->age, *(s16 *)(a1 + 8), 0.0f);
            a0->alpha = (s32)func_003C4088(f21, f20, f0) % 256;
            a0->size = a0->size * ((f32)a0->age / (f32)(a0->age + 1));
        }
    }
}
/* localdecomp:end func_L32_003B58D0 */
