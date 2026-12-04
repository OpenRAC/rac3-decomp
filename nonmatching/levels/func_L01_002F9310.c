/* w15e (2026-12-03): 5 at all 34 places (was 13 at 30 of them: the _sda names were level-01 addresses; now D_L01_ names with .extern hints like func_L01_002F7808).
 * rac2 ancestor: part_spawn_trail_puff_pal (SCR/research/rac2-decomp/src/pal/game/00303950-cc-g8.c): the a2 colour and the tint/colour ranges are elements of one
 * macro-addressed s32 block (D_L01_001DC2E0_002F9310[1], [2], [3], [5], [6]); same 5 either way.
 * Residual: a2 load must precede a1 load. load_register_parameters always emits a1 before a2 and combine puts each load at its move, so luid wins the tie
 * (equal priority 4, weight 1, class 3, 1 dependent) in sched1 and sched2. The only route is a pseudo with a multi-block MEM REG_EQUIV (update_equiv_regs
 * replace), which nothing creates for a global load. Tried: rac2 prototype order (f14 6th) 5, inline wrapper with reordered params 5, call per arm 120,
 * D_L01_001DC2E4 in .data (split lui goes to top) 10, -fno-sched-interblock 5, -mno-split-addresses 83. */
/* A (2026-12-02, nobetter): sched2 picks the a1 load (insn 54) over the a2 load (56) at t=3 on luid alone;
 * priority, class against the last insn and dependent count are equal. That luid is sched1's output order,
 * which is argument order, since a1's move is always emitted before a2's.
 * a1's load can only come last if its argument is a plain register move at sched1 that local-alloc later
 * turns into the load (a single-use pseudo with a REG_EQUIV to the memory, via update_equiv_regs).
 * combine merges such a pseudo back into the move unless a store or call separates them, and retail's
 * block has neither.
 * Tried: `const` on D_L01_001DC30C or D_L01_001DC2E4: 5. A `life` local loaded before the direction
 * call: 118 (kept in $s1 across the call). */
/* w5b (2026-12-02): 5; the a1 (life) and a2 (colour) loads tie on every sched key in both passes, so luid (prototype order) wins; retail's a2-first needs a dying source pseudo or a later call using a2. Call per arm 120, const life 118, colors[3] 15, canonical prototype 9 */
/* w2 (2026-12-02): 5 diff. sched1: the $5 (insn 54) and $6 (insn 56) loads tie for the memory unit at t=3; 54 wins on luid. Tried: direction ternary inline in the call 5, as if/else 5, no `point` local 114, `direction = X; if (...) direction = -direction;` 106. */
/* r2b (2026-11-30): sched1 explain: the four argument loads tie at p=4, w=+1 and go by luid = argument order (f12, f13, a1, a2); only a precomputed a2 (a REG value before the load loop) or one more dependent on its load would put it first; no plain C found for that. Still 5. */
/* k6 agent 4b (2026-11-26): still 5 rows (4 aligned). Tried: all 84 float positions of func_L01_0046B458's three f32 parameters (and the matching call order), the D_L01_001DC2E4 / D_L01_001D66B0 / D_L01_001DC30C arguments through block locals in every order, D_L01_001DC2E4 through its alias or an unsized array (gcc then splits it and its lui goes to the top: 10). sched1 dump: the four argument loads issue one per cycle in luid order (= argument order), so a1's gp load precedes a2's. Permuter (box1, 6000 iterations): no change from 40. */
/* PAL near miss (Codex wave 10): near miss: 5 words differ with the file's flags.
 * Worker's note: 5 differing words /121; build/codex/w553/func_L01_002F9310.a07.log; first effect-call argument load order (0x68-0x78); three distinct wordings retain identical residual; type contract compiles cleanly: build/codex/w553/func_L01_002F9310.contract.log
 */
#include "common.h"
/* localdecomp:start func_L01_002F9310 */
#include "vu0.h"
extern s32 D_L01_001DC310, D_L01_001DC2E0, D_L01_001DC308, D_L01_001DC30C;
extern f32 D_L01_001DC300, D_L01_001DC2D0, D_L01_001DC2C8;
extern f32 D_L01_001DC304;
extern f32 D_L01_001DC2CC;
extern f32 D_L01_001DC2D8;
extern s32 D_L01_001DC2E0_002F9310[] __attribute__((section(".sdata")));
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221190 __attribute__((section(".data")));
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DC310, 4");
__asm__(".extern D_L01_001DC2E0, 4");
__asm__(".extern D_L01_001DC308, 4");
__asm__(".extern D_L01_001DC30C, 4");
__asm__(".extern D_L01_001DC300, 4");
__asm__(".extern D_L01_001DC2D0, 4");
__asm__(".extern D_L01_001DC2C8, 4");
void func_L01_002F9310(u8 *m, s32 disabled) {
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern u32 func_0038DBD8(u32,u32,f32);
    extern void func_L01_0046B458(void *,f32,f32,s32,s32,s32,s32,void *,f32,s32);
    extern u8 *func_L01_0046C2E8(void *,s32,s32,s32,s32,s32,s32,s32,f32);
    extern void func_L01_00443B88(void *,f32,f32);
    extern void func_L01_0046C470(void *,void *,u32,s32,s32,s32,s32,s32,f32);
    vu0_v4 velocity, position;
    s32 direction, life;
    u32 color;
    u8 *effect;
    qzero(&velocity);
    if (!func_00382468(D_L01_001DC310)) {
        u8 *point=m+0x10;
        direction = func_00382468(1) ? -D_L01_001DC308 : D_L01_001DC308;
        func_L01_0046B458(point,D_L01_001DC300,D_L01_001DC304,D_L01_001DC30C,D_L01_001DC2E0_002F9310[1],2,direction,D_L01_001D66B0,0.0f,0);
    }
    effect=func_L01_0046C2E8(m+0x10,D_L01_001DC2E0,0,0,0,2,0,0,D_L01_001DC2D0);
    if(effect) effect[2]=*D_L01_00221190;
    if(!disabled && (D_L01_001DFB40 & 1)) {
        func_L01_00443B88(&position,0.0f,0.05f);
        vec_add_ba(&position,&position,m+0x10);
        velocity.z=-(func_003824E0(D_L01_001DC2C8,D_L01_001DC2CC)*0.020000001415610313f);
        life=(func_00382498(D_L01_001DC2E0_002F9310[5],D_L01_001DC2E0_002F9310[6])*5+2)/6;
        { f32 blend=func_003824E0(0.0f,1.0f); color=func_0038DBD8(D_L01_001DC2E0_002F9310[2],D_L01_001DC2E0_002F9310[3],blend); }
        func_L01_0046C470(&position,&velocity,color,life,func_00382468(255)&255,0,64,0,D_L01_001DC2D8);
    }
}
/* localdecomp:end func_L01_002F9310 */
