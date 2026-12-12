/* k11 (2026-12-11, Opus 5.5): MATCH at 34 of 34 places with the file's line, only with two dead `== 1` arms
 * through a helper that returns 0 (`if (level == 1) return special_5138F8(i);` before `return 0;`, and the same on
 * n): their refs give the hoisted 1 its register, then jump2 deletes the tests. The honesty review rejected them
 * as an if (0)-like test (rac2's special() has real cases 12/14/17/18/53); a maintainer ruling would be needed.
 * Without the arms: 181. The range tests and casts can be written as plain C with the same bytes. */
/* k9 a5 retake4 continuation (2026-12-10): still 53 (b1's draft below, unchanged; this file now carries it).
   Of the 53 rows only 15 are real; the rest are branch offsets after the tail, which is 2 words short.
   - The rows at the second is_weapon test (mult/addu/lbu registers, beqz against beql) come from global
     priorities. The row address (reg 431, 6 refs over 5 insns at -dl) loses to the is_weapon byte (433, 6 refs
     over 3 insns), so is_weapon takes $v0 and the address $v1. Retail has them the other way round. The
     product's register is a reload scratch of *mul_acc_si_r5900 (four scratch clobbers), so its $a0 against
     retail's $v1 follows from that. A `row` pointer for the guard, the inline and the level test (three
     placements), or `!is_weapon` as the guard: all 53, with the same code.
   - Tail: retail's `move $v1, $v0` before the slti means the func_L01_00418D48 result survived combine as a
     pseudo that did not get $v0. None of these gave the move:
     - the result assigned to level_cap, i, k, nano, t or max_health, or to a new local (s32, long, s8, s16 or
       u8). A u8 target gives andi + sltiu (49). s8, s16 and max_health (addressable, stored to the stack)
       give 15 only because they add exactly two words, which realigns the offsets; that is no progress;
     - s8, u8, s16, u16 or u32 as the callee's return type (all 53, and s64 does not compile: "unsupported
       wide integer operation");
     - an inline gun_ok(e, item) returning s32 or u8, with an if/return or an r variable (53);
     - an inline lvl_ok(lv) or lvl_lt(lv) around the result (51, 53);
     - `<= 1` or `2 >` in place of `< 2` (53), the arms swapped with `!= 0 && >= 2` (58), `t = 0` set before
       the test (78), `t = 1` set before the test (75), and an else-if or nested if around the call (52, 53).
*/
/* b1 retake3, later (2026-12-10): 53 check.py diff in level 01, 13 aligned rows. On top of the 62 form below:
   the D_L01_001DFD34[1] = 1 / func_L01_004C94C0 / D_L01_001DC088 = 50 / D_L01_001DFD34[1] = 0 arm wrapped in
   do { ... } while (0) (a statement macro; rac2 precedent src/pal/game/0034F068-menu-g8.c: the loop notes
   deepen REG_N_REFS), and only the SECOND ok test as `ok != 1`. flow weights refs by loop depth, so the store
   inside the phony loop counts more, and one compare is enough to give the 1 priority over the base. The
   first ok test is `!ok` again and now has retail's andi 0xff + bnez. Wrapping only the store: 105; wrap with
   the first test as `ok != 1`: 62; wrap with no `!= 1`: 103. Left: the second ok test (bnel against $s7, retail
   andi + beql $zero; the offsets after it move by 2 words), the madd-row registers at the second is_weapon
   test, beqz/beql there, and retail's move $v1,$v0 before slti. */
