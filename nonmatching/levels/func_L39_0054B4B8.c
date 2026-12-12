/* k11 (2026-12-11, Opus 5.5): MATCH at 15 of 15 places with the file's line (with --no-context and with the
 * context below). TO CHECK THIS FILE: in L39_0054AC10.c, P_0054AC10's pad54[4] becomes s32 w54, pad6C u8 b6C and
 * pad6E u8 b6E. The honesty review rejected three constructs: a local `s32 hitpos = 1;` stored for reload's sake,
 * the dead store `m->bBC = hitpos = 1;` (sched1 and local-alloc), and `track = (vars->b6C != 4) ? 0 : track;` (a
 * plain if gives the same bytes). Without them the earlier draft's 9 remains the best. */
/* k9 a5 retake4 continuation (2026-12-10): still 9 rows (b3's struct form above); the u128 pointer form of the
 * forced block (b8's order, `*(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&m->pos;`) matches that block exactly
 * and leaves the 13 rotation rows. -dg dumps: a0 enters the spill set ("Spilling reg 4") only in the struct
 * form, at insn 1698 (the sb); the pointer form spills only v0/v1 (+vf1/vf2) in every reload pass.
 * Retail's a0 cannot come from the forced block's sb or its `forced = 1`: retail's sb uses v1 inherited from
 * forced's output reload (`addiu v1, 1; sw v1, 0xdc`), so v1 held no live pseudo there and the need picked v1.
 * Spill set = union of every insn's need (lowest free reg in REG_ALLOC_ORDER, reload1.c 3858), so the adder can
 * be anywhere, and its own reload must be a0 in the final code (lw a0 of track at the f18 test, lw a0 of locked
 * at the LOS test, or a constant such as `addiu a0, 1` in the b6E block / the w68 message).
 * Untested candidate: the TI value at the forced block's sq as a reload (TI pseudo with no hard reg, REG_EQUIV
 * 0x10(s3), local-alloc.c update_equiv_regs): in the pointer form's sched1 order the -1 (insn 1715) is set before
 * the sq (1705), so at the sq v0 holds &D.v20 and v1 the -1 and the reload would land in a0; sched2 can hoist the
 * lq a0 to the top of the block and sink the addiu v1, -1: final code identical to retail. Nothing found in C
 * leaves that pseudo unallocated (no call in its life, global/local always find a free register, a mem-to-mem
 * TI move does not exist), and the same holds for an unallocated constant-1 pseudo in the b6E block.
 */
