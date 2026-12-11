/* k9/a2 retake4, past the limit (2026-12-10): still 20 at every place with the draft below (b2's). New this round:
 *  - rac2's matched twin (rac2 src/levels/shared/L00_003769C0.c, shop_draw_vendor_item_list) has the same shadow
 *    arm written as `colors[2]=colors[0]=a|color; colors[3]=colors[1]=b|color; draw(...); color=0xf0f0b0;`. That
 *    shape here (rgb = 0xF0F0B0 after the shadow call) is 21: it settles the first call exactly as retail (c1's or
 *    into $a1 after the t2 load, lui/ori of 0xF0F0B0 around the jal) except `lui $a1,0x14` two slots early, but the
 *    e/y+2 swap ($s3/$s4, 6 rows) comes back. It reads more like original code than the store-order trick below.
 *    The rac2 fade() inline helper, `continue`, loop-local text/a/b/d/colors, s32 rgb, entries+n: no change.
 *  - Why the e/y+2 swap and the late `move $a1,y+2` (second call) are one problem: in sched1 the second block's
 *    `$a1 = y+2` (and `$a0 = text`) carry REG_DEAD, so INSN_REG_WEIGHT is 0 against +1 for `$a3 = 40` / `$t1 = sp`
 *    and their priority (true dep on the call, cost 1) beats the stores (anti dep, cost 0): rank_for_schedule
 *    issues them at t5/t6, before the fix to $t0. y+2 then dies 5 insns early (93 insns; 94 flips e/y+2 to
 *    retail's $s3/$s4). Retail's sched2 order (a0 after add.s, a1 after the $t0 fix) implies its sched1 had them
 *    late too, so retail's y+2 lived past the stores. Not found in source: no spelling of the call/colors block moves
 *    them (py arg/height arg spellings and both-call variants: 21-40, v5 sweep of 64).
 *  - Second block: every store order and chain form gives the first-computed or in $v1 (local-alloc: the mul.s for
 *    the py arg issues between the two ors in sched1, so the first or lives one insn longer). 96 forms: 21-23.
 *  - y temp: py's hidden HIGH/LO (insns 250/251) take $v0 because the 2-issue sched1 pairs `lw offset` with the
 *    HIGH at t1. py = D_L01_001DAE44 between the two func_L01_00415A58 calls removes it (y temp gets $v0) but the
 *    HIGH/LO float into the first call's arg block (25). Every other placement of py (13 statement slots): 23-51.
 *    Direct D_L01_001DAE44[0]/scalar: 87-109 (HIGH hoisted and allocated to $fp, lwc1 %lo).
 * Next: find source that keeps y+2 / text alive across the second call's arg moves in sched1 (or a different arg
 * evaluation order in expand_call), and the py set outside the y block. */
/* k9/b2 retake4 (2026-12-10): 20 diff at every place (was 21). The e/y+2 race is settled in the source, not
 * by sched2 luck: in the shadow arm, a|rgb and b|rgb go into locals and rgb = 0xF0F0B0 comes right after them,
 * before the four stores and the call. That puts the lui/ori of 0xF0F0B0 inside y+2's sched1 range (93 -> 94+),
 * so e (reg 217, 12/47) ties or beats y+2 (reg 225) and the lower regno wins: e $s3, y+2 $s4 as in retail. The
 * store order 2,1,3,0 keeps the first call's arg setup closest (sweep: 2 decl orders x 24 store orders x rgb at
 * 0/2/4 stores; 4 forms give 20, rgb after the call gives 21-25). Left (20):
 *  - second colors block (9 rows): retail computes a|rgb first into $v0. In sched1 the two ors are pseudos of one
 *    block, so local-alloc (QTY_CMP_PRI = floor_log2(refs)*refs/(death-birth), ties to the lower qty) decides:
 *    with c0 declared first the mul.s for the last arg is scheduled between the two ors, so a|rgb lives one insn
 *    longer (11 vs 10) and b|rgb takes $v0; with c1 first the registers are right but b's or comes first. All 72
 *    decl/store orders of that block and the chained colors[0]=colors[2]=a|rgb forms: 20-25. Also retail issues
 *    `move $a1, $s4` after the t0 fix (ours before it).
 *  - first call (8 rows): retail does `lui $a1,0x14; lw $t2,0x3950($a1)` after the first two stores and c1's or
 *    after it; ours computes c1 earlier into $a2.
 *  - y = m->offset - 45 (2 rows): temp in $v1, retail $v0. Cause: the hidden HIGH of py = D_L01_001DAE44 (insns
 *    250/251, deleted later because py is a rematerialised REG_EQUIV) sits inside the temp's life in sched1, is
 *    shorter, and takes $v0 in local-alloc. D_L01_001DAE44 as .sdata (unsplit la) removes it and the temp gets $v0,
 *    but the py uses then become single lwc1 macros (82). py placed at the top/before m/before col (46-47), after
 *    y or in the for-init (20, same pairing), py as a loop/if-block local (78); y init in earlier blocks (48-112).
 *  - Also no better: all 360 legal orders of {c0=, c1=, four stores, rgb=} in the shadow arm (20-25); the second
 *    block's last args precomputed into locals (20).
 * Tools: scratch dumps with -dS -fsched-verbose=2 (register N life shortened lines) and .lreg. */
