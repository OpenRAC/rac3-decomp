/* k11 (2026-12-11, Opus 5.5): 8 differences at every place (341 before) with the cut 0x4BED50 / 0x4BF4D0 (line
 * `-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as` for the function's file) and the divs_nops row
 * `func_L01_004BED50 0 2 0 0`. It uses register_precision(s0, 128) on the prototype (retail's sq $s0 save and 0xA0
 * frame; precedents rac2 L01_00324550-narrowsave.c and rac3 func_L01_0046FB40) and a dead store `if (e[n].b17)
 * kind = 2; else kind = D_001425C0[e[n].type];` that leaves retail's dead lbu 0x151. Left: local-alloc on block
 * 19: the -1 pseudo tied with the b-clamp flag outranks the a-clamp flag, so the two flags take $v1/$a0 swapped. */
/* k9/a4 retake4 (2026-12-10): 341 (L01) / 339 (the other 33 places) positional, LCS rows 122 -> 96 at level 01, under
 * c1's cut + divs row below. __attribute__((register_precision(s0, 128))) on the prototype gives retail's sq $s0 save and
 * the 0xA0 frame (blocker (1) below is gone); the function is alone in its cut file, so the unit-wide mode touches nothing
 * else. 10 of the 96 rows are the unresolved soft-double jal targets (checker artifact).
 * Left: (2) the dead lbu e[n].b17 after func_00396968 with a fresh lui/addiu of D_L01_002446C0 (and the e[n] address
 * mult there); an if/else on e[n].b17 with identical rgb arms (any placement/negation) is folded before flow: no lbu, and
 * the e[n] address is then CSE'd into $s5 via madd (420, LCS 139). The conditional must survive to reload (arms that
 * only become equal after register allocation) for jump2 to leave the load dead. (3) the D_L01_002446C0 base: retail
 * keeps it in $fp and rematerialises the lui for the offset block; ours keeps $s1. (4) const-load order before the
 * first jal and the pulse block (sll/andi interleave).
 */
/* k9 foundation c1 (2026-12-10), func_L01_004BED50: 353 / 351 (levels 02..36) under the cut below; ckall with the file's
 * current line (no cut, vu0 flag) is 473, so the cut is part of the route. Counterparts: xgame_index -> rac2
 * func_002F9C80 / func_PAL_002FACD0 (0.56, src/pal/game/002FACD0-cc.c:34-89, a smaller menu list) and the matched rac3
 * sister func_L01_004C3EB8 (L01_004C21D0.c:938-990, 0.54, the model of this draft); rac2 func_L00_003769C0 (0.49);
 * no NTSC-U twin in C (config/us/map.tsv 'differs'); sister_twins: nothing.
 * TO CHECK THIS FILE: cut src/levels/shared/L01_004BEC88.c after func_L01_004BEC88 into L01_004BED50.c (this function,
 * `#include "common.h"` + INCLUDE_ASM / this draft with `extern Menu_004BED50 D_L01_002446C0;`) and L01_004BF4D0.c (the rest),
 * with text_parts lines '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' for L01_004BED50.c and the old
 * '-O2 -G8 -fopt-stack -mno-check-zero-division' for L01_004BF4D0.c, and divs row 'func_L01_004BED50 0 2 0 0'.
 * (Snippet checks fail to compile in the uncut file: its context declares D_L01_002446C0 as S_00244740[].)
 * Round result: count unchanged (353) but aligned distance (my difflib over the two columns) 231 -> 203 and opcode-only
 * distance 67 -> 63: `mid` computed before `kind`, and colors[] stored in index order 0,1,2,3 (retail's sw order is
 * 2,3,0,1 after scheduling, so the order in the source is not the store order).
 * Tried without effect (353 unless noted): offset block through D.offset directly / local s32 *o / local copy (353-420),
 * m= before the offset block (410), pulse folded into one expression, rgb set after the b/a shifts (442), rgb as an if/else
 * or ternary on b17 with identical arms (434, 353 for the ternary which folds), a/b clamp order, d = -d, yy not reused,
 * func_00396968 / func_0038DBD8 as u32, loop with y += 56 at the bottom, a hoisted D_00143950 local, `selected`/`count` through
 * m-> (317 positional but i falls to $fp: structure worse, ops 112), -fno-gcse on the cut (417: the early lui is rematerialised
 * as retail, but loop.c then hoists lui 0x14 / 0x24 into $s regs), -fopt-stack off.
 * LEFT, in order of cost: (1) sq $s0 (frame 0xA0, saves shifted by 8/16: this alone moves ~200 rows; the b8 notes
 * below: a TImode global pseudo in $s0, no plain-C route found). Note that sq saves the pair $s0/$s1 (then retail also sd's
 * $s1 at 0x30), so retail's abs operand is a 128-bit pseudo live across calls; the sister's abs result lives in $v0 and has no sq.
 * (2) retail's dead `lbu $a0,0x151($v0)` through a fresh lui/addiu of D_L01_002446C0 after func_00396968 (b17 read whose
 * branch folded after reload), with 0x66CCFF built after it. (3) m / o pointers: retail re-does `lui` for m after the offset
 * block (gcse shares it in ours; with -fno-gcse it does rematerialise). (4) schedule of the const loads before the first jal.
 * ROUTE FOR OPUS: (1) first (everything else is aligned and small after it), then (2)+(3) together: they are the same
 * mechanism (a conditional on b17 whose arms became equal after reload; gcse off for the offset block only is not honest).
 */
