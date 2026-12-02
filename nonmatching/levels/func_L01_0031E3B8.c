/* G (2026-12-02, not landed): two forms MATCH at all 34 places, neither under the honesty rules.
 * Both have two full func_L01_004708C8 calls in `if (flag)` / `else` (the rac2 twin's form, as in the matched
 * func_L01_003CD248 / func_L01_003CDDD8) with `if (smk) smk[2] = colors[color];` repeated inside each arm, which
 * jump2 merges back into retail's single call: both calls pass &smoke (refs 3 -> 5), so global alloc takes the
 * smoke address before %hi(D_001A4EC0) (retail's $s5/$s6), and color at refs 7 ranks above the hoisted 1 (refs 5)
 * and the &at copy (retail's $s2/$s3/$s4). The repeated tail is a duplicated statement (rule 4). One form also
 * keeps the dead `s32 j = 0;` (rule 1; without it 209); the other drops it but needs -fno-sched-interblock on
 * L01_0031C1D0.c's line (the file's other 38 functions still match at level 01 with it; other levels not run).
 * With the tail after the if/else: 125 positional / 11 aligned (color $s4). A plain-C way to raise &smoke's and
 * color's reference counts the same way would close it. */
/* w2 (2026-12-02): 12 diff. rac2 twin: sheep_shot_spawn_hit_sparks (rac2-decomp src/levels/shared/L00_003FFA70.c), two full calls in an if/else: 125. Dropping the dead `j = 0` initializer: 211, so 12 depends on it (may count as steering). Still 12: u32 color, color through a pointer, &at[0], vec_add_ab. */
/* s1 (2026-11-30, nobetter): -dl numbers: &smoke (reg 244, refs 3, life 165) against %hi(D_001A4EC0) (242, refs 3, life 144), and color (127, 5/188) against the &at copy (204, 5/174): retail needs 244 before 242 and 127 before 204. one/color order, color as ?:, one set in the for init or in the body: 12; no one variable 127; j without the dead initializer 211. */
/* r2d (2026-11-30): smoke declared in loop 2's body, or in a block around loop 2 (its address pseudo hoisted to the function entry either way): 12, the same s5/s6 swap. */
/* l01a pass (2026-11-29): 12 diff (tools/check.py, level 01, file flags), from 15. func_L01_004669B0 is called through
 * the alias func_L01_004669B0_0031E3B8 with (void *, f32, f32, f32, f32, s32, void *, u32, s32), the order its other
 * callers use. Better still: fix the file's prototype (func_L01_0031D218's block) and that call to
 * (a1, 0.3f, 1.0f, 1.01f, f, 0, local, v, 1): func_L01_0031D218 checks MATCH at level 01 with it (full build not run). Left: register allocation
 * only (s5/s6 for the 0x1A4EC0 base and the smoke address, loop 2's color/at-copy s4/s2), as the notes below say. */
/* func_L01_0031E3B8 (Claude wave 14 r71, 2026-11-28). Replaces the earlier draft of this function (k6 Opus near miss (2026-11-26)). */
/* PAL near miss (r71, wave 14, 2026-11-28): 15 differences (tools/check.py, level 01, the file's flags), from the k6 Opus draft's 18.
 * Change: loop 2 has its own counter `j`, declared with an initializer (`s32 j = 0;`). Why: with a fresh counter whose first
 * reference is loop 2's own init, loop.c emits no exit value after loop 2, the function loses the empty block that insn
 * leaves, and sched1 then forms interblock regions (loop 1's decrement hoists into its first block: 211 differences). The
 * dead initializer keeps the exit-value insn (and its empty block), so every block is scheduled alone as in retail, and the
 * loop-2 counter now takes $s0 as retail (the shared counter gave $s2).
 * Left (register allocation only): the 0x1A4EC0 base and the smoke address swap $s5/$s6 (so the 0x221098 config base of
 * loop 2 is $s5 for retail's $s6), the first func_L01_004669B0 call's `move $a0, $s3` comes after the $f12/$f13 moves, and
 * loop 2's color / at-copy are $s4/$s2 where retail has $s2/$s4. A do { } while (0) around the func_L01_004708C8 call gives
 * retail's $s5/$s6 (the smoke address is then referenced at loop depth 3, so global alloc takes it before the 0x1A4EC0 base)
 * but adds a nop before loop 2's bgez and moves the stacked argument store (37). Tried without effect: count-down loops,
 * the loop-1 counter reused as color, color declared first / as a ternary, `one` set inside loop 2 (all 15 or worse); the
 * literal 1 for the last argument is not hoisted (130). The previous draft's notes follow. */