/* k9 b3 retake4 (2026-12-10): 9 rows at all 15 places (was 13). Same requirements as b8's note below
 * (P_0054AC10 member names w54/b6C/b6E in src/levels/shared/L39_0054AC10.c, the vq_* helpers in vu0.h).
 * Change: the forced block copies the position as a plain struct assignment, `D_L39_0025F740.v20 = m->pos;`
 * (the other two copies stay `*(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&v20;`). All 13 rotation rows are
 * then right. The 9 rows left are all inside the forced block: the struct form addresses D_L39_0025F740 from
 * its base (lui/addiu -0x8c0, offsets 0x18/0x1c/0x20) where retail builds &D.v20 (-0x8a0) and derives the
 * base from it (addiu a1, v0, -0x20), the u128 pointer form's shape; and `sb` reloads forced from 0xdc.
 * Why it fixes the rotation (-dg dump): at the sb insn (m->bBC = forced, cse's copy of the 1) the TI value is in
 * v0 and D's high part in v1, so find_reload_regs has to add a0 to the spill set; that sb reload is visible.
 * Reload mechanics checked in the gcc 2.95 source (reload1.c, ~/RACSwarm/permute-rac2/cwork/src/gcc):
 * - find_reload_regs runs for every insn before any register is chosen; order_regs_for_reload prefers regs with
 *   no live pseudo (REG_ALLOC_ORDER), regs live as hard regs are bad_spill_regs. finish_spills then sets each
 *   chain's used_spill_regs = (whole-function spill set) minus regs of pseudos live at that insn, and
 *   allocate_reload_reg rotates over spill_regs from last_spill_reg. So a0 must be FOUND by some insn whose
 *   reload need sees v0 and v1 occupied; at that insn the reload register is then necessarily a0 (the only free
 *   spill reg), so the retail insn shows a0 in its final code, where ours has a local-alloc pseudo in a0.
 * - Our GPR reload needs (base draft): insns 35/367/381/711/753/1488/1513/1573 (v0) and 2262/1693/1698 (v1, v0
 *   busy); no insn needs a third register. Other "Spilling for insn" chains are frame-pointer ($1) eliminations
 *   of stack stores and need no register.
 * - The team lookup is the best candidate for retail's invisible a0: retail is `lui/addiu a0 (table); ...;
 *   sll v1, v0, 2; addu v1, v1, a0; ... addiu v0, -1 (delay slot)`. If the table address were a reload at the
 *   addu (an unallocated REG_EQUIV pseudo) with the index dead and team = -1 already set in v0 and the sll
 *   result in v1, reload would put the table in a0 and add a0 to the set, final code unchanged. Probe: a
 *   function-scope `Pl_0054AC10 **tbl = D_L39_0024CE20;` passed to the LOS helper (40 variants: 4 bodies x 2
 *   parameter orders x 5 placements, scratch p9) makes the table exactly such a reload (rematerialised at the
 *   addu), but then nothing keeps the index/team pseudo out of a0 (its copy into the call's a0 is a global
 *   preference), so the reload lands in v0 (22 rows; a block-scope tbl folds back to the symbol, 13/18).
 *   Retail needs that pseudo in v0 with a0 free: something else conflicting with a0 during its life.
 * Also no help: an inline copy helper (void *, u128_t * or V4 * params) at any of the three copies (13 for every
 * combination), u128 casts on the other nine TI copies (13 each), the struct form in the locked or b6E block
 * (161-400: one insn shorter, branch offsets move), the 120 statement orders of the forced block with the struct
 * copy (best 9, then 11), separate team variable forms (T1-T6: 18, team lands in a1).
 */
/* k9 b8 retake2 (2026-12-10): 13 rows at all 15 places (k9/c4's draft was 870: this restarts from k8/a1's
 * df4100c1 draft, which k9 had lost). Needs, in the match commit: P_0054AC10 in
 * src/levels/shared/L39_0054AC10.c with pad54/pad6C/pad6E named w54/b6C/b6E (no other user), and the three
 * register-value helpers below (vq_load, vq_add_qb, vq_sub_aq) moved to include/vu0.h beside vec_add_ba.
 * New here: (1) D_L39_0024CE20 declared __attribute__((section(".sdata"))) as in the matched L39_00561FF8.c,
 * L39_00635270.c, L39_00666518.c (unsplit `la`): fixes the team lookup's registers (owner v0, table a0).
 * (2) The team lookup inside the inline LOS helper in func_L39_00546FE0's query_00546FE0 form (the index
 * parameter reused for the team: `b = D[a]; a = -1; if (b) a = b->w2548;`), which puts &m->pos (s0) before
 * the lookup as retail does.
 * LEFT (13 rows), all reload-register choices for the spilled flags track (0xD4) / locked (0xD8):
 * reload1.c allocate_reload_reg hands out reload registers round-robin (last_spill_reg) over the
 * function's spill set. Ours is {v0, v1, vf1, vf2}; retail's sequence (track test a0, locked=1 v0, track
 * test v1, locked test a0, then v0, v1) is exactly that rotation over {v0, v1, a0}. So retail has one insn
 * (anywhere in the function) whose reload need found v0 and v1 occupied by live pseudos and a0 free; its
 * reload itself may be invisible (inherited, or the same a0 that local-alloc gives here, e.g. a constant
 * reloaded for `sb a0` / `addiu a0, 1`). find_reload_regs (order_regs_for_reload: free regs in
 * REG_ALLOC_ORDER first) adds the register to the set even when choose_reload_regs then inherits another.
 * Tried without effect on the rotation: track/locked/forced declaration and init order, locked=1 statement
 * order, `if (b6C != 4) track = 0` form, kind/hitobj if-else forms, the forced block's order, a
 * function-scope table pointer for D_L39_0024CE20 (reloads it, wrong register).
 * PROVEN (probes): one extra reload anywhere with v0/v1 occupied and a free reg R makes R the third spill
 * register and shifts the whole rotation: `D_L39_0025F740.w1C = track` in the b6E block put a1 in the set
 * and the rows became a1 exactly where retail has a0; the forced block in the order
 * `forced = 1; D.v20 = m->pos; m->bBC = 1; D.hit = m; D.w1C = -1` (TI load before the bBC store) spills a0
 * at `forced = 1` and fixes all 13 rotation rows (11 rows left, all inside that block: TI v0/addr v1
 * instead of retail's a0/v0). Retail's forced block is the order below (it matches it exactly), so retail's
 * a0 comes from an insn whose final code is identical in both: a reload that is invisible (inherited or
 * find_equiv_reg) or that lands in the same a0 local-alloc picks here. Candidates where v0/v1 are live and a0
 * free in the final code: the b6E block's `addiu a0, 1; sb a0, 0xBC` (if bBC's 1 were a constant reload),
 * the w68 message's `addiu a0, 1; sb a0, 0x81(sp)`, the team block's `la a0` (needs team = -1 scheduled
 * before the addu and the table pseudo unallocated). Probes with a function-scope `one`/`mone` variable there
 * reload into the wrong registers. scratch tools: greg dump + an occupancy scan of v0/v1/a0 per insn.
 * Also no help (all 13 or worse): every local moved to top/bottom of its scope (60 variants), all 95
 * adjacent simple-statement swaps (only the forced-block order above gives 11), forced spellings
 * `m->bBC = forced = 1`, `forced = m->bBC = 1`, `forced = m->bBC`, and `b6C - 1 == 0` / `(b6C ^ 1) == 0`.
 */
