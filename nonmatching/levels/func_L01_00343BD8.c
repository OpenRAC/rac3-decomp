/* k11 (2026-12-11, Opus 5.5): MATCH at 34 of 34 places with the file's line, and the file's other functions still
 * match with it in place. A first version declared D_L01_001DD2A0 as an unknown-size array to keep it out of small
 * data; the honesty review rejected that (docs/build/globals.md: give the real type and the attribute) and rewrote
 * it as the real 8-byte type with section(".data"), which is this file. Not moved to src/ yet: the rewrite needs
 * its own independent review, and two comments are still to write: on `(cls = hc) == 0x1ADA || cls == 0 || cls ==
 * 0x1853` (retail tests the sign-extended class) and on the `flag = D_L01_001D673C;` snapshot (its only effect is
 * gcse's table size). */
/* k9/b2 retake3 (2026-12-10): ck1 530 diff at level_01, but masked diff (sp offsets masked, difflib) 215 vs the 419
 * draft's 226 and the length is now retail's 922 (was 926). Changes: no collide helper; one `hit` in the caller,
 * each arm spelled `if (FB640()) hit = 1; else hit = FA5F0() != 0;`, then `if (hit) { class filter -> hit = 0;
 * if (hit) explode(); }`. That gives retail's shared FA5F0 tail and the filter after the merge; the raw count rises
 * only because the PRE spill slots rotate again (&vB0 now first at 0x124; retail 0x11C=&tmp110, 0x120=&tmp114,
 * 0x124=self+0xC0, 0x128=self+0xE0, 0x12C=self+0x10, 0x130=&vB0). Restore the collide helper to get back 419.
 * Findings:
 *  - Slot rotation is about 15 rows: a probe padding the RTL count (dead pairs in the last trail loop) gives 404-420
 *    with period 16 (gcse expression-table size max_cuid/2 picks the bucket order). Not usable (dead code).
 *  - First trail loop: `v->trail[k] = (&v->trail[k])[-1];` gives retail's pointer loop (len 920) but flips global's
 *    order: self (75 refs, live 800, prio 5625) beats k (28 refs, live 204, 5490), so k/self swap $s3/$s4. k needs
 *    >= 29 refs or live <= 199. Init-loop and loop-test spellings and separate counters did not help.
 *  - Target loop: `u8 *h = D_001A4BE0;` gives retail's lui/addiu + lw 0x25C0 and beqz/beq shape, but h is
 *    rematerialised instead of held in $s1 across func_004C8258 (455).
 *  - First hit arm: retail `beqz v0 -> FA5F0; a1 = 1; b join; nop`, hit in $a1; ours `bnez -> join; a2 = 1`. Tried
 *    the 16 combos of if/else, inverted if, `hit = 1; if (!x)`, and `else if (FA5F0) hit = 1` per arm: none better.
 *  - Explode loop: retail keeps three separate func_00446760 calls (weave, unk_81, else; the first two identical,
 *    f12 = unk_74 loaded before the weave test) and does not hoist 0x1ADA; ours cross-jumps arms 1/2 and hoists
 *    0x1ADA into $s5. Tried: unk_74 into a local first (217), nested else (215), &info through a pointer (222).
 *  - Texture copy: packed, aligned(2), union, __builtin_memcpy, memcpy all leave the ldl/ldr base as %hi/%lo pairs. */
/* k9/c3 foundation (2026-12-10): 419 diff at all 34 places (ckall, same at every place); the draft compiles on today's base
 * (extern vu0_q D_001A4C60 + func_003C2880(void *)). Counterpart: rac2 UpdateTargetSeekingProjectile_pal
 * (src/pal/levels/shared/L00_003CD850-cc.c:147, 0.657) for trail/wobble/hit/steer; the weave, explode and texture-puff
 * parts are rac3-only. No div.s in the function (no divs_nops row needed). Texture copy: retail
 * `lui $3,%hi(D_001DD2A0)` (hoisted into the delay slot of the bnez on func_0038CAD0's result, shared by both
 * paths into the block), `addiu $5,$3,%lo`, ldl/ldr 7/0($5), sdl/sdr to 0xE0($sp). Tried, all still 419 (no row
 * moved, so the tex form is not what the 419 rows hang on): `Tex *tp = &D; tex = *tp;`, `(Tex*)(s32*)` cast copy,
 * __builtin_memcpy(&tex, &D, 8), static const pointer; field-by-field copy through a pointer is worse (742).
 * Most promising for the Opus agent: the trail-loop strength reduction (item 3 below) and the PRE spill order. */