/* k9 b8 (2026-12-10): baseline reconfirmed at 353 (snippet with 'extern Menu_004BED50 D_L01_002446C0;'
 * in place of the casts, file cut + divs row as above). sq $s0 research on toy functions (same flags):
 * the save turns into sq exactly when a TImode pseudo is *global*-allocated to the register (lives across a
 * call/blocks); a TImode asm output that stays block-local in $16 ("=r"(ti) : "0"(int)) keeps sd. Every way
 * back to int costs instructions: (int)t -> dsll32/dsra32 (+ por when global), (long)t is free but leaves
 * DImode arithmetic (daddu); unions and *(int *)& go to memory (sq/lw); long long is TImode here and its
 * arithmetic is "unsupported wide integer operation". __builtin_abs/labs/ternaries give bltzl/subu.
 * Still no plain-C route to retail's sq with the bare blezl/neg; blocker unchanged. */
/* w12n (2026-12-02): rewritten in the style of the matched sister func_L01_004C3EB8 (L01_004C21D0.c).
 * Needs the line '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' (file cut 0x4BED50-0x4BF4D0, 8-aligned at all 34
 * places) and divs row 'func_L01_004BED50 0 2 0 0'. check.py: 353 (L01) / 351 (L02, L14, L36); was 449. Aligned diff
 * lines 231 (was 468); 10 of them are the unresolved soft-double jal targets.
 * Fixed: tex id as its own variable set in an if/else chain (each arm sets $a0, as retail); table row as
 * (D_L01_002C5600 + k)->f38 (keeps lhu 0x38); 358.0f (not 359) and 0.80769235f (0x3F4EC4ED); func_0038E7E8 with the
 * frontbin prototype (unsigned long col, char *, s32, s32, s32, unsigned long, six floats): 0x80808080 now built as
 * retail (ori/dsll/ori); branch 1 y as (flag ? (f32)(ty+4) : (f32)ty) / D_L01_001DC0EC, a fresh ty (not yy), gives
 * retail's real branch, the DC0EC load in the beqz slot, the DC0E8 reload and the 0.75 arg as lui/mtc1 $f12, f22=0.75;
 * branch 2 divides and multiplies by D_L01_001DC0EC directly (retail's mov.s copy); a separate string variable per
 * branch; n = i + selected; b clamp before a clamp and (b + a) >> 1 (retail's slt/movz order and addu operands).
 * Still differs: (1) sq $s0 (frame 0xA0): every retail level function whose blezl/neg abs runs on an $s register saves
 * it with sq (scan of asm/levels: 3 distinct functions, 118 places, no exception), so the original abs macro's operand
 * was 128-bit; SN v1.36 gives sq only for a global-allocated TImode pseudo and every operand form tried adds por or
 * dsll32/dsra32 (u128 "+r", "=r"(TI) : "0"(int), "=r"(int) : "0"((TI)x), *(int *)&t subregs, union): not reachable
 * in plain C. (2) retail's dead lbu 0x151 (e[n].b17 through a fresh lui of D_L01_002446C0) right after the
 * func_00396968 call, with 0x66CCFF set after it: looks like a conditional on b17 whose arms became equal after
 * reload; identical arms / ternaries fold away earlier (434). (3) the lui of D_L01_002446C0 is rematerialized
 * after the offset if/else in retail (ours keeps the high part in $s1). (4) kind + 4 vs v308 + 4 in the PAL
 * offset arms; D_00143950 load placement; loop register choice follows from (2). */