/* k9/b5 retake3 (2026-12-10, 21): SN cc1 reads a register_precision(REG, 32|64|128) machine attribute
 * (cc1.exe 0x409639, string at 0x57dc2c) that sets the save width of a call-saved GPR; with
 * __attribute__((register_precision(s0, 128))) on a prototype the $s0 save is retail's sq and the
 * frame matches (49 -> 21). A string register name ("s0", "$16") crashes cc1; a bare identifier works.
 * rac2 precedent: src/levels/shared/L01_00324550-narrowsave.c (register_precision(ra, 64));
 * func_L01_0046FB40 matched this way (k9/b5 a79a28c2).
 * Left: e (pseudo 217, refs 6, live 47, 12/47 = 0.2553) loses $s3 to y+2 (225, refs 8, live 93,
 * 24/93 = 0.2581) in global's allocno order; retail gives e $s3 and y+2 $s4. One insn less in e's
 * range (insns 295..445 in .lreg) or one more in y+2's (307..606) flips it (ties go to the lower
 * pseudo). The other rows are sched2 order around the two func_00396E50 calls that follow the swap.
 * No change from: e->rgb (244), m-> for selected/count (228), m->entries (235), entries+n, e or n or
 * text or a/b declared elsewhere, nested ifs, !e->f0, clamp/shift order, -d, the colors block in 8
 * orders (23), d computed before the text call (157), (a<<24) folded into colors (233).
 * Flip found: rgb=0xF0F0B0 moved before the shadow func_00396E50 call makes y+2 94 insns long, so e
 * takes $s3 and y+2 $s4 as in retail, but sched2 then moves lui/ori of 0xF0F0B0 and the t2 load around
 * the first call (23). Rows left in every form: the arg setup of both func_00396E50 calls (retail
 * schedules `lui $a1,0x14` and `move $a1,y+2` later) and the second colors block (retail computes a|rgb
 * first into $v0 and stores 8,0xc,0,4; c0-before-c1 forms get that order but a|rgb lands in $v1).
 * An inline set4(colors, a|rgb, b|rgb) helper in three store orders: 23-26. Per-variant live lengths:
 * scratch script printing .lreg "used N times across M insns" for the pseudos in $19/$20.
 * register_precision with several registers (measured on func_L01_00451FE0, $s0-$s7/$fp/$ra): in one
 * __attribute__((register_precision(s0, 128), ..., register_precision(ra, 128))) list the FIRST entry is
 * ignored (s0 stays sd; listing s0 again at the end applies it: 54 -> 15 there, with the frame still 0x50
 * short of retail's 0x190). */
/* r2h (2026-11-30, nobetter, 49): -dlg shows the y+2 pseudo (refs 8, 0.258) beating e (refs 6, 0.255) for $s3 by a hair;
 * a named y2 inside the if (49), before e (49), at the top of the loop body (161), e->rgb (244), entries[n].f0 for text
 * or the test (49), m-> for selected/count (240), the offset through the global (49). The sq save: see
 * func_L01_0046FB40's r2h note (needs a TImode pseudo global-allocated to s0). */
