/* p12 (2026-12-07): MATCH with split addresses. With the byte store written as a wrap,
 * `d->shade = (s32)lerp(...) % 256;` (as matched func_L30_00343E10), this C gives 243 of 243 with
 * `--flags=-msplit-addresses` (14 before), i.e. on the line `-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as`
 * (cut at 0x3B6370, 8-aligned at all 6 places). On the file's own line (-mno-split-addresses) it gives 5 (19
 * before): retail has the compiler's split `lui $a0, 0x22` for D_L03_0021F2D4, which that line cannot produce.
 * The other words came from combine's USE insns: the remainder's quotient part is folded away at the byte store
 * and combine leaves `(use (reg))` insns at the head of the block, which take scheduler slots and emit no code.
 * Left to do: the file cut. */
/* w16d (2026-12-03, nobetter): re-measured 14 diff / 5 aligned rows at all 6 places on "-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as" (cut at 0x3B6370; 8-aligned at all places), 19 on the file line; no steering form in the draft, the count does not depend on one. gcc source read: jump2 runs AFTER sched2 (checked with -dJ), LOG_LINKS persist into sched2, and alias.c gives vars (loaded from m->vars, base 0) a conflict with every d/s access, so in one block the lh d->age always waits 2 cycles on the vars->size swc1; the flush (>32 pending mems) and barrier paths need a block too long or loop notes that also hold the 0xFFFFFF/128.0 loads. Retail needs the store and the constants in one block and the loads free of the store: no plain-C shape found. Tried: colour operand orders (shift first 21, 128*age 14, age/life*128 16, u32 cast 14, + for | 15), const-qualified reads (14), store+colour in each arm (180), store in each arm (28). No twin in src/ or rac1/2/4 by constants. */
/* F (2026-12-02, nobetter): 19 (11 aligned) on the file's line, 14 (6 aligned) with --mode S, unchanged; the function
 * needs split addresses, so a match also needs a file cut at 0x3B6370. The li.s 1/256 rows need the lh d->age right
 * after the vars->size swc1. That needs either a store-to-load dependence of cost 1 or less (anti/output, as after a
 * sched barrier), or the loads in another block at sched2. sched1 already makes the same choice (store luid 1, li.s
 * fills t4). do { vars->size = d->size; } while (0) (rac2 cd_shutdown precedent) gives the anti dependence but also
 * holds 0xFFFFFF/128.0 after the store (S 18, 13 aligned); around the colour statement it gives S 51. Flag probes
 * (-fno-schedule-insns2: 48; -fno-sched-interblock and -fno-sched-spec: no change) rule out a flag. */
/* s7 (2026-12-01): 5 aligned rows confirmed (sched2 -dR -fsched-verbose-5): the vars->size store (insn 270) holds the three loads after it (lh d->age, lh s->life, lw d->color) 2 cycles, so li.s 1/256 (insn 335) fills the free cycle; retail issues the lh in the next cycle, so in retail either alias analysis saw no overlap between that store and the loads, or they were in different blocks at sched2 time (a jump that jump2 deletes later). gcc 2.95's alias rules give no plain-C way for vars (read through m->vars) not to overlap d or s. Storing vars->size at the end of both arms: 28. */
/* s6 (2026-12-01): with --mode S and the divs row (now in config/levels/divs_nops.txt) this draft is 5 aligned rows, against 15 on the file's own line: the function is split-address code and needs a cut (func_L03_003B6180 before it needs non-split). The 5 rows are one thing: li.s 0.00390625 ($f3) is issued before the lh / lh / lw loads here and after them in retail. Second scheduling pass (-dR -fsched-verbose-5): the three loads are queued for 2 cycles behind the vars->size store, and the constant load is the only ready memory insn in the free cycle. Retail has no such free cycle. Writing the store at the end of both arms puts the constant right but takes the 0xFFFFFF and 128.0 loads out of the shared block (14 rows); -fstrict-aliasing: 149. */
/* r2e (2026-11-30, nobetter): 14 in S mode stays (divs row injected, then removed). New forms: vars->size stored through m->vars (133), the colour's age read into a block s32 local (14). */
/* PAL draft (2026-11-21, Promises): written from level 3's assembly. Its file is
 * src/levels/shared/L03_003B6180.c (the cut at 0x3B6180, 2026-11-22), with the flags
 * -O2 -G8 -fopt-stack -mno-check-zero-division -mno-split-addresses @ps2as, which
 * func_L03_003B6180 needs (8 differences in split-address mode).
 * 19 differences (tools/check.py, levels 03 and 05, the file's flags) with a
 * config/levels/divs_nops.txt row "func_L03_003B6370 2 0 0" (retail has two nops before the first
 * div.s; add the row when it lands, after the last func_L03_ row); 134 without it.
 * Left: in the kind 0/3/6 block retail reaches D_L03_0021F2D4 through gcc's split form (lui $a0,
 * lw $v0, %lo($a0)), which needs split addresses; this file's -mno-split-addresses gives the
 * assembler's macro (lui $v0; lw $v0). And the 1/256 constant is loaded at the top of the alpha
 * block where retail loads it just before the first mul.s (both scheduling passes place it).
 * With --mode S (split addresses), this C gives 14, all in the 1/256 placement; func_L03_003B6740
 * matches in both modes, so a second cut at 0x3B6370 would give it split addresses, but not a
 * match. Done here: D_L03_0021F2D4 as an unsized array read at [0] (23 -> 21 in S mode), and the
 * stores in the order colour, sound, size, age (19; S mode 14; colour, size, sound, age: 21 in
 * S mode; the sound read into a local before the size store: 14 in S mode).
 * Tried for the constant: / 256.0f, the fade without (f32) casts (14 in S mode); earlier: four
 * store orders, / 256.0f, a pointer local for D_L03_0021F2D4 (23), read before the kind test (42);
 * the alpha fade as a static inline helper at both sites (23); the tint terms before the first fade
 * (137); a switch on the kind (230).
 *
 * w3a (2026-11-30): in S mode the 1/256 li.s fills the stall after the vars->size store (its lh d->age reload depends on that store); retail issues the lh straight after the store and the li.s only after the `and`, as if the reload did not depend on the store. Six orders of the hi product (`life * (tint * c)`, `c * life * tint`, `tint * life * c`, `tint * c * life`, the add last, `/ 256.0f` inside): 15 to 26 aligned, none better than the draft's 15; -fstrict-aliasing (diagnostic) 65. */