/* k9/b2 (2026-12-10): still 419 at level_01 (the draft now compiles on this base: extern vu0_q D_001A4C60, (void *) for
 * func_003C2880). rac2 twin: UpdateTargetSeekingProjectile_pal in rac2's src/pal/levels/shared/L00_003CD850-cc.c:147
 * (no weave/explode/texture parts; same trail, wobble, hit and steer logic). Its forms tried here: the tether flag read
 * into a local before trail_timer (419), the init trail loop as trail[k + 1] = trail[k] + step from k = 0 (422), its
 * trailing empty for (i = 2; i >= 0; i--); loop (497). */
/* w8d (2026-12-02): 850 -> 419 diff (check.py, level 01; same 419 at 02/09/30), 926 insns vs retail 922,
 * 390 aligned diff rows (was 636). File line unchanged. What changed and why:
 *  - Frame/slots: gcc 2.95 never frees block-scope locals here (scratch test: `{ H a; } { V4 b; }` gets two
 *    slots), but an inline function's locals ARE freed. Retail shares 0xE0 between the hit info (0x30), aim
 *    (0xE0) + tmp (0xF0) and the 8-byte texture pair (0xE0), so the hit block is an inline helper
 *    (explode_00343BD8); tmp110/114/118 then land at 0x110-0x118 as in retail, frame 0x1A0.
 *  - collide_00343BD8 inline helper called from both arms (weave && age >= 13 / not weave) with the class filter
 *    inside: retail has two FB640 calls and one shared FA5F0 tail (cross-jump). Written as
 *    `if (FB640()) hit = 1; else hit = FA5F0() != 0;` (the `||` form merged both copies). Class as u16 with
 *    (s16) compares gives retail's lhu + range test + sll/sra.
 *  - init tmpC0 = vB0 * 0.01 (retail a1 = $16 = sp+0xB0, not self+0xD0); velocity add vec_add_ba;
 *    D_L01_001EAA18 as u8 *[] (lui form); constants 0.017453292f, 0.020000001f, 0.749f, 0.751f, 0.036000002f,
 *    0.24000001f; max/speed scale as one call with s set in each arm; tmpD0.w = -1.0f before the puff;
 *    textures as a local copy of D_L01_001DD2A0 (struct {s32 v[2]}: retail ldl/ldr/sdl/sdr to 0xE0).
 *  - wander: each axis its own scoped sn/w and `aim.y += K < w ? sn * K : sn * w;` (retail regs per axis
 *    differ, so separate pseudos); z uses sn = f() + 1.0f (else fold distributes the +1).
 *  - steer block NOT inline (retail keeps &tmpD0 in $s1 and &aim in $s3: gcse reaching regs need caller-level
 *    call-arg pseudos; an inline param &tmpD0 is substituted as a constant). Steer target order is
 *    `if (r && !flag) B; else if (flag) A; else C;`.
 * Left: (1) tex lands at 0x100 not 0xE0 (aim/tmp in the main body are never freed; making steer inline fixes the
 * slot but loses the $s1/$s3 pseudos); (2) PRE spill-slot order 0x11C.. rotates (self+0x10/&vB0 first) whenever
 * the RTL count moves; retail is pure reaching-reg order (&tmp110, &tmp114, self+C0, self+E0, self+10, &vB0);
 * (3) first trail loop (D_DAFEC) is not strength-reduced: cse turns `k--` into a copy of the k-1 temp, so loop.c
 * finds no biv; `(&v->trail[k])[-1]` or a pointer fixes the loop (retail form) but drops k's priority below
 * self (0.549 vs 0.565) and swaps $s3/$s4 everywhere (665); (4) hit loop: retail keeps the weave and unk_81 arms
 * separate (not cross-jumped); (5) self+0xD0 in $s7 (retail $s6), hit var in $a2 (retail $a1).
 * Also tried: aim as f32[4]/aligned FVECTOR (no slot reuse, mode/freeing), duplicated collide code in both arms
 * (922 insns, 374 rows but 529 diff: spill order rotated), wander if/else arms, w > K compares. */
