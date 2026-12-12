/* k11 (2026-12-11, Opus 5.5): 30 differences at level 39 (59 before) with the file's line, plain C (the parameter
 * as `const s32 arg` with `u8 *self = (u8 *)arg;`, the shape of matched func_L39_0068FFD8, func_L39_0068E160 and
 * func_L39_0069EB18). Left: local-alloc priority (qty_compare): big7's address pseudo has 4 refs over 560 insns,
 * so it is placed after big8..quad1 and only global-alloc gives it $fp. */
/* k9/a3 retake4 (2026-12-10), still 59 (32 aligned rows: 30 register rows + the self reload's 2). Pass research, from
 * -da dumps of this draft and GCC 2.95 local-alloc.c / cse.c / haifa-sched.c:
 * (1) Exact local-alloc priorities (floor_log2(refs)*refs*10000/(death-birth), luids from the .lreg insn order):
 *     root 2448, quad3 818, row kind-1 const 700, quad2 600, quad1 474, quad0 392, consts 8/0x20 309/306,
 *     big10 201, big9 176, big8 157, big7 142 (4 refs, born 487, dies 767). Retail's s3 for big7 needs big7 > 474
 *     before quad1 is placed: >= 9 refs over that span, or with 4 refs a span under 169 (impossible: its item store
 *     sits after the root ctor call, and the set is pinned near its `move a0` by sched1 priority). The item-store
 *     order can move the death by ~20 luids at most.
 * (2) recompute_reg_usage runs right before local_alloc (toplev.c), so refs are the RTL's real occurrences there,
 *     weighted by loop depth; the only other source is combine_regs tying a dying pseudo into the qty (copies, or
 *     an arithmetic insn whose input dies). Copies cannot survive cse in this one-block function: make_regs_eqv
 *     only makes the new reg canonical when it lives past cse_basic_block_end, so uses are rewritten and the copy
 *     dies. Loop notes are out too: cse1 ends its block at every NOTE_INSN_LOOP_END (cse_end_of_basic_block,
 *     !after_loop), losing the shared 0.5/1.0/3.0/0.01/0x706EC8FF/8/0x20 pseudos, and sched1 treats loop notes as
 *     barriers, stopping the constant hoist to the entry: do{}while(0) around big7's call alone 962, around the
 *     tail (root.count .. the call, five placements) 385-933.
 * (3) Why big7's other stores are sp-based: the inliner's try_constants substitutes the constant address
 *     (plus fp K) into each copied insn and keeps it only if the insn still recognises. A nonzero constant source
 *     (f110 = n = 0x20; quads' 0xED26/1.0/0x706EC8FF) cannot be stored directly, so those keep the parameter
 *     register; zero stores take fp+K. cse later folds (mem (reg p)) (the kind stores) to fp+K but not
 *     (mem (plus p c)). Any pointer variable for big7 (C local, block-scoped, helper wrapper with `q = p`) loses the
 *     constant equivalence, so 0x48/0x114/0x115/0x116 go through the register: 8 refs, priority 415-427 -> s4
 *     (44-67). A wrapper inline without the copy, or helpers returning their pointer: 57-59, refs unchanged.
 * (4) Self reload: the .sched ready lists show `$4=r116` (insn 2274, lowest rank) issued at t=605 as the second,
 *     ALU-unit insn beside the 0x11dc store; t=603/604 took 0x2e/27 and `$5=r944`. With mips_adjust_cost giving
 *     the call->a0 anti dependence cost 0 it is ready at t=603, so retail's sched1 must have had a true
 *     dependence (or barrier) holding it past the w store (t=609); no plain-C source of one was found.
 * Not tried: register_precision (retail saves with sd, so it does not apply). */
/* k9/b5 retake3 (2026-12-10): unchanged at 59. `big + 7` for the helper argument or for root.items[19]: 59 (same
 * bytes); a `Big_006B9008 *pb` set just before big7's helper call and used for the call and items[19]: 67; pb
 * initialised at its declaration: 691. Since the final code order is retail's, a higher local-alloc priority for
 * big7 has to come from more refs (9-11) of its address pseudo rather than a shorter span. */