#include "common.h"

/* localdecomp:start func_L03_003B6370 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B6370;

typedef struct {
    u8 pad0[0x24];
    s32 kind;
    u8 pad28[0x18];
    f32 size;
} Vars_003B6370;

typedef struct {
    u8 pad0[0x10];
    V4_003B6370 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_003B6370 *vars;
} Moby_003B6370;

typedef struct {
    Moby_003B6370 *m;
    s32 on;
    s16 life;
    u16 flags;
    u16 padC;
    u16 tint;
    f32 x, y, z;
} Src_003B6370;

typedef struct {
    u8 pad0[2];
    u8 sound;
    u8 pad3;
    u32 color;
    u8 shade;
    u8 pad9;
    s16 age;
    f32 size;
    V4_003B6370 pos;
} Dst_003B6370;

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern u8 *D_L03_0021F2D4[];
extern u32 D_L03_001DEA34_003B6370;
__asm__(".extern D_L03_001DEA34_003B6370, 4");
extern f32 D_L03_001DEA30_003B6370;
__asm__(".extern D_L03_001DEA30_003B6370, 4");

void func_L03_003B6370(Dst_003B6370 *d, Src_003B6370 *s) {
    Moby_003B6370 *m;
    Vars_003B6370 *vars;
    s32 on;
    f32 a;
    f32 r;
    f32 lo;
    f32 hi;
    s32 life;
    s32 k;

    if (s == 0) {
        return;
    }
    m = s->m;
    on = s->on;
    vars = m->vars;
    if (m == 0 || on == 0) {
        return;
    }
    if ((u8)(m->state + 3) < 3 || vars == 0) {
        d->age = 0;
        return;
    }
    if (s->flags & 1) {
        a = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        r = func_003824E0(0.25f, 0.6f);
        d->pos = m->pos;
        d->pos.x += r * func_0038D098(a);
        d->pos.y += r * func_0038D098(a);
        d->pos.z += r * func_0038D0B0(a);
        s->x = m->pos.x;
        s->y = m->pos.y;
        s->z = m->pos.z;
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->color = D_L03_001DEA34_003B6370;
            d->sound = *D_L03_0021F2D4[0];
            d->size = 63000.004f;
            d->age = 30;
        } else {
            d->color = 0x88028820;
            d->sound = func_00382498(1, 2);
            d->size = D_L03_001DEA30_003B6370 * 210000.0f;
            d->age = (func_00382498(20, 120) * 5 + 2) / 6;
        }
        vars->size = d->size;
        d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
        life = s->life;
        lo = s->tint & 0xFF;
        hi = lo + (f32)life * (f32)(s->tint >> 8) * 0.00390625f;
        d->shade = (s32)func_003C4088(lo, hi, func_L03_0034B148(d->age, life, 0.0f)) % 256;
    }
    d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
    if (vars != 0) {
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->size += (210000.0f - vars->size) / (f32)s->life;
        }
    }
    d->pos.x += m->pos.x - s->x;
    s->x = m->pos.x;
    d->pos.y += m->pos.y - s->y;
    s->y = m->pos.y;
    d->pos.z += m->pos.z - s->z;
    s->z = m->pos.z;
}
/* localdecomp:end func_L03_003B6370 */
