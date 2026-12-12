/* 2026-12-12. A typed third parameter to func_003C2F58 leaves the two argument
 * moves in the same order. Inlining the joint lookup at both sites gives 59
 * differences. Inlining it only at the second site after setting po gives 2. */
/* a2 retake5 (2026-12-10): 2 stays. The box2 permuter's score-3 outputs (base 4) all hinge on
 * `func_L09_003DF890(m, &origin, ...)`: under check.py that is 180, one extra `move $s2,$s3` (gcse's hoisted copy)
 * shifts every later branch offset, which the permuter's scorer counts as one insertion; its other edits are
 * inline_fn/new_var noise. do { } while (0) barriers in block 19 (sched1 block of the call): after the first call
 * 4, around both calls 4, after the second call 4, around the target copy 4, before the first call or empty 2.
 * Why none can split the tie: the insn after a loop note depends on every register's whole reg_last_uses list,
 * so `$4=r116` (391) and `$6=r117` (395) gain the same dependent (r116's list holds 391, r117's 395) and stay
 * equal on deps (4/4 after the second call; dump shows 391 {414,400,397}, 395 {414,402,397} without it). The
 * argument moves are always emitted a0, a1, a2 (MIPS has no PUSH_ROUNDING, so calls.c leaves PUSH_ARGS_REVERSED
 * undefined and load_register_parameters runs i = 0..n), so luid always favours a0. Priority (11 via the call),
 * weight (+1 each: po lives on, as retail's $s3 does for func_L09_003DF890) and class (both independent of the
 * last-issued constant) cannot differ with this block's insns either. */
/* p7 (2026-12-07): the draft no longer compiled in its file (L09_003C5E78.c now declares func_00382348 as f32 *(void *),
 * func_L09_003DF890 as void (void *, void *, void *, s32, f32) and func_L01_00448728 as returning f32; tools/match.py takes
 * those as context). With those prototypes it is 7 (tools/match.py, level 09): the 2 below plus a $v0/$v1 swap in the three
 * stores after the func_L09_003DF890 call. The swap goes away when that callee is declared with its real return type,
 * `extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);` (its matched definition in L09_003DF890.c returns u8 *):
 * 2 again, and func_L09_003C6D50, the block that holds the file's declaration, still matches with it (match.py; its check
 * runs with --no-context because of a context clash that is already there). This draft declares it that way, so it needs
 * that one line of func_L09_003C6D50's block changed before it compiles in the file.
 * Left (2): block 2's func_003C2F58 call, `move $a2,$s3` before `move $a0,$s4`. sched_explain, both passes: the two moves
 * tie on priority 11, weight +1 and 3 dependents (the call, the next writer of the register, the block's jump), so the
 * source order decides, and that is always $a0 first. In sched2 the movz goes first on 4 dependents and the two moves
 * follow in sched1's order, so retail needs the $a2 move issued first in sched1.
 * Tried, none gives that: the later uses of po in block 2 written as &origin (measured on the 7 form: 7 for the
 * vec_sub_ab operand alone, 180 with the func_L09_003DF890 argument: gcse hoists a copy of the address to the end of the
 * block and it takes $s2); po assigned between the two conditions of the if with a comma
 * (3: the $a0 move goes above the movz) and the same with the later uses as &origin (61: cse2 makes the hoisted register
 * the canonical one, po's assignment is deleted and block 1 loses its copy); &origin everywhere with no po at all (57:
 * block 2 becomes `addiu $a2,$sp,0x20 ... movz; move $s2,$a2; jal; move $a0,$s4`, retail's order with the two registers'
 * roles exchanged, and block 1 loses the $v1 temporary). Not tried: a do { } while (0) barrier; by the scheduler's rules
 * its notes sit between statements, so it cannot come between the two argument moves. */