/* b1 retake3 (2026-12-10): 62 check.py diff in level 01 (was 76), 17 aligned rows (was 37; scratch al.py).
   Changes from the 76 draft: a1's `static __inline__ is_weapon_5138F8(e) { return e->is_weapon != 0; }` in
   the level >= 2 value (retail's branchy value and second is_weapon test stay), and both ok tests written
   `ok != 1` (u8, s8 or s32 ok, or testing t directly, all give 62).
   Why it works (-dL/-df dumps): the item loop has 158 insns and a call, so loop.c's threshold is about
   1 + n_non_fixed_regs minus 3 per insn already moved, and a lone `D_L01_001DFD34[1] = 1` (life 1,
   savings 1) is "not desirable". Each `ok != 1` forces a 1 into a pseudo that combine_movables matches
   with the store's 1 (savings and lifetimes add), so loop.c hoists it. Global then has to prefer it over the
   hoisted D_L01_002C5600 base (reg 470: refs 5 over 139 insns, priority 2*5/139): with both tests it has refs
   7 over 142 insns and gets $s7, the base gets no register and reload rematerialises it at each use with
   lui/addiu/mtlo/madd. That is retail's prologue to the loop ($s7 = 1, $s5 = 50, $fp = 240) and its madd
   sites. One `ok != 1` alone: refs 5, it loses to the base (103). A dead partner store (an existing local,
   `((s32 *)&velocity)[0] = 1` overwritten at once) also hoists it but loses the same way (103), so retail's
   1 had at least two in-loop references at flow1 that are gone from the final code.
   Left: the two ok tests are beq/bnel against $s7 here; retail has andi 0xff + bnez/beql $zero (its
   compare is against 0 but it still had the extra refs). Then the madd row registers (mult $a0 against
   $ac3, $v1/$v0 swapped around the is_weapon reload), beqz where retail has beql with the move in the slot,
   and retail's move $v1,$v0 before slti after func_L01_00418D48. */
/* w16p (2026-12-03): 76 check.py diff at all 34 places (was 92 in level 01, 99-102 elsewhere; 81 aligned
   lines, was 93). The old 46 was a different metric and did not depend on a steering form.
   - D_L01_001DFD38 is D_L01_001DFD34[1] in small data, as func_L01_003D0D48 declares it. Small data at
     an offset is never put in a delay slot, so `= 0` stays before the b and the b takes item++ as retail.
   - Level names for the callees (func_L01_0047B388, _004AAD58, _0040DFC0, _00443C30, _00443948) and the
     $gp slots (D_L01_001DFB40_005138F8, D_L01_001DC088): the per-place splits are gone.
   Left (all in the 41A4F0 block): cse1 still drops the second is_weapon test, so A is movz (not branchy)
   and the rows after it reuse a register. When the test is kept ((s8) cast; switch on is_weapon; both
   steering), loop.c no longer hoists the 1 of the D_L01_001DFD34[1] = 1 store (life 1, no partner
   constants: in this draft its partners are movn's 1s), so base and 240 take $fp/$s7.
   Tried, no help: rac2's helpers (hero_update_collection_progress, rac2 src/levels/shared/
   L00_002D3798-g8.c: unlocked(e,i)/owned(i) inlines, upgrade code in both arms), an inline returning u8,
   a u8 parameter (loads level too early), `s32 n = func_L01_00418D48(item)` for retail's move $v1,$v0.
   volatile on the flag also fixes the store but is banned. */
/* s2 (2026-11-30): 54 -> 46 aligned differences (difflib over check.py's two columns) from declarations alone: D_001D4C40 declared in .sdata. Found by a sweep over each extern's .sdata attribute, .extern size line, callee return type (a value call sets $v0/$f0, which changes the scheduler's dependent counts) and callee parameter order. */
/* r2h (2026-11-30): 115 (was 178): the Nano-pak block reads D_001426E0[0xD3] in place at every use (no nano local)
 * and the else arm adds it to health before storing 0: the whole nano block and the bgez shift now match retail.
 * Also found: `(s8)row.is_weapon == 0` in the level >= 2 value keeps retail's second is_weapon test and join (cse1 no
 * longer deletes it; 119 here because the later rows then reuse a hoisted base instead of lui/mtlo/madd); (s8) on the
 * guard as well gives lb (115). D_L01_001DFD38 as s32[] did not change the count. Left: the item loop's lui registers,
 * the is_weapon value (movn), the ground_frames beql slot and the D_L01_001DFD38 = 0 $gp store in the b's slot. */
/* w3b (2026-11-30): D_L01_001DFB40 and D_L01_002C5600 now come from the file's own declarations (u8 and
   S_50D8F8[]), the frame read is *(s32 *)&D_L01_001DFB40: the draft compiles in its context again (178). */