#include "common.h"
/* localdecomp:start func_L01_004BED50 */
#include "vu0.h"
typedef struct { s32 type; u8 b4; u8 p5[11]; u8 b16; u8 b17; u8 b18; u8 b19; } E_004BED50;
typedef struct { u8 p0[4]; s32 timer; u8 p8[0x64]; s32 offset; u8 p70[0x10]; s32 selected; u8 p84[0xBC]; E_004BED50 e[76]; u8 p730[0x10]; s32 count; } Menu_004BED50;
typedef struct { u8 p0[0x38]; u16 f38; u8 p3A[0xB6]; } Info_004BED50;
extern Menu_004BED50 D_L01_002446C0;
extern f32 D_L01_001E0FD0;
extern f32 D_L01_001DC0E8;
extern f32 D_L01_001DC0EC;
extern f32 D_L01_001DC104;
/* .extern size hints: gas sees 4-byte objects and keeps retail's $gp-relative lw under -G8. */
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DADA0, 4");
extern s32 D_L01_001DAD9C;
extern s32 D_L01_001DADA0;
extern s32 D_00143950[];
extern s32 D_001D4BC0, D_001D4BC4;
extern u8 D_001425C0[];
extern Info_004BED50 D_L01_002C5600[];
/* Retail saves $s0 with a 128-bit sq (frame 0xA0): SN cc1's register_precision attribute sets that save width
   (rac2 src/levels/shared/L01_00324550-narrowsave.c; func_L01_0046FB40 in L01_0046A938.c). */