/* func_L39_0054B4B8 (3572 B, 15 places): the multiplayer homing projectile's per-frame update
 * (spawned by func_L39_0054AC10), k8 agent 1 (2026-11-26), rewritten from retail over the
 * functional draft with the file's types (M_0054AC10, P_0054AC10 with b6C/b6E/w54 named,
 * Pl_0054AC10). check.py at level 39 in context: 81 aligned rows, 893 = 893 instructions (the
 * functional draft: 576). What mattered: P's bytes 0x6C-0x6F as struct members (gcc's fold_truthop
 * merges `b6D == 0 && b6F == 0` and `b6C == 2 && b6D == 0` into retail's ld/and tests), the
 * VU0 helpers for every vector add/sub/copy (and their load order per call), the range
 * results and the three flags as one stack struct (retail's 0xD0..0xDC), the message bytes in
 * unions over the 0x80/0xC0 vectors (retail stores them through $sp), the vars->target state test
 * nested `a || (b || c)` (no range fold), the switch cases in the order 2, 3, 4, an inline
 * Los_0054B4B8 for the team-filtered sweep, the hit test with `hit != 0` first, the message bytes
 * stored [0], [2], [1], `flagA = (b6C != 4) ? 0 : flagA`, and the three mat[].w zeroed in one chain.
 * Left: scheduling around the flags (retail moves vars->w64's load and the D_L39_0025F740 stores
 * across the flag stores, as if the flags were fixed-address scalars rather than a struct), the
 * j-register choice in the vE0/v60 pair, $s6/$s7 and a few v0/v1/a0 choices, one nop.
 * k8 agent 1, round 4: 64 rows with dist/track/locked/forced as four plain locals instead of the
 * struct: the flags become spilled pseudos, which fixes the w64 test, the movn register choices and the
 * D_L39_0025F740 hit stores (the struct draft is 81), but puts dist at 0xF0 and the spills at
 * 0xF4..0xFC, after vE0/vF0 (0xD0/0xE0); retail has dist and the flags at 0xD0..0xDC and vE0/vF0 at
 * 0xE0/0xF0, i.e. vE0/vF0 laid out after the spill slots. Without vE0/vF0 (direct vec_add_ba/
 * vec_sub_ba) the four land at 0xD0..0xDC and it is 49 rows, but the two lqc2/sqc2 copies through
 * 0xE0/0xF0 go missing. f32 dist[1], s32 st[4] and a V4 with cast members all behave as the
 * struct (81). Left besides the layout: the owner->w2524 load before the track test (retail's
 * bnel), and a few register choices.
 * k8 agent 1, round 7: 33 rows. vE0/vF0 are not stack locals but 128-bit VU0 values (vu0_q) that reload
 * spills: retail's lqc2/sqc2 through 0xE0/0xF0 are reload's spill and reload, which is why those two slots
 * come after the flags' spill slots (0xD4..0xDC) and dist (0xD0). The draft defines three register-value
 * helpers (vq_load, vq_add_qb, vq_sub_aq) in front of the function; for a match they belong in
 * include/vu0.h beside vec_add_ba. The D_L39_0025F740 stores in the b6E block go v20, hit, w1C. Left:
 * reload's register for the flag reloads (retail a0/v1 where this has v0: lw $a0, 0xD4($sp) before the
 * hit test, lw $v1 after the owner->w2524 load so the track test becomes bnel, lw $a0 + bnel for locked,
 * addiu $v0, 1 for locked = 1) and the registers of the team lookup that follows. */