/* func_L01_00343BD8 (Claude wave 14 r59, 2026-11-28). First draft kept here. */
/* w7b (2026-11-30): D_001A4C60 is now vu0_q in L01_00340670.c, so the draft uses its declaration
 * (&D_001A4C60). vB0 = { -0.3f } plus vB0.w = 1.0f gives retail's sq-clear of vB0 (masked 359 to 354);
 * aim block-scoped in the target block (tmpF0 folded into it) and info block-scoped in the hit block gives
 * retail's 0x1A0 frame: 850 diff, 406 exact / 329 masked aligned rows (was 464/359). Left: self+0xC0/0xD0 in
 * s0/s1 (retail s1/s0), the spilled address slots 0x11C-0x130 (retail: &tmp110, &tmp114, self+0xC0,
 * self+0xE0, self+0x10, &vB0 in that order; here 0x120.. with self+0xC0 first), the init trail loop's
 * pointer now walks trail[k] from k = 1 (403/326 rows), the target search loop's registers. */
/* PAL first draft (wave 14 r59, 2026-11-28) from the native port's functional C (nonmatching/functional/), made to
 * compile under its file's line (L01_00340670.c: -O2 -G8 -fopt-stack -mno-check-zero-division -fno-sched-interblock
 * @ps2as -mvu0-use-vf0-vf2): 814 diff (p10 check, level 01), functional C as is 908. Changed: the state test as
 * switch (self[0x20]) { case 0: init, falling into case 1: update; break; case 2: free; return; } (retail's decision
 * tree and block order), vA0/vB0 as initialized locals (retail clears both with sq), the vector adds as vu0.h
 * vec_add_ab (retail's lqc2/vadd.xyz/sqc2: init vB0 += pos, the trail loop, update vB0 += pos), the init's
 * func_0038CF68(&tmpC0, self + 0xD0, 0.01f) (retail a1 = self+0xD0, not &vB0), func_0013D3E0's name, D_L01_001D673C
 * (level data, gp form, .extern hint). Retail frame 0x1A0 (here 0x1B0): outgoing args 0x00-0x8F, oldpos 0x90, vA0 0xA0,
 * vB0 0xB0, tmpC0 0xC0, tmpD0 0xD0, aim and the hit info SHARE 0xE0 (block-scoped; tmpF0 is aim itself),
 * tmp110/114/118 at 0x110-0x118, spills 0x11C-0x130. Block-scoped aim/info gives the 0x1A0 frame but 860 here;
 * registers: retail self s4, self+0xC0 s1, self+0xD0 s0, init loop counter s3. */
#include "common.h"