/* PAL near miss: 49 words differ with the file's flags (was 101); holding D_L01_001DAE44 in a loop-invariant s32 *py reproduces retail's rematerialized lui+addiu+lwc1 0(reg) at both func_00396E50 calls, and splitting c1/c0 narrows the second colors block. Left: 28 diffs from retail saving/restoring $s0 with sq/lq (frame 0xA0 vs 0x90, shared with sibling func_L01_004BED50 despite no 128-bit ops in the body), plus 21 diffs ($s3/$s4 swap between y+2 and &entries[n], lw $v1 vs $v0 on offset, and colors/lui scheduling). */
#include "common.h"
/* localdecomp:start func_L01_004C48D0 */
#include "vu0.h"
typedef struct { s32 f0; u8 p4[0x18]; u32 rgb; u8 p20[4]; } Entry_004C48D0;
typedef struct { u8 p0[4]; s32 timer; u8 p8[0x64]; s32 offset; u8 p70[0x10]; s32 selected; u8 p84[0xBC]; Entry_004C48D0 entries[42]; u8 p7A8[0x740 - 0x140 - 42 * 0x24]; s32 count; } Menu_004C48D0;
extern f32 D_L01_001E0FD0;
extern s32 D_001D4BC0, D_001D4BC4;
extern s32 D_L01_001DAE44[];
void func_L01_004C48D0(void) __attribute__((register_precision(s0, 128)));
void func_L01_004C48D0(void) {
    extern void func_003A9500(s32,s32,s32,s32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_L01_00415A58(s32,s32,s32,s32,s32,s32,s32);
    extern s32 func_00396968(s32,s32);
    extern void func_00396E50(s32,s32,s32,s32,s32,u32 *);
    Menu_004C48D0 *m;
    s32 pulse, col, i, y, text, a, b;
    s32 *py;
    u32 rgb;
    u32 colors[4];
    f64 d;
    func_003A9500(58,456,(s32)(D_L01_001E0FD0*292.0f+0.5f),
       (s32)(D_L01_001E0FD0*382.0f+0.5f)+(*(s32 *)D_00143950 ? 4:0));
    { Menu_004C48D0 *o=(Menu_004C48D0 *)&D_L01_002446C0;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    m=(Menu_004C48D0 *)&D_L01_002446C0;
    pulse=abs_asm(((m->timer*4)&63)-32);
    pulse+=64;
    rgb=0x66CCFF;
    col=func_0038DBD8(0x331465B7,0,0.8f);
    func_L01_00415A58(229,(s32)(D_L01_001E0FD0*297.0f+0.5f)+(*(s32 *)D_00143950?4:0),285,(s32)(D_L01_001E0FD0*353.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,(pulse*0x10202)|0x80000000);
    func_L01_00415A58(231,(s32)(D_L01_001E0FD0*299.0f+0.5f)+(*(s32 *)D_00143950?4:0),283,(s32)(D_L01_001E0FD0*351.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,col);
    py=D_L01_001DAE44;
    y=m->offset-45;
    for(i=-5;i<7;i++,y+=56) {
        s32 n=i+((Menu_004C48D0 *)&D_L01_002446C0)->selected;
        if(n>=0 && n<((Menu_004C48D0 *)&D_L01_002446C0)->count) {
            Entry_004C48D0 *e=&((Menu_004C48D0 *)&D_L01_002446C0)->entries[n];
            text=func_00396968(0xEA97,e->f0);
            d=256.0f-(f32)(y+2);
            if(d<0.0) d=0.0-d;
            a=128-(s32)(d*0.75);
            d=256.0f-(f32)(y+40);
            if(d<0.0) d=0.0-d;
            b=128-(s32)(d*0.75);
            if(a<0) a=0;
            if(b<0) b=0;
            a<<=24;
            b<<=24;
            if(e->f0==0) {
                s32 shadow;
                rgb=((Menu_004C48D0 *)&D_L01_002446C0)->entries[n].rgb;
                shadow=func_00396968(0xEA97,1);
{
                    u32 c0=a|rgb;
                    u32 c1=b|rgb;
                    rgb=0xF0F0B0;
                    colors[2]=c0;
                    colors[1]=c1;
                    colors[3]=c1;
                    colors[0]=c0;
                    func_00396E50(shadow,y+2,(s32)((f32)(*py)*D_L01_001E0FD0+0.5f)+(*(s32 *)D_00143950?4:0),40,(s32)(D_L01_001E0FD0*40.0f+0.5f),colors);
                }
            }
            {
                u32 c1=b|rgb;
                u32 c0=a|rgb;
                colors[0]=c0;
                colors[1]=c1;
                colors[2]=c0;
                colors[3]=c1;
            }
            func_00396E50(text,y+2,(s32)((f32)(*py)*D_L01_001E0FD0+0.5f)+(*(s32 *)D_00143950?4:0),40,(s32)(D_L01_001E0FD0*40.0f+0.5f),colors);
        }
    }
}
/* localdecomp:end func_L01_004C48D0 */