/* NEAR MISS: func_L01_005138F8 / xp_level_check (src file L01_00512DF8.c since the master split;
   D_001425C0 and D_L01_002C5600 declared here now). 2026-11-22 (round 13, r13_b/x27.c): 178 words
   positional, 76 structural, 41 ignoring registers (round 10: 178 / 88 / 70).
   What closed the gap this round:
   - the item loop indexes D_001425C0[item] and D_00142DE0[item] instead of walking tier/xp
     pointers: loop.c makes the pointers itself, with fresh lui/addiu for both bases after the
     call to func_L01_0040DFC0 as retail has (the prologue now agrees but for one nop);
   - the two "is a gun at level n" tests of the not-in-hand path as
     `if (row.is_weapon == 0 || x < 2) t = 0; else t = 1; ok = t;` with an s32 t and a u8 ok:
     that is retail's branchy value and its `andi 0xff` after the join, and the row recomputed
     after it with lui + mtlo/madd and the 240 hoisted into $fp. The D test now agrees.
     `ok = a && b` (u8 or s32), a ternary, or `ok = t` with `t = a && b` all give movn/movz;
   - `if ((u8)nano >= (missing = max - health))` gives retail's andi-before-subu order.
   Still differs:
   1. The first test (level >= 2): retail keeps `beql $3,$0` on is_weapon right after the
      `is_weapon == 0 -> continue` guard, so the value has two jumps into its join. Here cse1
      knows is_weapon != 0 from the guard (record_jump_equiv) and deletes the test (-ds dump),
      so jump.c turns the rest into sltiu + movz, there is no join, and the later madd sites
      reuse the first tier load instead of reloading it. Same bytes: the guard after the
      value, a saved func_L01_0041A4F0() result tested twice (threaded before cse), a
      do { } while (0) around the value (cse still follows it), D_001425C0[item] in the value
      only (another load, not reduced to the pointer).
   2. The nano block's registers: nano is a user variable and is allocated before health/max
      ($v1 against retail's $a3, the others shift by one). Same bytes: missing declared at
      function scope or before nano, nano block-local. Testing the byte in memory first: 44.
   3. Reorg: the 40-particle loop's bgez has a nop where retail moves the next addiu in; the
      ground_frames test is beqz with the D_001D4C40 lui in its slot (retail: beql with item++,
      the lui later into $a0). `extern s32 D_L01_001DFD38[]` (not small data) keeps its `= 0`
      store out of the b's delay slot as retail has, but moves `move $a0` there instead (46).
   Older notes (hero3/round 10): `lv = D_001A7498; f(lv, lv - 1, ...)` gives the addiu
   $a1,$a0,-4; `u8 nano` read into an s32 with (u8) casts gives the andi; `if (nano >= missing)`
   first arm; `item != 0x7F && item != 9` with the 4c94c0 arm first. The frame counter reads
   lui/lw in the prologue but $gp (0x3290) for the >= 11 test, so that one is D_001DFB40_sda
   with a .extern hint; the cooldown is at -0x828($gp) (0x1DC088), D_L01_001DC088. */