#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern f32 *func_00382348(void *);
extern s32 func_L39_00648AE0(void *, s32);
extern u8 D_L39_004997E0[];
extern T_0054A250 D_L39_0049C890[];
extern s32 D_L39_003BDD20[][24];

#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0054AC10;
typedef struct {
    s32 team;
    s32 w4;
    u8 pad8[0xC30];
    s32 wC38;
} I_0054AC10;
typedef struct {
    s32 w0;
    u8 pad4[0x9C];
    V4_0054AC10 pos;
    u8 padB0[0x3A0 - 0xB0];
    V4_0054AC10 v3A0;
    u8 pad3B0[0x1310 - 0x3B0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 chk;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    u8 *w2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    I_0054AC10 *info;
} Pl_0054AC10;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    struct M_0054AC10 *w0C;
    struct M_0054AC10 *target;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s16 h24;
    u8 b26;
    u8 b27;
    f32 f28;
    s32 slot;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    s32 w50;
    s32 w54;
    u8 *owner;
    f32 f5C;
    f32 f60;
    s32 w64;
    s32 w68;
    u8 b6C;
    u8 b6D;
    u8 b6E;
    u8 b6F;
} P_0054AC10;
typedef struct M_0054AC10 {
    u8 pad0[0x10];
    V4_0054AC10 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    P_0054AC10 *vars;
    u8 pad6C[0x24];
    s32 w90;
    u8 pad94[0x24];
    struct M_0054AC10 *parent;
    u8 bBC;
    u8 padBD[3];
    V4_0054AC10 mat[3];
} M_0054AC10;
extern u8 *func_003C24B0(s32, s32);
extern u8 *func_L39_0061D7B0(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(u128_t *, u128_t *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L39_005FFB78(u8 *, f32 *, void *, f32, f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B44C8(void);
extern void func_L39_005BC330(void *, void *, s32);
extern f32 func_0038CE68(void *, void *);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_005FFE78(void);
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_003C7C38(void *);
extern void func_L01_0044BE50(void *p, short *a, short n);
extern s32 func_L39_005FF538(void *, void *, f32, f32, f32);
extern void func_0014AA48(u32 *, s32);
extern u32 D_L39_0024B078 __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} T_0054AC10;
extern u8 D_L39_004997E0[];
extern s32 D_L39_002429BC;
extern Pl_0054AC10 *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
extern V4_0054AC10 D_L39_0025F760;
extern u8 D_L39_003BE020[];
extern short D_L39_0024C040[] __attribute__((section(".sdata")));

/* ---- draft body ---- */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} T_0054B4B8;

typedef struct {
    u8 pad0[0x18];
    struct M_0054AC10 *hit;
    s32 w1C;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
} H_0054B4B8;

typedef struct {
    V4_0054AC10 dir;
    struct M_0054AC10 *m;
    s32 w14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
} D_0054B4B8;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x170 - 0xC];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} N_0054B4B8;

static __inline__ T_0054B4B8 *Entry_0054B4B8(s32 i) {
    return &((T_0054B4B8 *)D_L39_0049C890)[i];
}

extern Pl_0054AC10 *D_L39_0024CE20[] __attribute__((section(".sdata")));
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 kind, void *ignore, s32 info, s32 a) {
    Pl_0054AC10 *b = D_L39_0024CE20[a];
    s32 hit;

    a = -1;
    if (b != 0) {
        a = b->w2548;
    }
    func_L39_005FFDF8(a);
    hit = func_003D3CB0(from, to, kind, ignore, info);
    func_L39_005FFE78();
    return hit;
}