/* w15j (2026-12-03): 2 at all 5 places. The do { } while (0) around block 1's two distance calls (rac2 citation) fixes the m/po $s3/$s4 swap (po 8 refs at depth 2 beats m 3*9/246 despite update_equiv_regs doubling po to 176 from the REG_EQUAL on block 1's copy po = T). Left: block 2's func_003C2F58 call, retail moves a2 before a0 (a0 in the jal slot); sched1 ties $4=m and $6=po on priority 11, weight +1 and dependents 3 (414/400/397 vs 414/402/397), luid picks a0. Only a dying a2 source would win (pure &origin in block 2: the arg becomes a temp + gcse copy, 57-180). Tried without effect (2): po set before the if / before the call / in the arg, selector local or if-assigned or 17 + (x != 0), nested ifs, do-while around the call or po set, -fno-sched-interblock; == 0 ? 17 : 18 gives movn (5). */
/* w4c (2026-12-02): 17; no loops, so refs are unweighted. po loses because update_equiv_regs doubles its live length (88 -> 176) from the REG_EQUAL note on block 1's copy po = T; without the note po would win (2*6/88 > m's 0.110). Setting po directly removes the copy (295) */
/* s2 (2026-11-30): 23 -> 18 aligned differences (difflib over check.py's two columns) from declarations alone: func_L09_003DF890 returning s32. Found by a sweep over each extern's .sdata attribute, .extern size line, callee return type (a value call sets $v0/$f0, which changes the scheduler's dependent counts) and callee parameter order. */
/* s1 (2026-11-30, nobetter): -dl: m is 9 refs / 246 insns (3*9/246 = 0.110), po 6 / 176 (0.068). A second pointer for block 2 (po2, set before the call or in its argument) does put m in $s4, but block 1 then folds the &origin temporary into po (addiu $s3, $sp, 0x20; move $a2, $s3) because po is single-set there: 295. Block 2 with &origin written out and po assigned once more at its start: 126; po initialised at its declaration: 206. A local copy of the parameter (u8 *m = arg, at the top or after the early return): 22, the copy is merged. Retail needs either m at 7 refs or fewer, or a two-set po that is not block 2's pointer. */
/* r2g (2026-11-30): 25 -> 22. The shot scale as one ?: operand, `shot = (c ? D_L09_001DA9F0 : D_L09_002F1D50[i]) * shot;`, gives retail's mul.s $f20, $f0, $f20 (an if/else scale temp, `*=` or `sc * shot` stay 25); the 0.019f product stored in `turn` first (`turn = func_0038D098(..) * 0.019f; p[0x764] += turn;`) gives retail's $f13 (turn is the func_0038DAB8 argument, so it prefers $f13). Tried without gain: the 0x762 toggle as s16 ^=, u16 = x ^ 1, == 0 (22), 1 - x (142); po block-scoped in each block (295: block 1 loses the move to $s3). regalloc: m 9 refs/246 (0.110) beats po 6/176 (0.068); retail needs po allocated first (two short pseudos), but a single-set po in block 1 is propagated away. */
/* func_L09_003C6388: near miss (k6, 2026-11-26), 16 aligned differences in its file with the file's flags. From the
   functional C with the two xyz subtractions through vec_sub_ab (retail has lqc2/lqc2/vsub/sqc2) and the origin pointer
   passed as `po = &origin`. Left: register allocation only (retail copies &origin from $v1 into $s3 in the first
   block, $s3/$s4 roles swapped in the second, `shot` multiply operand order, the 0x716/0x762 temporaries). */
/* w3a (2026-11-30): 25 positional differences (was 129). One pointer `po` for &origin across both blocks, set
   AFTER block 1's call (the call itself takes &origin), and used in block 2's call, vec_sub_ab and
   func_L09_003DF890: block 1 is now retail's `addiu v1; move a2,v1; move s3,v1` and block 2 its single s3.
   Left: m and po swap $s3/$s4 for the whole function (global-alloc priority), the shared `shot` mul.s
   operand order (both branch orders and `*=` give the same), the 0x716/0x762 temporaries, and f13 vs f0
   for the 0.019f product. Tried without effect: po = &origin before the call (either block), a second
   pointer po2 for block 2 (295, block 1 reverts), D_001A4CC0 = *po, p assigned after the declarations,
   statement order of the three stores after func_L09_003DF890. */