/* PAL near miss (k6 Opus, 2026-11-26): 18 differences (tools/check.py, level 01, the file's flags), from 113: vec_sub_ab/vec_add_ba for the two VU0 blocks, the life range as one call with lo/hi set in the branches, a separate n and particle pointer in the second loop, a hoisted constant-1 local for the ninth argument of func_L01_004708C8. Left: register allocation only (loop 1 s5/s6 for smoke and the 0x1A4EC0 base, the first func_L01_004669B0 call's a0 move order, loop 2 color/at-copy/counter in s4/s0/s2 where retail has s2/s4/s0). A separate counter for loop 2 gives retail's loop-2 registers but moves loop 1's decrement (211). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L01_0031E3B8 */
typedef int Q_0031E3B8 __attribute__((mode(TI)));
typedef union { Q_0031E3B8 q; f32 f[4]; } Vec_0031E3B8;
typedef struct { u8 pad[0x16C]; u8 *colors; } Config_0031E3B8;
extern Config_0031E3B8 D_L01_00221098_0031E3B8[];
extern Vec_0031E3B8 D_001A4EC0[];
extern u8 D_001425C0[];
void func_L01_0031E3B8(u8 *position, s32 unused, s32 flag, u8 *owner) {
    extern f32 func_003824E0(f32,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern void func_0038CE20(f32 *,void *,f32);
    extern u8 *func_L01_004669B0_0031E3B8(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern f32 func_00382538(void);
    extern void func_00382760(f32 *,f32,f32,f32);
    extern void func_0038CF68(f32 *,s32,f32);
    extern s32 func_00382498(s32,s32);
    extern u8 *func_L01_004708C8(void *,void *,s32,s32,f32,f32,s32,s32,s32,s32,s32);
    f32 velocity[4], at[4], smoke[4];
    s32 i;
    s32 j = 0;
    s32 life;
    s32 n;
    s32 one;
    s32 lo, hi;
    s32 color;
    f32 size, heading, angle;
    u8 *particle;
    u8 *smk;
    for(i=0;i<5;i++) {
        func_0038CE20(velocity,D_001A4EC0,-(func_003824E0(0.1f,1.5f)*0.020000001f));
        life=func_L01_00443A18(1.0f,2.0f);
        size=func_003824E0(0.15f,0.35f)*210000.0f;
        at[0]=*(f32 *)(position+0)+func_L01_00443A18(0.0f,0.1f);
        at[1]=*(f32 *)(position+4)+func_L01_00443A18(0.0f,0.1f);
        at[2]=*(f32 *)(position+8)+func_L01_00443A18(0.0f,0.1f);
 particle=func_L01_004669B0_0031E3B8(&at,0.0f,1.0f,1.01f,size,life,velocity,0x7F101010,0);
        if(particle) {
            u8 *v=particle+0x20;
            *(s16 *)(particle+0xA)=75;
            particle[3]=0x44;
            particle[9]=0x44;
            *(f32 *)(v+0x1C)=4.0f;
            *(s32 *)(v+4)=3;
            v[0xA]=0x30;
            v[0xB]=particle[0xA];
        }
    }
    one=1;
    color=1;
    if(((E240_321CB8 *)D_L01_002C5600)[D_001425C0[0x7F]].x1>=4) color=3;
    for(j=0;j<2;j++) {
        angle=func_003824E0(-0.9599310755729675f,-1.3962634f);
        heading=func_00382538();
        func_00382760(velocity,func_003824E0(0.0f,0.5f)*0.020000001f,heading,angle);
        vec_sub_ab(at, &D_L01_001E29C0, position);
        func_0038CF68(at,(s32)at,0.3f);
        vec_add_ba(position, position, at);
        size=func_003824E0(50000.0f,75000.0f);
        smoke[0]=*(f32 *)(position+0)+func_L01_00443A18(0.0f,0.02f);
        smoke[1]=*(f32 *)(position+4)+func_L01_00443A18(0.0f,0.02f);
        smoke[2]=*(f32 *)(position+8)+func_L01_00443A18(0.0f,0.02f);
        if(flag) { lo=8; hi=17; }
        else { lo=21; hi=50; }
        n=func_00382498(lo,hi);
        smk=func_L01_004708C8(smoke,velocity,0x78FFFFFF,0x101E1E1E,size,0.1f,n,1,1,-1,one);
        if(smk) smk[2]=D_L01_00221098_0031E3B8[0].colors[color];
    }
}
/* localdecomp:end func_L01_0031E3B8 */