/* w8a (2026-12-02), 59: (1) regs: -dl shows local-alloc order root, quad3, rows' kind-1 const, quad2, quad1..big8 (s0-s7), big7 fails -> global fp. Retail (big7 s3, quad1 s4 .. big8 fp) needs big7's local priority between quad2 and quad1 (floor_log2(refs)*refs/span: 9-11 refs over its 280-insn span; it has 4). Probe: a 'pb = &big[7]' pointer local set after a 'str = func_00381FF0(0x1335)' temp gives big8..quad0 retail's regs (44 diff) but big7 lands in s4 (refs 8, one short) and its 0x48/0x114-0x116 stores go through pb instead of sp; singles out one widget, so not kept. Two nested do{}while(0) around big7 alone gives s3 but loop notes wreck sched (962). Item store order, sibling-style pointer locals for quads/root (as func_L39_006B3308): no change. (2) self reload: sched2 keeps lw a0,0x1370 before the root w/h stores via s0 (anti dep: s0 base can't be told apart from the spill slot), because sched1 pairs 'a0 = self' (ALU) with the 0x11dc store right after the root ctor call; retail must have had that move after the w/h stores in sched1. self taken by address (memory variable) moves its slot after the spills (wrong, 97). */
/* w3c (2026-11-30), 59: every widget its own local (one declaration per type, and one per widget) instead of arrays: same 59, same frame. -dlg: big8..quad1 are local-alloc'd (s7..s3; local-alloc never hands out fp) and big7 is the first global pseudo (gets fp); retail's fp for big8 means local-alloc gave up one qty earlier there. */
/* func_L39_006B9008, wave 13 (r29): first plain-C draft (fresh entry), 59 diff positional under its file's line
 * (wave10/p10/check.py, first placement; 32 words when aligned, same 977-word length). Written unrolled as retail
 * is, through inline widget helpers (base: kind 0 then the func_L39_0068CD28 call; row kind 1; text kind 8 with
 * its 0x48/0x110/0x114-0x116 fields; quad kind 0xC with 0xED26, 0.0/1.0 and 0x706EC8FF; root 0x2E with 96
 * slots): twelve 0x50 rows (row 0 titled 0x10ED at x = D_001DDC54_sda), eleven 0x120 text widgets, four 0x60
 * quads ((T + 0.01) * 0.0/1.0/2.0/3.0) and the 27-item root, every layout float re-read from its gp slot per
 * widget. The helpers matter: their parameter copies keep cc1 from sharing the 0.05f height in a callee-saved
 * register (retail loads it into f15 at each call) and give retail's stores through the widget pointer.
 * Still differs: the callee-saved registers of the last text widgets and quads (retail big7 = s3, big8..quad1 =
 * fp, s7, s6, s5, s4; here fp, s7, s6, s5, s4, s3) and the reload of self (lw a0,0x1370(sp)) for the final
 * call, which retail schedules after the twelfth item store. */
#include "common.h"

/* localdecomp:start func_L39_006B9008 */
typedef struct { s32 kind; u8 name[0x34]; f32 x; f32 y; f32 w; f32 h; } B_006B9008;
typedef struct { B_006B9008 b; u8 pad48[8]; } Row_006B9008;
typedef struct { B_006B9008 b; u8 f48; u8 pad49[0xC7]; s32 f110; u8 f114; u8 f115; u8 f116; u8 pad117[9]; } Big_006B9008;
typedef struct { B_006B9008 b; f32 f48; f32 f4C; f32 f50; f32 f54; s32 f58; s32 f5C; } Quad_006B9008;
typedef struct { B_006B9008 b; s32 f48; s32 count; void *items[96]; } Root_006B9008;

extern u8 D_L39_0047E780[];
__asm__(".extern D_001DDC54_sda, 4");
extern f32 D_001DDC54_sda;
__asm__(".extern D_001DDC58_sda, 4");
extern f32 D_001DDC58_sda;
__asm__(".extern D_001DDC5C_sda, 4");
extern f32 D_001DDC5C_sda;
__asm__(".extern D_001DDC60_sda, 4");
extern f32 D_001DDC60_sda;
__asm__(".extern D_001DDC64_sda, 4");
extern f32 D_001DDC64_sda;
__asm__(".extern D_001DDC68_sda, 4");
extern f32 D_001DDC68_sda;
__asm__(".extern D_001DDC6C_sda, 4");
extern f32 D_001DDC6C_sda;
__asm__(".extern D_001DDC70_sda, 4");
extern f32 D_001DDC70_sda;
__asm__(".extern D_001DDC74_sda, 4");
extern f32 D_001DDC74_sda;
__asm__(".extern D_001DDC78_sda, 4");
extern f32 D_001DDC78_sda;
__asm__(".extern D_001DDC7C_sda, 4");
extern f32 D_001DDC7C_sda;
__asm__(".extern D_001DDC90_sda, 4");
extern u8 D_001DDC90_sda[] __attribute__((section(".sdata")));
extern void func_L39_0068CD28(void *, u8 *, f32, f32, f32, f32);

static __inline__ void base_006B9008(B_006B9008 *p, u8 *text, f32 x, f32 y, f32 w, f32 h) {
    p->kind = 0;
    func_L39_0068CD28(p, text, x, y, w, h);
}

static __inline__ void row_006B9008(Row_006B9008 *p, u8 *text, f32 x, f32 y, f32 w, f32 h) {
    base_006B9008(&p->b, text, x, y, w, h);
    p->b.kind = 1;
}