#include "vu0.h"
/* functional: high. Rewritten from the PAL assembly (NTSC draft differs: frame counter % 37, cooldown 8, scale 0.6f, other globals/callees); VU0 xyz subs as plain float ops. Compiles at level 09, same stack (0xA0); diffs are scheduling. Switch-free; D_001A4CC0+0x24E4 is the game-mode word the draft names as .state. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C6388;
extern s32 D_L09_001DFBC0;
extern s32 D_001D545C;
extern f32 D_L09_001DA9F0;
extern u8 D_0014275B[];
extern f32 D_L09_002F1D50[];
extern V4_003C6388 D_001A4CC0;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004E9980(void *, f32, f32, f32, f32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CB00(void *);
extern f32 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_003A52A0(s32, s32, void *);
extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);

void func_L09_003C6388(u8 *m) {
    V4_003C6388 temp, direction, origin, target;
    V4_003C6388 *po;
    u8 *p = *(u8 **)(m + 0x68);
    u8 *a, *b;
    f32 *extra, *extra2;
    f32 yaw, accel, speed, limit, shot, turn, da, db;

    if (*(s32 *)(p + 0x758) == -1) {
        return;
    }
    if (D_L09_001DFBC0 % 37 == 0) {
        temp = D_001A4CC0;
        func_003C2F58(m, *(s16 *)(p + 0x762) ? 18 : 17, &origin);
        po = &origin;
        D_001A4CC0 = origin;
        if (*(s32 *)((u8 *)&D_001A4CC0 + 0x24E4) == 49) {
            a = func_L01_004E9980(&target, 18.0f, *(f32 *)(m + 0xF8), 2.3561945f, 0.5f, 5, 1);
            b = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
            if (a == 0) {
                *(u8 **)(p + 0x75C) = b;
            } else if (b == 0) {
                *(u8 **)(p + 0x75C) = a;
            } else {
                /* the group's loop notes make flow count these two reads of po at loop depth 2
                   (8 refs), so global alloc gives po $s3 before m, as retail; rac2 precedent for the
                   same effect: src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs
                   count deeper) */
                do {
                    db = func_L01_0040E570(po, b + 0x10);
                    da = func_L01_0040E570(po, a + 0x10);
                } while (0);
                if (da < db) {
                    *(u8 **)(p + 0x75C) = a;
                } else {
                    *(u8 **)(p + 0x75C) = b;
                }
            }
        } else {
            *(u8 **)(p + 0x75C) = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
        }
        D_001A4CC0 = temp;
    }
    func_0038CB00(p + 0x716);
    if (*(u8 **)(p + 0x75C) != 0) {
        u8 *o = *(u8 **)(p + 0x75C);
        vec_sub_ab(&temp, o + 0x10, m + 0x10);
        extra = func_00382348(*(u8 **)(p + 0x75C));
        if (extra != 0) {
            temp.z += extra[4];
        }
        yaw = func_0038D160(temp.x, temp.y);
        if (func_0038CEA8(&temp) > 30.0f) {
            *(u8 **)(p + 0x75C) = 0;
        }
        accel = 2000.0f;
        speed = 3000.0f;
        limit = 300.0f;
        *(f32 *)(p + 0x764) = yaw;
        if (*(s16 *)(p + 0x716) <= 0 && *(u8 **)(p + 0x75C) != 0) {
            func_003C2F58(m, *(s16 *)(p + 0x762) ? 18 : 17, po = &origin);
            extra2 = func_00382348(*(u8 **)(p + 0x75C));
            target = *(V4_003C6388 *)(*(u8 **)(p + 0x75C) + 0x10);
            if (extra2 != 0) {
                target.z += extra2[4];
            }
            vec_sub_ab(&direction, &target, po);
            func_0038CF68(&direction, &direction, 0.6f);
            shot = 10.0f;
            if (func_L01_0041A4F0() != 0) {
                shot = (D_001D545C == 7 && D_0014275B[0] != 0 ? D_L09_001DA9F0 : D_L09_002F1D50[D_001D545C]) * shot;
            }
            func_003A52A0(3, 0, m);
            func_L09_003DF890(m, po, &direction, 0x10000, shot);
            *(s16 *)(p + 0x716) = 8;
            *(u8 *)(p + 0x7AE) = 1;
            *(u16 *)(p + 0x762) ^= 1;
        }
    } else {
        accel = 200.0f;
        speed = 5000.0f;
        limit = 60.0f;
        *(s16 *)(p + 0x760) = *(s16 *)(p + 0x760) - 1;
        if (*(s16 *)(p + 0x760) <= 0) {
            turn = func_003824E0(-1.5707964f, 1.5707964f);
            if (turn > -0.5f && turn <= 0.0f) {
                turn = -0.5f;
            } else if (turn < 0.5f && turn > 0.0f) {
                turn = 0.5f;
            }
            *(f32 *)(p + 0x764) = func_0038DAB8(*(f32 *)(p + 0x764), turn);
            *(s16 *)(p + 0x760) = (func_00382498(30, 300) * 5 + 2) / 6;
        }
        *(f32 *)(p + 0x770) = func_0038DAB8(*(f32 *)(p + 0x770), 0.06981318f);
        turn = func_0038D098(*(f32 *)(p + 0x770)) * 0.019f;
        *(f32 *)(p + 0x764) += turn;
    }
    func_L01_00448728(p + 0x724, *(f32 *)(p + 0x764), p + 0x76C,
                      (accel * 0.017453292f) * 0.00040000002f,
                      (speed * 0.017453292f) * 0.00040000002f,
                      (limit * 0.017453292f) * 0.020000001f, 0);
    yaw = func_0038DB00(*(f32 *)(p + 0x724), *(f32 *)(m + 0xF8));
    func_0038D750(p + 0x570, 2, yaw);
}