extern H_0054B4B8 D_L39_0025F740;
extern Pl_0054AC10 *D_L39_0024CE20[];
extern N_0054B4B8 D_001A5CD0_0054B4B8;
extern s32 D_L39_002405B0;
__asm__(".extern D_L39_0024112C, 4");
extern s32 D_L39_0024112C;

extern f32 func_0038CEA8(void *);
extern void func_0038D850(void *, void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_0038CB00(void *);
extern void func_L19_003B1A70(s32, void *, s32);
extern void func_L01_00446978(void *, void *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00349998(void *, void *, void *, s32, f32);
extern void func_L39_0054C2B0(void *, void *, void *, s32);
extern void func_L39_0054C400(void *, void *, s32);
extern void func_L39_0054C7E8(void *, void *, void *, f32);
extern void func_L01_00399DE8(void *);
extern s32 func_L39_005BE900(void *, void *, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_L01_0044BEC8(void *, void *);
extern void func_L39_0054ABC0(void *);
extern void func_003C2880(void *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
static __inline__ void vq_add_qb(void *d, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
static __inline__ void vq_sub_aq(void *d, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
void func_L39_0054B4B8(M_0054AC10 *m) {
    V4_0054AC10 q0;
    V4_0054AC10 v10;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    V4_0054AC10 v50;
    V4_0054AC10 v60;
    V4_0054AC10 v70;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } u80;
    D_0054B4B8 desc;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 track;
    s32 locked;
    s32 forced;
    P_0054AC10 *vars;
    M_0054AC10 *tgt;
    M_0054AC10 *hitobj;
    T_0054B4B8 *cfg;
    V4_0054AC10 *dirv;
    f32 gain;
    f32 step;
    f32 maxturn;
    f32 len;
    f32 dot;
    f32 len2;
    f32 range;
    s32 lod;
    s32 hitflag;
    s32 kind;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&D_L39_0025F740.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: func_L01_004E9FB0
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1;

    vars = m->vars;
    tgt = vars->target;
    q0 = m->pos;
    func_L39_005BC330(&m->pos, &v10, 1);
    track = 1;
    if (tgt != 0) {
        f32 *hp = func_00382348(tgt);

        if (tgt->state == 0xFE || (tgt->state == 0xFD || (hp != 0 && hp[0] <= 0.0f))) {
            vars->target = 0;
            tgt = 0;
        } else {
            v20 = tgt->pos;
            if (hp != 0) {
                func_0038CE20((u128_t *)&v30, (u128_t *)&tgt->mat[2], hp[4]);
                vec_add_ab(&v20, &v20, &v30);
            }
        }
    }
    locked = 0;
    forced = 0;
    if (vars->w64 != -1 && vars->b6D == 0 && vars->b6F == 0 && vars->b6C != 2) {
        track = (vars->b6C != 4) ? 0 : track;
    }
    if (tgt != 0 && ((D_L39_0024112C & 3) != 0 || (vars->b6C == 2 && vars->b6D == 0)) && vars->h24 < 0x128
        && (s8)tgt->state >= 0 && vars->b26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        v30.x = vars->x;
        v30.y = vars->y;
        v30.z = vars->z;
        v30.w = 0.0f;
        gain = 2.0f;
        step = 0.0187199991f;
        maxturn = 15.0f;
        vec_sub_ba(&v40, &v20, &v30);
        vec_add_ab(&v50, &v20, &v40);
        len = func_0038CEA8(&v40);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&m->pos);
        vq_add_qb(&v60, vF0, &vars->v40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->w64 != -1 && vars->b6D == 0) {
            switch (vars->b6C) {
            case 2:
                gain = -7.0f;
                step = 6.28318548f;
                maxturn = 360.0f;
                track = 1;
                break;
            case 3:
                gain = 7.0f;
                break;
            case 4:
                track = 1;
                gain = 7.0f;
                break;
            }
        }
        dot = func_0038CE68(&vars->v30, &v70);
        len2 = func_0038CEA8(&v70);
        range = func_0038CF00(&v20, &m->pos);
        if (gain < dot && len2 != 0.0f && len != 0.0f) {
            f32 z = m->mat[0].z;
            f32 d;

            func_0038CE90(&u80.v, &v70, &vars->v30);
            func_0038CF68(&u80.v, &u80.v, 1.0f);
            d = func_0038CEA8(&vars->v30) * func_0038CEA8(&v70);
            if (d == 0.0f) {
                m->mat[0] = vars->v30;
            } else {
                f32 a = 1.57079637f - func_0038D0C8(dot / d);
                f32 lim = maxturn * 0.0174532924f;
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->f60;
                func_0038CE20((u128_t *)&u80.v, (u128_t *)&u80.v, func_0038D0B0(h));
                u80.v.w = func_0038D098(h);
                func_0038D850(&m->mat[0], &vars->v30, &u80.v);
            }
            {
                f32 dz = m->mat[0].z - z;

                if (step < fabs_asm(dz)) {
                    m->mat[0].z = (0.0f < dz) ? z + step : z - step;
                }
            }
            func_0038CE90(&m->mat[1], &m->mat[0], &v10);
            func_0038CF68(&m->mat[1], &m->mat[1], 1.0f);
            func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
            vars->v30 = m->mat[0];
            if (range <= vars->f18 && track != 0) {
                if (func_003D3CB0(&m->pos, &v20, 0x12, ((Pl_0054AC10 *)vars->owner)->w2524, 0) == 0) {
                    *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&v20;
                    D_L39_0025F740.w1C = -1;
                    locked = 1;
                    D_L39_0025F740.hit = tgt;
                }
            }
        } else if (dot < 0.0f) {
            vars->b6E = 1;
            if (vars->w64 != 0 && vars->b6D != 0 && vars->b6C == 0) {
                u80.b[2] = vars->w68;
                u80.b[0] = vars->w64;
                u80.b[1] = 3;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
                vars->b6C = 3;
            }
        }
        func_L39_0054C7E8(m, &v20, &v40, range);
    } else {
        func_L19_003B1A70(vars->w50, &vars->v30, 0);
        m->mat[0] = vars->v30;
        func_0038CE90(&m->mat[1], &m->mat[0], &v10);
        func_0038CF68(&m->mat[1], &m->mat[1], 1.0f);
        func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
    }
    if (tgt != 0) {
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
    }
    m->mat[0].w = m->mat[1].w = m->mat[2].w = 0.0f;
    func_0038CE20((u128_t *)&v30, (u128_t *)&m->mat[0], vars->f18);
    vec_add_ab(&m->pos, &m->pos, &v30);
    if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y
        || m->pos.z < 2.0f || 1021.0f < m->pos.z) {
        func_L01_0044BEC8(m, D_L39_0024C040);
        func_L01_004C8668(vars->w50);
        func_L39_0054ABC0(m);
        func_003C2880(m);
        return;
    }
    func_L01_00399D78((u8 *)m, (u8 *)&v40);
    {
        V4_0054AC10 *trail = (V4_0054AC10 *)(D_L39_003BE020 + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = v40;
    }
    lod = 4;
    v50 = m->pos;
    v50.w = 1.0f;
    if (func_L39_005BE900(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            lod = 1;
        } else if (dist < 4096.0f) {
            lod = 2;
        } else {
            lod = 3;
        }
    }
    vars->b27++;
    if (lod < 4) {
        if (vars->b27 >= 4) {
            func_L01_00404A10(func_L01_00399DE8, m);
        }
        func_L39_0054C400(m, &q0, lod);
    }
    v60 = m->pos;
    func_0038CE20((u128_t *)&v70, (u128_t *)&v10, -0.25f);
    vec_add_ba(&v70, &m->pos, &v70);
    if (func_003D3CB0(&v60, &v70, 2, 0, 0) != 0) {
        func_0038CE20((u128_t *)&v60, (u128_t *)&v10, 0.25f);
        vec_add_ba(&m->pos, &D_L39_0025F740.v20, &v60);
    }
    desc.m = m;
    hitflag = 0;
    desc.w14 = 0x1030001;
    if (func_L39_00648AE0(vars->owner, 4) != 0) {
        cfg = Entry_0054B4B8(Entry_0054B4B8(4)->b21);
    } else {
        cfg = Entry_0054B4B8(4);
    }
    desc.f1C = cfg->f30;
    desc.w20 = 1;
    kind = 0;
    desc.dir = v30;
    func_0038CF68(&desc.dir, &desc.dir, 1.5f);
    desc.dir.w = 5627.9248f;
    desc.b18 = 3;
    desc.b19 = 3;
    desc.h1A = *(u16 *)((u8 *)m + 0xAA);
    desc.w28 = vars->w54;
    hitobj = (M_0054AC10 *)((Pl_0054AC10 *)vars->owner)->w2524;
    if (track == 0) {
        kind = 2;
    } else if (vars->b6C == 3) {
        hitobj = tgt;
    }
    if (locked == 0) {
        s32 r;

        r = Los_0054B4B8(&q0, &m->pos, kind, hitobj, (s32)&desc, ((Pl_0054AC10 *)vars->owner)->w2544);
        if (r == 0) {
            goto checked;
        }
    }
    hitobj = 0;
    if (locked != 0 && tgt != 0) {
        hitflag = 1;
        func_L01_00446978(tgt, &desc);
    }
    if (D_L39_0025F740.hit != 0) {
        if ((u8 *)D_L39_0025F740.hit != ((Pl_0054AC10 *)vars->owner)->w2524 && D_L39_0025F740.hit != vars->w0C) {
            m->bBC = 2;
            hitobj = m;
            m->pos = D_L39_0025F740.v20;
            if (D_L39_0025F740.hit == tgt) {
                hitflag = 1;
            }
        }
    } else if (D_L39_0025F740.w1C > 0) {
        m->bBC = hitpos;
        m->pos = D_L39_0025F740.v20;
    }
checked:
    if (m->bBC == 0 && vars->b6C == 1) {
        forced = 1;
        m->bBC = 1;
        *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&m->pos;
        D_L39_0025F740.hit = m;
        D_L39_0025F740.w1C = -1;
    }
    if (vars->b6E != 0 && vars->b6C == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &D_L39_0025F740.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: func_L01_0036B670, func_L05_0032A4D8. */
        m->bBC = hitpos = 1;
        *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&v20;
        D_L39_0025F740.hit = tgt;
        D_L39_0025F740.w1C = -1;
    }
    if (m->bBC != 0) {
        s32 aim;

        if (vars->w64 != -1) {
            if (vars->b6D != 0) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = hitflag ? 2 : 4;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0xC0, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
            } else if (vars->w68 == D_001A5CD0_0054B4B8.w8) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = 1;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
            }
        }
        func_L39_005F33E0(0, 0, m);
        func_L39_005BC330(&m->pos, &u80.v, 1);
        aim = 1;
        if (D_L39_0025F740.hit != 0 && D_L39_0025F740.w1C <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &m->pos);
            func_0038CF68(&uC0.v, &uC0.v, 1.0f);
        } else {
            func_0038CF68(&uC0.v, &D_L39_0025F740.v40, 1.0f);
            if (0.1f <= fabs_asm(func_0038CE68(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = func_003C3D30(&m->pos, 0, 0, 0.5f);
            }
            func_L01_00349998(m, &m->pos, &uC0.v, lod, h);
        }
        func_L39_0054C2B0(m, &u80.v, hitobj, forced);
        func_L01_0044BEC8(m, D_L39_0024C040);
        func_L01_004C8668(vars->w50);
        func_L39_0054ABC0(m);
        func_003C2880(m);
        return;
    }
    if (func_0038CB00(&vars->h24) == 0 && !(90.0f < func_0038CF38(&m->pos, &((Pl_0054AC10 *)vars->owner)->pos))) {
        return;
    }
    if (vars->w64 != -1 && vars->b6D != 0) {
        uC0.b[0] = vars->w64;
        uC0.b[2] = vars->w68;
        uC0.b[1] = 4;
        if (D_001A5CD0_0054B4B8.w170 == 0) {
            func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, uC0.b);
        }
    }
    func_L01_0044BEC8(m, D_L39_0024C040);
    func_L01_004C8668(vars->w50);
    func_L39_0054ABC0(m);
    func_003C2880(m);
}