static __inline__ void big_006B9008(Big_006B9008 *p, u8 *text, f32 x, f32 y, f32 w, f32 h, s32 a, s32 b, s32 n) {
    base_006B9008(&p->b, text, x, y, w, h);
    p->b.kind = 8;
    p->f48 = 0;
    p->f114 = a;
    p->f110 = n;
    p->f115 = b;
    p->f116 = 0;
}

static __inline__ void quad_006B9008(Quad_006B9008 *p, f32 x, f32 y, f32 w, f32 h) {
    base_006B9008(&p->b, D_001DDC90_sda, x, y, w, h);
    p->b.kind = 0xC;
    p->f58 = 0xED26;
    p->f48 = 0.0f;
    p->f50 = 0.0f;
    p->f4C = 1.0f;
    p->f54 = 1.0f;
    p->f5C = 0x706EC8FF;
}

static __inline__ void root_006B9008(Root_006B9008 *p) {
    base_006B9008(&p->b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    p->f48 = 0x2E;
    p->count = 0;
    p->b.x = 0.0f;
    p->b.y = 0.0f;
    p->b.w = 1.0f;
    p->b.h = 1.0f;
}

void *func_L39_006B9008(const s32 arg) {
    u8 *self = (u8 *)arg;
    extern void func_L39_00688388(void *);
    extern u8 *func_00381FF0(s32);
    extern void func_L39_00689670(void *, void *);
    Row_006B9008 row[12];
    Big_006B9008 big[11];
    Quad_006B9008 quad[4];
    Root_006B9008 root;

    func_L39_00688388(self);
    *(void **)(self + 0x60) = D_L39_0047E780;
    *(u8 **)(self + 0x2A4) = self + 0x2B4;
    row_006B9008(&row[0], func_00381FF0(0x10ED), D_001DDC54_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -5.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[1], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -4.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[2], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -3.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[3], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -2.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[4], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -1.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[5], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * -0.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[6], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 0.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[7], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 1.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[8], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 2.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[9], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 3.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[10], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 4.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    row_006B9008(&row[11], D_001DDC90_sda, D_001DDC54_sda - D_001DDC5C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC58_sda + (D_001DDC60_sda - D_001DDC74_sda) * 5.5f / 12.0f,
                 D_001DDC5C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f);
    big_006B9008(&big[0], func_00381FF0(0xF8A), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -5.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[1], func_00381FF0(0x10FC), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -4.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[2], func_00381FF0(0x1322), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -3.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[3], func_00381FF0(0x1101), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -2.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[4], func_00381FF0(0x160B), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[5], func_00381FF0(0x12A4), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 0.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[6], func_00381FF0(0x1334), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 1.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[7], func_00381FF0(0x1335), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 2.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[8], func_00381FF0(0x1336), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 3.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[9], func_00381FF0(0x1337), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 4.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    big_006B9008(&big[10], func_00381FF0(0x133E), D_001DDC64_sda - D_001DDC6C_sda * 0.5f + D_001DDC74_sda,
                 D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * 5.0f / 11.0f,
                 D_001DDC6C_sda - (D_001DDC74_sda + D_001DDC74_sda), 0.05f, 0, 0, 0x20);
    quad_006B9008(&quad[0],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 0.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    quad_006B9008(&quad[1],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 1.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    quad_006B9008(&quad[2],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 2.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    quad_006B9008(&quad[3],
                  D_001DDC64_sda + (D_001DDC6C_sda * 0.5f - D_001DDC74_sda - D_001DDC78_sda * 0.5f) - (D_001DDC78_sda + 0.01f) * 3.0f,
                  D_001DDC68_sda + (D_001DDC70_sda - D_001DDC74_sda) * -1.0f / 11.0f, D_001DDC78_sda, D_001DDC7C_sda);
    root_006B9008(&root);
    root.count = 27;
    root.items[0] = &row[0];
    root.items[1] = &row[1];
    root.items[2] = &row[2];
    root.items[3] = &row[3];
    root.items[4] = &row[4];
    root.items[5] = &row[5];
    root.items[6] = &row[6];
    root.items[7] = &row[7];
    root.items[8] = &row[8];
    root.items[9] = &row[9];
    root.items[10] = &row[10];
    root.items[11] = &row[11];
    root.items[12] = &big[0];
    root.items[13] = &big[1];
    root.items[14] = &big[2];
    root.items[15] = &big[3];
    root.items[16] = &big[4];
    root.items[17] = &big[5];
    root.items[18] = &big[6];
    root.items[19] = &big[7];
    root.items[20] = &big[8];
    root.items[21] = &big[9];
    root.items[22] = &big[10];
    root.items[23] = &quad[0];
    root.items[24] = &quad[1];
    root.items[25] = &quad[2];
    root.items[26] = &quad[3];
    func_L39_00689670(self, &root);
    return self;
}
/* localdecomp:end func_L39_006B9008 */