/* localdecomp:start func_L01_00343BD8 */
typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 trail[4];      /* 0x10..0x4F: position history, newest first */
    u8 *target;           /* 0x50 */
    s32 unk_54;           /* 0x54 */
    f32 wander_a;         /* 0x58 */
    f32 wander_b;         /* 0x5C */
    f32 speed;            /* 0x60 */
    f32 phase64;          /* 0x64 */
    f32 max_speed;        /* 0x68 */
    s16 light;            /* 0x6C (low half: puff counter) and 0x6E (light handle) */
    s16 light_h;
    f32 accel;            /* 0x70 */
    f32 unk_74;           /* 0x74 */
    u8 rgba[4];           /* 0x78 */
    u8 search;            /* 0x7C */
    u8 trail_timer;       /* 0x7D */
    u16 life;             /* 0x7E */
    u8 weave;             /* 0x80 */
    u8 unk_81;            /* 0x81 */
    u8 pad82[2];
    f32 weave_phase;      /* 0x84 */
    f32 weave_rate;       /* 0x88 */
} Missile_00343BD8;
typedef struct { s32 v[2]; } Tex_00343BD8;
typedef struct { vu0_v4 dir; u8 *source; s32 w14; u8 b18; u8 b19; u16 h1A; f32 f1C; s32 w20; } Hit_00343BD8;
typedef union {
    struct { vu0_v4 a; vu0_v4 aim; vu0_v4 dir; } v;
    struct { vu0_v4 a; Hit_00343BD8 hit; } h;
    struct { vu0_v4 a; Tex_00343BD8 pair; } t;
} Info_00343BD8;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
extern vu0_q D_001A4C60;
extern s32 D_L01_001DAFEC;
extern u8 *D_L01_001EAA18[];
extern u8 D_L01_001EAA30[];
extern s32 D_001A71A0[];
extern s16 D_001A4F48[];
extern Tex_00343BD8 D_L01_001DD2A0 __attribute__((section(".data")));
extern u8 D_001A4BE0[];
typedef struct { u8 pad[0x25C0]; u8 *player; } Hero_00343BD8;
extern u8 *D_L01_001EEA80[];
extern s32 func_0013D3E0(void);
extern void func_L01_004C84D8(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004CAC40(void *, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, s32);
extern s32 func_L01_004C8258(s32, u8 *);
extern void func_L01_004C81F0(s32, u8 *, s32);
extern s32 func_L01_003FB640(f32, void *, s32, u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L01_0034C9F0(u8 *, s32, u8 *);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern void func_L01_00451290(void *, void *, s32);
extern void func_L01_004512E8(void *, void *);
extern u8 *func_00382348(void *);
extern void func_L01_0044C3C0(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L01_004CB2D8(void);
extern u8 *func_L01_00473268(u8 *, u8 *, s32, s32, s32, f32);
extern void func_L01_004C8668(s32);
extern void func_L01_004C8598(s32);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_00404A10(void (*)(void *), void *);
extern void func_L01_00344C78(char *);

void func_L01_00343BD8(u8 *self) {
    Missile_00343BD8 *v = *(Missile_00343BD8 **)(self + 0x68);
    vu0_v4 oldpos;
    vu0_v4 vA0 = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 vB0 = { -0.3f };
    vu0_v4 tmpC0;
    Info_00343BD8 info;
    s32 tmp110, tmp114, tmp118;
    s32 k, hit, flag;
    f32 d, len, travelled;

    vB0.w = 1.0f;
    func_L01_004C84D8((s32)self);
    *(u16 *)(self + 0x96) += 1;
    switch (self[0x20]) {
    case 0: {
        s32 r;
        self[0x20] = 1;
        r = func_0013D3E0();
        v->phase64 = 0.0f;
        v->light = r % 2;
        func_0038CF68(self + 0xC0, v, 1.0f);
        func_0038CE90(self + 0xD0, self + 0xC0, &vA0);
        func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
        func_0038CE90(self + 0xE0, self + 0xD0, self + 0xC0);
        func_0038D000(&vB0, &vB0, self + 0xC0);
        func_L01_004CAB30(self + 0x10, self + 0x10);
        func_L01_004CAC40(v, v);
        vec_add_ab(&vB0, &vB0, self + 0x10);
        func_0038CF68(&tmpC0, &vB0, 0.01f);
        v->trail[0] = vB0;
        for (k = 1; k < 4; k++) {
            vec_add_ab(&v->trail[k], &v->trail[k - 1], &tmpC0);
        }
        v->trail_timer = 2;
    }
    case 1:
    /* 343D7C: per-frame update */
    v->phase64 = v->phase64 - 0.1f;
    if (v->phase64 <= -8.0f) {
        v->phase64 = v->phase64 + 8.0f;
    }
    if (v->target != 0) {
        if (v->search == 0) {
            if ((s8)v->target[0x20] < 0 || *(s32 *)(v->target + 0x98) == 0 || v->target == self) {
                v->target = 0;
            }
            if (v->target == 0) {
                s32 cnt, i;
                if (v->weave != 0 && *(u16 *)(self + 0x96) >= 0x33) {
                    cnt = func_003D4D00(self + 0x10, 0, 30.0f, self, 0);
                } else {
                    cnt = func_003D4D00(self + 0x10, 0, 15.0f, self, 0);
                }
                for (i = 0; i < cnt; i++) {
                    u8 *obj = D_L01_001EEA80[i];
                    s16 cls;
                    if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
                        continue;
                    }
                    cls = *(s16 *)(obj + 0xAA);
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (obj == ((Hero_00343BD8 *)D_001A4BE0)->player) {
                        continue;
                    }
                    if ((*(u8 **)(obj + 0x24))[0x46] != 5) {
                        continue;
                    }
                    if (func_L01_004C8258((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj) != 0) {
                        func_L01_004C81F0((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj, 0xC8);
                        v->target = obj;
                        break;
                    }
                }
            }
        }
    }
    oldpos = *(vu0_v4 *)(self + 0x10);
    func_0038CF68(self + 0xC0, v, 1.0f);
    func_0038CE90(self + 0xD0, self + 0xC0, &vA0);
    func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
    func_0038CE90(self + 0xE0, self + 0xD0, self + 0xC0);
    if (v->weave != 0) {
        f32 k1 = 0.017453292f;
        len = func_0038CEA8(v);
        info.v.a = *(vu0_v4 *)(self + 0xC0);
        v->weave_phase = func_0038DAB8(v->weave_phase, v->weave_rate * k1);
        func_0038D890(v, &info.v.a, self + 0xD0, v->weave_phase * k1);
        func_0038D890(v, v, self + 0xE0, v->weave_phase * k1);
        func_0038CF68(v, v, len);
    }
    vec_add_ba(self + 0x10, self + 0x10, v);
    tmp110 = v->life;
    if (func_0038CAD0(&tmp110) != 0) {
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    v->life = (u16)tmp110;
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f
        || *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f
        || *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
        self[0x20] = 2;
        *(vu0_v4 *)(self + 0x10) = oldpos;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    vB0.x = -0.3f; vB0.y = 0.0f; vB0.z = 0.0f; vB0.w = 1.0f;
    func_0038D000(&vB0, &vB0, self + 0xC0);
    vec_add_ab(&vB0, &vB0, self + 0x10);
    func_L01_004CAB30(&vB0, &vB0);
    *(f32 *)(self + 0xD4) *= 0.5f;
    *(f32 *)(self + 0xE8) *= 0.5f;
    hit = 0;
    if (v->weave != 0) {
        if (*(u16 *)(self + 0x96) >= 0xD) {
            if (func_L01_003FB640(0.25f, self + 0x10, 0x10, self) != 0) {
                hit = 1;
            } else {
                hit = func_003D3CB0(&oldpos, self + 0x10, 0x10, self, 0) != 0;
            }
            if (hit && D_L01_001EAA18[0] != 0) {
                u16 hc = *(u16 *)(D_L01_001EAA18[0] + 0xAA);
                s16 cls;
                if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (func_L01_003FB640(0.25f, self + 0x10, 0x10, self) != 0) {
            hit = 1;
        } else {
            hit = func_003D3CB0(&oldpos, self + 0x10, 0x10, self, 0) != 0;
        }
        if (hit && D_L01_001EAA18[0] != 0) {
            u16 hc = *(u16 *)(D_L01_001EAA18[0] + 0xAA);
            s16 cls;
            if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = func_003D4D00(self + 0x10, 0, 1.0f, self, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = *(u16 *)(D_L01_001EEA80[i] + 0x34);
            s16 cls;
            f32 dmg;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = *(s16 *)(D_L01_001EEA80[i] + 0xAA);
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            dmg = v->unk_74;
            if (v->weave != 0) {
                func_L01_00446760(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else if (v->unk_81 != 0) {
                func_L01_00446760(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else {
                func_L01_00446760(&info.h.hit, self, 0x110000, v, dmg);
            }
            info.h.hit.b18 = 5;
            info.h.hit.b19 = 3;
            info.h.hit.h1A = *(u16 *)(self + 0xAA);
            func_L01_00446978(D_L01_001EEA80[i], &info.h.hit);
            if (v->weave == 0) {
                func_L01_0034C9F0(D_L01_001EEA80[i], 0xA2, *(u8 **)(self + 0xB8));
            }
        }
        if (v->weave != 0) {
            func_003A52A0(0, 0, self);
            func_L01_003303B8(D_L01_001EAA30, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            func_L01_0044BB30(self, D_L01_001EAA30, 0, 1.0f, 13.0f);
        }
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (v->max_speed < v->speed) {
            s = v->max_speed * 0.020000001f;
        } else {
            s = v->speed * 0.020000001f;
        }
        func_0038CF68(v, v, s);
    }
    v->speed = v->speed + v->accel * 1.44f;
    if (v->target != 0) {
        u8 *r = func_00382348(v->target);
        func_L01_00451290(v->target, &info.v.a, 1);
        flag = D_L01_001D673C;
        if (r != 0 && flag == 0) {
            func_0038CE20(&info.v.aim, v->target + 0xE0, *(f32 *)(r + 0x10));
            vec_add_ab(&info.v.aim, &info.v.aim, v->target + 0x10);
        } else if (flag != 0) {
            func_L01_004512E8(self, &info.v.dir);
            func_0038CF68(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, v->target + 0x10);
        } else {
            info.v.aim = *(vu0_v4 *)(v->target + 0x10);
        }
        d = func_0038CF00(self + 0x10, &info.v.aim);
        if (v->rgba[3] != 0) {
            if (d < 1.5f) {
                d = 0.0f;
            }
        } else if (d < 0.25f) {
            d = 0.0f;
        }
        if (D_L01_001D673C == 0 && D_L01_001D6740 == 0 && D_001A4F48[0] == 0) {
            info.v.aim.y += func_0038D0B0(v->wander_b) * (d * 0.749f > 0.749f ? 0.749f : d * 0.749f);
            info.v.aim.x -= func_0038D098(v->wander_b) * (d * 0.751f > 0.751f ? 0.751f : d * 0.751f);
            info.v.aim.z += (func_0038D0B0(v->wander_a) + 1.0f) * (d * 0.5f > 0.5f ? 0.5f : d * 0.5f);
        }
        if (v->rgba[3] != 0) {
            func_L01_0044C3C0(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 1.0f);
        } else {
            func_L01_0044C3C0(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 0.25f);
        }
    }
    travelled = func_0038CF00(self + 0x10, &oldpos);
    info.v.a.w = -1.0f;
    tmp114 = v->rgba[2];
    if (func_0038CAD0(&tmp114) != 0 || v->rgba[2] == 0) {
        info.t.pair = D_L01_001DD2A0;
        if (!(v->weave != 0 && func_L01_0040E548(self + 0x10, &D_001A4C60) > 900.0f) && func_L01_004CB2D8() == 0) {
            func_L01_00473268(self, (u8 *)&info.v.a, info.t.pair.v[v->light % 2], v->rgba[0], v->rgba[1], travelled * 0.5f);
        }
        v->light = v->light + 1;
    }
    v->rgba[2] = (u8)tmp114;
    v->wander_b = func_0038DAB8(v->wander_b, func_003824E0(0.01f, 0.1f));
    v->wander_a = func_0038DB00(v->wander_a, func_003824E0(0.025f, 0.25f));
    tmp118 = v->trail_timer;
    if (D_L01_001DAFEC != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &v->trail[k];
            p[0] = p[-1];
            func_L01_004CAB30(p, p);
        }
        v->trail[0] = vB0;
    } else if (func_0038CAD0(&tmp118) != 0) {
        for (k = 3; k > 0; k--) {
            v->trail[k] = v->trail[k - 1];
        }
        v->trail[0] = vB0;
        tmp118 = 2;
    }
    v->trail_timer = (u8)tmp118;
    break;
    case 2:
        func_L01_004C8668(v->light_h);
        func_L01_004C8598(D_001A71A0[0]);
        func_003C2880((void *)self);
        return;
    }
    if (self != 0 && self[0x20] != 0xFE && self[0x20] != 0xFD) {
        func_L01_004CAB30(self + 0x10, self + 0x10);
        func_L01_004CAC40(v, v);
        func_L01_004C8688(v->light_h, v, 0);
    }
    func_L01_00404A10((void (*)(void *))func_L01_00344C78, self);
}
/* localdecomp:end func_L01_00343BD8 */