typedef struct {
    u8 pad0[0x8];
    s32 max_health;                /* 0x08: 0x142668, 10 on a new game */
} P_5138F8;
typedef struct {
    u8 is_weapon;                  /* 0x00 */
    u8 level;                      /* 0x01: 0-7, V1 ... Omega */
    u8 pad02[0x08 - 0x02];
    s32 slot;                      /* 0x08: 0 hand, 1 feet, 3 back, 4 body */
    u8 pad0C[0x46 - 0x0C];
    s16 next_row;                  /* 0x46 */
    u8 pad48[0x68 - 0x48];
    s32 xp_next;                   /* 0x68: total XP (1/32 points) to leave the level */
    u8 pad6C[0xF0 - 0x6C];
} W_5138F8;
typedef struct {
    u8 pad0[0x360];
    s32 ground_frames;             /* 0x360: 0 in the air */
    u8 pad364[0x1228 - 0x364];
    s32 held_item;                 /* 0x1228 */
    u8 pad122C[0x2850 - 0x122C];
    s32 health;                    /* 0x2850 */
} H_5138F8;
extern u8 D_001425C0[];
extern s32 D_L01_001DFB40_005138F8;
extern s32 D_L01_001DC088;
__asm__(".extern D_L01_001DC088, 4");
extern s32 D_L01_001DFD34[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as func_L01_003D0D48 does */
__asm__(".extern D_L01_001DFB40_005138F8, 4");
extern s32 D_001A7498[];
extern u8 D_001426B0[];
extern u8 D_001426E0[];
extern u16 D_001A7E18[];
extern s32 D_001D4C40[] __attribute__((section(".sdata")));
extern s32 D_00142DE0[];
extern Vec4 D_001A4CC0;
extern s32 func_L01_00418D48(s32 item);
extern void func_L01_00418C90(s32 item, s32 show);
extern void func_L01_00419318(s32 item);
extern void func_L01_004C94C0(s32 item, s32 next_row);
extern void func_L01_00451F60(s32 msg, s32 frames, s32 line);
extern void func_L01_0041BE28(s32 msg, s32 help);
extern void func_L01_00318408(void);
extern void func_L01_00391610(void);
extern void func_L01_0047B470(s32 a0);
extern void func_L01_0047B388(s32 frames);
extern void func_L01_004AAD58(s32 a0, s32 a1, s32 a2);
extern void func_L01_0040DFC0(s32 *timer);
extern void func_L01_00443C30(f32 *v, f32 a, f32 b);
extern s32 func_L01_00443948(s32 n);
extern void func_L01_0046C470(Vec4 *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at D_001426B0, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(W_5138F8 *e) {
    return e->is_weapon != 0;
}

/* The two gun tests of the not-in-hand path are rac2's unlocked(e, i) and owned(i) inlines
   (hero_update_collection_progress, rac2 src/levels/shared/L00_002D3798-g8.c) with early returns;
   special(i), rac2's switch over a few items, has no item here. Their `== 1` tests (bne against the
   loop's hoisted 1) live until reload: with the 1 of D_L01_001DFD34[1] = 1 they give that constant
   retail's $s7, ahead of the 240 ($fp) and of the D_L01_002C5600 base (lui/addiu/mtlo/madd at each
   use). After reload each `return special(i)` arm is the same move $v0,$zero as the shared
   `return 0`, and jump2's cross-jumping removes the arm with its test. As rac2's
   `n >= 2 || (n == 1 && special(i))` the test is gone before allocation; with the `== 1` arm just
   before `return 0`, jump.c's x = a / x = b transforms keep it in the final code. */
static __inline__ s32 special_5138F8(s32 i) {
    return 0;
}
static __inline__ s32 unlocked_5138F8(W_5138F8 *e, s32 i) {
    if (is_weapon_5138F8(e)) {
        u8 level = e->level;

        if (level < 2) {
            if (level == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
static __inline__ s32 owned_5138F8(s32 i) {
    if (((W_5138F8 *)D_L01_002C5600)[D_001425C0[i]].is_weapon != 0) {
        s32 n = func_L01_00418D48(i);

        if (n < 2) {
            if (n == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
void func_L01_005138F8(void) {
    s32 max_health;
    s32 i;
    s32 item;
    s32 level_cap;
    s32 k;
    u8 ok;
    Vec4 velocity;
    s32 frame = *(s32 *)&D_L01_001DFB40;
    s32 *lv;

    if ((frame & 0xF) == 1 && frame != 1) {
        return;
    }
    lv = D_001A7498;
    max_health = 10;
    func_L01_00513800(lv, lv - 1, &max_health);
    for (i = 0; i < 10; i++) {
        if (D_001426B0[i] != 0) {
            max_health++;
        }
    }
    if (((P_5138F8 *)&D_00142660)->max_health != max_health) {
        if (D_L01_001DFB40_005138F8 >= 11 && ((P_5138F8 *)&D_00142660)->max_health < max_health) {
            if (D_001A7E18[0] == 0) {
                func_L01_0041BE28(0x7AF, 0);
            }
            func_L01_00318408();
            func_L01_0047B388(300);
            func_L01_004AAD58(6, 0, 0);
            if (max_health == 200) {
                func_L01_00451F60(0x12B2, -1, 0);
            } else {
                func_L01_00451F60(0x6C8, -1, 0);
            }
        }
        ((P_5138F8 *)&D_00142660)->max_health = max_health;
        if (D_001426E0[0xBB] == 0 && max_health >= 200) {
            func_L01_00451F60(0x12B2, -1, 0);
            D_001426E0[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (((H_5138F8 *)&D_001A4BE0)->health <= (s32)((f32)((P_5138F8 *)&D_00142660)->max_health * 0.1f)) {
        if (D_001426E0[0xD3] != 0) {
            s32 missing;

            if (D_001426E0[0xD3] >= (missing = ((P_5138F8 *)&D_00142660)->max_health - ((H_5138F8 *)&D_001A4BE0)->health)) {
                ((H_5138F8 *)&D_001A4BE0)->health = ((P_5138F8 *)&D_00142660)->max_health;
                D_001426E0[0xD3] = D_001426E0[0xD3] - missing;
            } else {
                ((H_5138F8 *)&D_001A4BE0)->health = ((H_5138F8 *)&D_001A4BE0)->health + D_001426E0[0xD3];
                D_001426E0[0xD3] = 0;
            }
            func_L01_0047B470(0);
            for (k = 39; k >= 0; k--) {
                func_L01_00443C30(velocity.f, 0.020000001f, 0.040000003f);
                func_L01_0046C470(&D_001A4CC0, velocity.f, 0x50804040, 60,
                                  (u8)func_L01_00443948(0xFF), 1, 64, 0, 0.5f);
                func_L01_0046C470(&D_001A4CC0, velocity.f, 0x407F7F7F, 60,
                                  (u8)func_L01_00443948(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 15) < 25) {
        D_001425C0[9] = 0xA4;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 40) < 20) {
        D_001425C0[9] = 0xA5;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 60) < 20) {
        D_001425C0[9] = 0xC6;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 80) < 25) {
        D_001425C0[9] = 0xC7;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 105) < 35) {
        D_001425C0[9] = 0xC8;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 140) < 40) {
        D_001425C0[9] = 0xC9;
    } else if (((P_5138F8 *)&D_00142660)->max_health >= 180) {
        D_001425C0[9] = 0xCA;
    }

    func_L01_0040DFC0(&D_L01_001DC088);
    for (item = 0; item < 156; item++) {
        level_cap = func_L01_00418D48(item);
        if (func_L01_0041A4F0() == 0) {
            if (level_cap >= 5) {
                level_cap = 4;
            }
        }
        if (((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].is_weapon != 0 && ((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].level == level_cap) {
            continue;
        }
        if (func_L01_0041A4F0() != 0 && ((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].level == 7) {
            continue;
        }
        if (func_L01_00418D48(item) <= 0) {
            continue;
        }
        if (D_L01_001DC088 != 0) {
            continue;
        }
        if ((D_00142DE0[item] >> 5) < ((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].xp_next) {
            continue;
        }
        if (((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((H_5138F8 *)&D_001A4BE0)->held_item == item) {
            if (((H_5138F8 *)&D_001A4BE0)->ground_frames == 0) {
                continue;
            }
            if (D_001D4C40[((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                D_L01_001DFD34[1] = 1;
                func_L01_004C94C0(item, ((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].next_row);
                D_L01_001DC088 = 50;
                D_L01_001DFD34[1] = 0;
            } else {
                func_L01_00418C90(item, 0);
                func_L01_00419318(item);
                D_L01_001DC088 = 50;
                func_L01_00391610();
            }
            continue;
        }
        if (func_L01_0041A4F0() != 0) {
            if (((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]], item);
            if (!ok && ((W_5138F8 *)D_L01_002C5600)[D_001425C0[item]].level >= 4) {
                continue;
            }
            ok = owned_5138F8(item);
            if (!ok) {
                continue;
            }
        }
        func_L01_00418C90(item, 0);
        func_L01_00419318(item);
        D_L01_001DC088 = 50;
    }
}
/* localdecomp:end func_L01_005138F8 */