void func_L01_004BED50(void) __attribute__((register_precision(s0, 128)));
void func_L01_004BED50(void) {
    extern void func_003A9500(s32,s32,s32,s32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_L01_00415A58(s32,s32,s32,s32,s32,s32,s32);
    extern s32 func_00396968(s32,s32);
    extern void func_00396E50(s32,s32,s32,s32,s32,u32 *);
    extern char *func_00381FF0(s32);
    extern s32 func_L01_004127C0_004BED50(char *, f32, s32);
    extern void func_0038E150(s32);
    /* argument order of the matched callers (L39_0066FC08.c, L39_006702A0.c, L39_005E31D8.c): load_register_parameters
       emits the moves in prototype order, which gives retail's move order in both arms. */
    extern void func_0038E7E8(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
    Menu_004BED50 *m;
    s32 id, pulse, col, i, y, text, a, b, kind, yy, sy;
    u32 mid;
    u32 colors[4];
    f64 d;
    func_003A9500(58,456,(s32)(D_L01_001E0FD0*299.0f+0.5f),
       (s32)(D_L01_001E0FD0*361.0f+0.5f)+(*(s32 *)D_00143950?4:0));
    { Menu_004BED50 *o=&D_L01_002446C0;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    m=&D_L01_002446C0;
    /* abs_asm (include/vu0.h): retail's blezl/neg. */
    pulse=abs_asm(((m->timer*4)&63)-32);
    pulse+=64;
    col=func_0038DBD8(0x331465B7,0,0.8f);
    func_L01_00415A58(229,(s32)(D_L01_001E0FD0*304.0f+0.5f)+(*(s32 *)D_00143950?4:0),285,(s32)(D_L01_001E0FD0*360.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,(pulse*0x10202)|0x80000000);
    func_L01_00415A58(231,(s32)(D_L01_001E0FD0*306.0f+0.5f)+(*(s32 *)D_00143950?4:0),283,(s32)(D_L01_001E0FD0*358.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,col);
    y=m->offset-44;
    for(i=-5;i<7;i++,y+=56) {
        s32 n=i+D_L01_002446C0.selected;
        if(n>=0 && n<D_L01_002446C0.count) {
            u32 rgb;
            if(D_L01_002446C0.e[n].b18) id=0xED41;
            else if(D_L01_002446C0.e[n].b19) id=0x755D;
            else id=(D_L01_002C5600+D_001425C0[D_L01_002446C0.e[n].type])->f38;
            text=func_00396968(id,0);
            /* Dead store (kind is set again below): the rac2 twin's kind (src/pal/game/002FACD0-cc.c), whose colour use
               rac3 dropped. flow1 deletes both stores; the branch survives to jump2, and delete_computation after sched2
               removes only the jump, so retail's lbu 0x151 stays. Precedents: func_L01_004E1638 (L01_004DF428.c),
               rac2 src/pal/game/00335118-g8.c. */
            if(D_L01_002446C0.e[n].b17) kind=2; else kind=D_001425C0[D_L01_002446C0.e[n].type];
            rgb=0x66CCFF;
            yy=y+2;
            d=256.0f-(f32)yy;
            if(d<0.0) d=0.0-d;
            a=128-(s32)(d*0.75);
            d=256.0f-(f32)(y+40);
            if(d<0.0) d=0.0-d;
            b=128-(s32)(d*0.75);
            /* sy = the twin's screen_y(308) without the PAL +4, computed before the clamps (sched1 LUID tie-breaks
               give retail's slt/movz order); the PAL +4 is added in the call: kind + (sy + (D_00143950 ? 4 : 0)). */
            sy=(s32)(D_L01_001E0FD0*308.0f+0.5f);
            if(b<0) b=0;
            if(a<0) a=0;
            a<<=24;
            b<<=24;
            mid=((b+a)>>1)&0xFF000000;
            kind=D_L01_002446C0.e[n].b4?1:5;
            colors[0]=a|rgb;
            colors[1]=b|rgb;
            colors[2]=a|rgb;
            colors[3]=b|rgb;
            func_00396E50(text,yy,kind+(sy+(*(s32 *)D_00143950?4:0)),38,(s32)(D_L01_001E0FD0*38.0f+0.5f),colors);
            /* per-arm locals as in the rac2 twin (char *text; int tx; per arm): block-local pseudos for local-alloc. */
            if(D_L01_002446C0.e[n].b17) {
                char *s;
                s32 w, x, ty;
                f32 fx, fy;
                s=func_00381FF0(0x583);
                w=func_L01_004127C0_004BED50(s,0.75f,-1);
                func_0038E150(1);
                x=y+D_L01_001DAD9C-(w>>1);
                ty=(s32)((f32)(D_L01_001DADA0+0x134)*D_L01_001E0FD0+0.5f);
                fx=(f32)x/D_L01_001DC0E8;
                fy=(*(s32 *)D_00143950?(f32)(ty+4):(f32)ty)/D_L01_001DC0EC;
                func_0038E7E8((f32)(s32)(fx*D_L01_001DC0E8),(f32)(s32)((fy-D_L01_001DC104*0.75f)*D_L01_001DC0EC),(u32)(mid|0x66CCFF),s,-1,0.75f,0.80769235f,1,0,0x80808080,0.0f,0.0f);
            } else if(D_L01_002446C0.e[n].b4==1) {
                char *str;
                s32 x, ty;
                f32 fx, fy;
                str=func_00381FF0(0x178);
                func_L01_004127C0_004BED50(str,0.75f,-1);
                func_0038E150(1);
                x=y+D_L01_001DAD9C-15;
                ty=(s32)((f32)(D_L01_001DADA0+0x134)*D_L01_001E0FD0+0.5f);
                fx=(f32)x/D_L01_001DC0E8;
                fy=(f32)(*(s32 *)D_00143950?ty+2:ty-2)/D_L01_001DC0EC;
                func_0038E7E8((f32)(s32)(fx*D_L01_001DC0E8),(f32)(s32)((fy-D_L01_001DC104*0.75f)*D_L01_001DC0EC),(u32)(mid|0x66CCFF),str,-1,0.75f,0.80769235f,1,0,0x80808080,0.0f,0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_004BED50 */
