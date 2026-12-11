/* k9 b13 retake4 (2026-12-10, parked; draft unchanged, 2385 positional under @ps2as, 2218 on the file line). Tested
 * b7's "$16 is a whole-function reload spill register" hypothesis with -dl/-dg dumps of this draft and the 2.9-ee
 * reload1.c (2.95 has the same slot pass). Result: the hypothesis does not fit retail; A was an allocation FAILURE.
 * 1. Slot order: reload() first calls alter_reg (i, -1) for every pseudo in regno order (reload1.c:797) and gives
 *    each pseudo without a hard reg or an equivalence a new slot (MIPS frame grows upward, so slots ascend in that
 *    order). Pseudos evicted later by spill_hard_reg share spill_stack_slot[from_reg] and get slots only after all
 *    of those. Retail's `this` at 0x23B0 and A at 0x23B4 are the first two slots, so both had no hard reg when
 *    reload started (this = lowest pseudo, A the next stack pseudo by regno). C at 0x2428 (last) fits either way.
 * 2. Why retail sets A through $16: A's two sets (lui = HIGH, ori = IOR; "set 2 times", so no REG_EQUIV) were split
 *    by the first call in sched1's order (both hoisted towards the top, the ior after the jal). With A on the stack,
 *    reload inherits one output reload register across both sets and deletes the first store, so that register lives
 *    across the call and must be call-saved: $16, the first call-saved reg in REG_ALLOC_ORDER. sched2 then hoists the
 *    ori above the jal ($16 is not clobbered), leaving `lui $16; ori $16; jal; ...; sw $16, 0x23B4($sp)`. Every other
 *    A use in retail is a plain reload into $3/$6/$7 (lw 0x23B4), so $16 was not a spill reg for A's uses.
 * 3. This draft (lreg/greg): A = reg 209 (44 refs / 953 insns, crosses 71 calls) is local-alloc's top call-crossing
 *    qty and gets $19. The five cse'd constants 123/208/629/251/129 (label address, 12, ids; 21..48 refs) get
 *    $18/$20/$21/$22/$23 in local-alloc but have no hard reg in greg's final dispositions and are rematerialized, as
 *    in retail. B = 637 is global-allocated to $fp (as retail), C = 1141 and `this` = 116 are stack pseudos (as
 *    retail). So A's register is the one structural allocation difference among these values.
 * 4. Open for the next holder: why A failed local AND global allocation in retail. Measured priorities here
 *    (floor_log2(refs) * refs * size / life): A 0.92, 123 0.59, 208 0.44, 629 0.33, 251 0.19, 129 0.19, so A wins
 *    every call-saved reg it wants. Retail needs either a much lower A priority (fewer refs per pseudo, a much
 *    longer life) or A not being a local qty at all. A label (basic-block boundary) inside A's range makes it a
 *    global pseudo, which competes after local-alloc has filled $18..$23. But retail has no branch at all, so such
 *    a label would have to survive to local-alloc and vanish later (unlikely); the priority route is the likelier one.
 */
/* k9 b7 retake3 (2026-12-10, released after reading; draft unchanged): one hypothesis for item 3/7 below, from the
 * 2.9-ee reload1.c (order_regs_for_reload / find_reload_regs / spill_hard_reg): spill_regs is rebuilt per insn; a hard
 * reg is a spill candidate there unless live as a HARD reg across the insn, free regs (no live pseudo) come first in
 * reg_alloc_order, then occupied ones by ascending refs of the pseudos living in them, and spill_hard_reg evicts those
 * pseudos to stack slots for the WHOLE function (slot order = eviction order). Retail's A in the first slot after
 * `this` and $16 as a round-robin reload register fit "local-alloc gave A $16 (here: $19, since $16/$17 hold the item
 * pointers) and the first insn short of free call-clobbered regs evicted it". So the order of qtys in local-alloc's
 * $16..$19 (item pointers vs A) may be the first thing to move, before the insn that runs out of registers.
 * Choice of reload reg afterwards: allocate_reload_reg rotates last_spill_reg over spill_regs (hard-reg order), so
 * one extra/missing reload earlier shifts every later pick (this is what decided func_003A4288's last rows). */
/* k9 b6 retake2 (2026-12-10): pass research, no new best (draft below unchanged: 2385 positional under "... @ps2as",
 * 1569 rows outside a difflib alignment of macro-normalised asm). What decides the open rows, measured with -dj/-ds/-dt/
 * -dN/-dS/-dl/-dg dumps of this draft (gcc 2.9-ee source used for reading: ~/RACSwarm/permute-rac2/cwork/src/gcc):
 * 1. cse.c flushes its table when `num_insns++ > 1000` inside one cse block. With no labels the whole function is one
 *    block, so cse1 flushes before non-note insn 1002 and 2004 of the .jump dump, cse2 before insn 1002 of the .cse dump
 *    (cse1's output). Here: cse1 at item 47 (between its 0x706EC8FF store and its first 1.0f set) and item 92; cse2
 *    after item 62's stores. Group boundaries in the final code follow exactly: 0x706EC8FF pseudo A = items 9..62 (cse2
 *    merges cse1's second pseudo back into A up to its own flush), B = 64..92, C = 93..94 (cse1's second flush, never
 *    merged because cse2 no longer knows B == const); 1.0f $f20/$f21 boundary = cse1's first flush (regmove's
 *    optimize_reg_copy_1 rewrites uses after cse2's copy `X = $f20-pseudo`, across calls, since flag_exceptions is 0).
 * 2. Retail's boundaries (value-item ordinals of the f5C/f4C/f54 stores): A 40 | B 24 | C 3 and 1.0f 29 | 38 in both
 *    fields; here A 41 | B 24 | C 2 and 1.0f f54 28 | 39. So retail's cse1 flush #1 falls after BOTH 1.0f sets of
 *    item 47, flush #2 before item 92's 0x706EC8FF set, and cse2's flush between item 61's and item 62's 0x706EC8FF
 *    stores. Same per-item insn counts can satisfy all three only with the right store order: of all 720 orders of the
 *    six value stores, the ones putting f48/f50/f4C/f54 first, then f58, then f5C last hit all three windows (e.g. the
 *    matched sibling func_L39_0069F650's order 58,48,50,4C,54,5C misses by -1/0/+2), but they all lose the float
 *    continuity at item 92 (a third 1.0f pseudo in $f24 for items 93/94): retail needs cse1's flush #2 to fall BETWEEN
 *    a 1.0f set of item 92 and its store (that copy `X = old` survives and lets cse2 merge items 93/94 back). No order
 *    gives all four; best structural score 3 (value-group mismatches) vs 4 for this draft, diff counts worse (2416+).
 *    Levers measured (pre-cse insns at item 48 / item 92, post-cse at item 62; this draft 1018/1993/993):
 *    tex local for the empty label (sibling style) 938/1825/991; `f32 one` param for f4C/f54 990/1930/995; chained
 *    f4C = f54 989/1929/995; const params, u16 id, char * label, zero-valued params for f48/f50: no change (integrate.c
 *    substitutes constants that are valid store sources); a typed item_init(b, type, ...) helper: same counts, but it
 *    hoists the type constants into saved regs ($16 = 1, $17 = 4), which retail does not do for 4.
 * 3. Retail's $16 is a reload spill register, not an allocated pseudo: it carries short-lived constants that sched2
 *    hoisted above the jal (li $16, 12 before items 17,19,27,29,37,39,...; 0xED3D at 69; 1 at 70; 0xED26 at 78/87) and
 *    the tail's stack reloads; that is choose_reload_regs' round-robin over spill_regs landing on $16. Retail leaves
 *    $18..$23 untouched until the page tail, yet A lives in stack slot 0x23B4 (the first slot after `this`), so A was
 *    not short of registers: it must have been in a register that reload took as a spill register (reload1.c
 *    order_regs_for_reload / maybe_mark_pseudo_spilled, then finish_spills). Here reload never spills a pseudo
 *    ("now on stack" never appears in the -dg dump; its spill regs are $2,$3,$4,$6,$7,$8 only), local-alloc gives A $19
 *    (it is the top local qty: 44 refs over 953 insns) and the 26 stack pseudos are global-alloc failures. Retail has
 *    32 slots (this, A, 29 more, C at 0x2428, one more), here 28. The open question for the next holder: which insn in
 *    retail needs a reload register when no call-clobbered register is free (that makes a saved register a spill reg).
 *    Retail's tail computes most page.items addresses late into fresh registers ($18..$25, $30), here they are hoisted
 *    copies spilled to the stack, so the tail's shape is probably where that insn is.
 * 4. The columns: retail keeps D_L39_0024957C/80 in $f22/$f23 through item 54 and reloads them from memory from item
 *    64; here cse2 turns item 54's load into a copy and regmove moves items 54..85 onto it ($f24/$f25, two more saved
 *    floats, frame 0x24B0 regs 20/7 or 20/6 with $f24/$f25 saves instead of retail's $f20..$f23 only).
 * 5. Not C++ with exceptions: g++ -fexceptions stops regmove's copy propagation at every call, which moves the 1.0f
 *    boundary to cse2's flush (item 62/64), unlike retail. C++ -fno-exceptions does not give C's code either (1569 ->
 *    2139 unaligned, contrary to the k9/a1 note below).
 * 6. Allocation detail (-dl/-dg of this draft): the 0x706EC8FF pseudo A is ONE local-alloc qty (its "2 sets" are the
 *    lui/ori split, so no REG_EQUIV and a stack slot when unallocated, as in retail); it is the top call-crossing qty
 *    (44 refs over 953 insns) and gets $19 because $16/$17 hold the item pointers and $18 the label's high part in the
 *    prologue. The other cse-merged long constants (label address, type 12, the ids: regs 123/208/629/251/129, 21..48
 *    refs) get $18/$20..$23 in local-alloc but end up rematerialized in the final code here AND in retail (la / li
 *    before each store), so they are not the difference. Retail's stack-slot order (this, A, ...) shows A had no hard
 *    reg when reload started, i.e. local and global both failed for it, while the final code references $18..$23 only
 *    from item 87/96 on. Both fit if retail had higher-priority qtys in $18..$23 during A's life whose sets sched2
 *    later sank into the tail (sched2 can delay a low-priority `addiu $r, $sp, X` to its only consumer). Here no such
 *    qty overlaps A (the p pseudos reused by the page stores belong to items 64+, after A dies). The tail itself is
 *    close: retail 63 fresh `addiu sp` + 31 slot reloads for the 95 page stores, here 64 + 28.
 * 7. $16/$17 in the page tail: retail computes the fresh page.items addresses into $2..$15, $18..$21, $24, $25, $30 and
 *    never into $16/$17 (it reloads spilled ones through $16: lw $16, 0x2418(sp), ...); here the tail allocates $16/$17
 *    like any other register (max 20 live fresh addresses here vs 16 in retail). With items 3 and 6 this says retail's
 *    $16 (and probably $17) were reload spill registers for the whole function (choose_reload_regs rotates over
 *    spill_regs, which explains `li $16, 12` etc. hoisted above calls by sched2), so retail had an insn where every free
 *    call-clobbered register was taken and reload had to take a saved one. Find that insn first; the A spill and the
 *    item-4/17/19/... constants should follow from it. Sweeps that did NOT move A off $19: all 720 store orders, the
 *    same with the typed helper and with a `tex` local for the empty label (scores in item 2).
 * Method (scratch scripts, not committed): compile with tools' dump flags (FL="-O2 -G8 -fopt-stack
 * -mno-check-zero-division @ps2as"), count non-note insns per item in the .jump/.cse dumps, and compare the per-field
 * register sequences (sources of the f5C/f4C/f54 stores) with retail's; that signature is far more stable than the
 * positional diff count for this function.
 */
/* k9 foundation c3 (2026-12-10): PART MAP and structure. Diff when this file was made: ckall.sh = 2218 (unchanged by the
 * renames below; the draft is the k9/a1 one, 2385 positional under "... @ps2as").
 *
 * WHAT IT IS: constructor of one multiplayer-menu screen class (screen id 33 in func_L39_00686768's factory,
 * object size 0x304, class vtable D_L39_0047E998). Calls mp_menu_init (func_L39_00688388), sets +0x60 vtable, +0x2A4 = this
 * + 0x304 (the items' buffer follows the object), +0x2AC/+0x2B0 = -1, +0x2B4/+0x2C0 = 0, then builds 95 item
 * descriptions as stack locals and hands them to mp_menu_build_items (func_L39_00689670, vtable +0xE8) through a
 * description (Desc_006BE7E0: rect at +0x38..+0x44, state +0x48 = 0x2E, count +0x4C, items[] from +0x50).
 * It is one big table-shaped screen: header row of text, then a grid of 8 rows x 10 widgets (a label, four type-12
 * value widgets at x columns 7C/80/84/88, two more at 8C/90, a label at 94, two at 98/90), then 2 extra widgets.
 * Probably a per-player (8 rows) settings or stats table; the text ids (func_0059A970 args 0xFD1, 0xFF9, 0x1666,
 * 0x1332, 0x1607, 0x1631..0x1633) are not decoded.
 *
 * ITEM KINDS (descriptions; widget classes built from them by mp_menu_build_items, L39_00689610.c):
 *   Label_006BE7E0  type 1  -> widget func_L39_0067FAE8 (0x6C bytes)    80 bytes on stack (base 0x48 + 8)
 *   Choice_006BE7E0 type 4  -> widget func_L39_00680F08 (0x84)           base + u8 f48, s32 f4C = 0x25 (arg)
 *   Value_006BE7E0  type 12 -> widget func_L39_00685BC8 (0x84)           f48 = 0, f4C = f54 = 1.0f, f50 = 0, f58 = id,
 *                                                                        f5C = 0x706EC8FF (same shape as Lbl_0069F650 in
 *                                                                        L39_0069F650.c, the 39th screen's ctor)
 *   Base (all)      +0 type, +4 label[0x34] (0 or a func_0059A970 text id; empty label D_L39_00249550 is the 4-byte
 *                   $gp-relative array), +0x38..0x44 x, y, w, h; set by mp_menu_item_init (func_L39_0068CD28).
 *   Stack slots: item i sits at $sp + 0x50*i for i = 0..94 (declaration order below is retail's), the Desc after them.
 *
 * PART MAP (asm 006BE7E0..006C0F00 -> C section -> status). Asm addresses are the jal to func_0068CD28 of each part;
 * "status" = how far that part's instruction stream is from retail (positional diffs are global, so the status is
 * qualitative: the calls, args and call order of every part are right; the open work is shared).
 *   A  006BE7E0..006BE8B0  prologue (frame 0x24A0, save $s0-$s7/$fp/$ra, $f20-$f23), mp_menu_init call 006BE830,
 *                          this+0x60/0x2A4/0x2AC/0x2B0/0x2B4/0x2C0 stores -> C: from "func_L39_00688388(this)" to the six
 *                          stores; status: close; retail keeps 0x706EC8FF in $s0 AND $fp (a CSE copy) here, 1.0f in $f20.
 *   B  006BE8B0..006BEAC4  items 0..6 (label x3 of the empty label, label x3 with text ids 0xFD1/0xFF9/0x1666,
 *                          one Choice 0x25 at x .704)         -> C: label_init x6 + choice_init; status: near.
 *   C  006BEAC4..006BECA4  items 7..12 (grid header row, y 0.46488887): texts 0x1332, 0x1607 (x = (7C + 80) * .5, the
 *                          cse-shared columns $f22/$f23), value item 9, texts 0x1631..0x1633 -> status: near, but this
 *                          is where cse first copies 0x706EC8FF/1.0f and the $f22/$f23 column loads start.
 *   D  006BECA4..006C0B54  items 13..92: the grid, eight rows of ten (006BECA4 .. 006C0A78):
 *   row 1: items 13..22, first mp_menu_item_init jal 006BECA4, last 006BEFFC
 *   row 2: items 23..32, first mp_menu_item_init jal 006BF05C, last 006BF3B4
 *   row 3: items 33..42, first mp_menu_item_init jal 006BF414, last 006BF76C
 *   row 4: items 43..52, first mp_menu_item_init jal 006BF7CC, last 006BFB24
 *   row 5: items 53..62, first mp_menu_item_init jal 006BFB84, last 006BFEDC
 *   row 6: items 63..72, first mp_menu_item_init jal 006BFF40, last 006C02C4
 *   row 7: items 73..82, first mp_menu_item_init jal 006C0328, last 006C06A4
 *   row 8: items 83..92, first mp_menu_item_init jal 006C0708, last 006C0A78
 *                          per row: label (x 78), values (7C 80 84 88 ids 0xED26), value (8C, 0xED3D),
 *                          value (90, 0.021 x 0.028, 0xED3D), label (94), value (98, 0xED3D), value (90, 0xED3D).
 *                          status: this is ~95% of the diff. Each row is the same 10 constructor calls with the same
 *                          arguments; what differs from retail is only register choice (constants kept in $s0/$s3/$fp
 *                          vs spilled to 0x23B4 and 0x2428) and sched1 hoisting of the later page.items address
 *                          computations into these rows (see k9/a1 notes below). Fixing ONE row's register picks and
 *                          the rows after the cse flush (row 3 on, item ~54) is the leverage point.
 *   E  006C0B54..006C0BA0  items 93, 94 (two value widgets, id 0xED2B, x D_L39_0024959C, y .46488887) -> value_init x2.
 *   F  006C0BA0..006C0EB8  Desc: item_base(&desc, 0, 1,1,1,1), f48 = 0x2E, count/x/y/w/h stores, then the 95 pointer
 *                          stores page.items[k] (&i0..&i12, &i93, &i94, then the grid column by column, eight rows each:
 *                          x78 labels, the 7C, 80, 84, 88 and 8C columns, the second 90 widget (i22..), the small 90
 *                          (i19..), the 94 labels, the 98 widgets),
 *                          count = 0x5F  -> C: the long page.items[...] block. Retail computes these addresses early
 *                          (hoisted into part D by sched1), here they are mostly placed late; the 28 spill slots retail
 *                          has come from them.
 *   G  006C0EB8..006C0F00  func_L39_00689670(this, &desc), return this, epilogue.
 *
 * COUNTERPARTS: rac4 func_L00_0073A8D8 (src/pal/overlays/l00_multiplayer_menu/L00_0073A8D8.c, xgame 0.285 by CFG,
 * frame/consts differ): the same screen-class constructor pattern in rac4's own menu (inline item_init / text_init /
 * float_init helpers, Desc with items[96] and a pointer table, same mp_menu_build_items-style call), and its ItemFloat
 * (type 3, f4C = f54 = 1.0f, f50 = 0, magic 0x70B6AB9E at +0x58) is this file's Value item (type 12, 0x706EC8FF at
 * +0x5C): it confirms the inline-helper source shape. rac4 matched this with a nested-block layout for its
 * locals; ours has one frame of 95 locals (retail offsets 0x50 apart match). In rac3: L39_0069F650.c (same helpers at
 * 8 buttons + 8 values) and L39_006BE580.c's sibling constructors. rac2 has no level-39 equivalent (its menu code
 * is the C struct-table style, 0034F068-menu-g8.c); no matched twin gives the exact register/spill answer.
 *
 * ROUTE FOR THE OPUS AGENT: structure and calls are done. Work part D row by row on a REDUCED snippet (e.g. 12 items +
 * the page tail at the same pointer shapes) to find what makes cse/local-alloc spill the first 0x706EC8FF pseudo
 * (0x23B4) and give $s0 short call-crossing constants, then scale up. See the k9/a1 findings below.
 */
/* k9 a1 (2026-12-10): no gain; findings for the next try.
 * - Retail builds the page through an inline helper with a pointer (`sw $v0, 0x48($s0)`, `swc1 $f21, 0x44($s0)`
 *   with $s0 = &page kept across the call, zero stores $sp-direct), like the items. A page_init(Page *p) helper
 *   reproduces that addressing, but the whole function scores worse (2416 positional, 1758 unaligned vs 2385 /
 *   1574 here), because the tail schedule moves; kept out of this draft.
 * - Compiling as C++ (`-x c++ -fno-exceptions`, items as classes with inline constructors, func as the g++
 *   constructor) gives exactly the same code as the C helpers.
 * - Mechanism of the spilled 0x706EC8FF pseudo (cse1 creates it at item 10, cse2 merges the second one into it
 *   up to item 62): here local-alloc gives it $s3 (pseudo 209 in -dl). The page.items address pseudos of the
 *   tail are ready at cycle 0 in the one big sched1 block and get hoisted into free issue slots of early items,
 *   so they live across many calls (26 spill slots here, 28 + A + B in retail) and compete for $s0-$s7/$fp.
 *   Which of them sched1 hoists, and where, decides whether A keeps a register. Retail's cse2 flush lands one
 *   item earlier than here (A last used at item 61, not 62; B from item 92, not 93).
 */
/* w6a (2026-12-02): best.c = the wave 13c draft with (1) D_L39_0024957C / D_L39_00249580 as `extern const f32`
 * read directly (no x1/x2 locals): cse keeps the const loads of item 8's (a + b) * 0.5f in $f22/$f23 for rows
 * 14..54 and drops them at cse's 1000-insn flush, so rows 64/74/84 load from memory again, as retail does
 * (retail: 6 uses each of $f22/$f23, rows 64+ reload; the locals gave 9 uses); (2) the slot stores in the order
 * f5C, f48, f58, f50, f54, f4C (best of a scripted search over all 720 orders of the six stores).
 * Counts: tools/check.py under the file's line 2218 (old draft 2223); under "... @ps2as" 2385 positional (old 2318,
 * position counts shift with length), 2467 vs 2505 insns, 1574 rows outside a difflib alignment (old 1940).
 * Left: (a) retail spills the first 0x706EC8FF pseudo (0x23B4, ~42 reloads; that is most of the missing
 * instructions) and gives $s0 short call-crossing constants (1 for item 4, 0xC for items 17,19,27,29,...);
 * here that pseudo gets $s3; (b) retail holds 1.0f in two regs ($f20, $f21), here cse2 copies the x columns
 * into $f24/$f25 (or 1.0f into $f24 with other store orders). Both follow the cse1/cse2 flush points:
 * here cse1 flushes after call #57 (item 47) and #103, cse2 after #72 (item 62); retail's evidence fits
 * a cse1 flush between item 54 and 64. Tried (no gain): all D_L39_002495xx const (2468 diff, more cse copies);
 * a shared typed_ helper with a type param; label as `char[4]` (one fewer insn per item, cse1 flush moves
 * to #61) with chained `p->f54 = p->f4C = 1.0f` (#62); `const` inline params (no change); columns as an
 * array indexed inside slot_init (2534 insns, too many).
 */
/* func_L39_006BE7E0 (level 39 multiplayer page, 95 items): wave 13c c42 near under the line
 * w7c (2026-11-30): swapping the two -1 stores (0x2AC before 0x2B0) does not change their scheduled order (retail stores 0x2B0 first); here 1.0f is copied into a fifth saved float ($f24 = $f20 at entry), retail saves only $f20-$f23.
 * "-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as" (the neighbours L39_006BE260.c / L39_006C0F38.c):
 * tools/check.py --flags "@ps2as" level 39: 2318 diff by position, 2459 vs 2505 instructions, 1940 rows
 * outside a difflib alignment (k8's draft: 2448 / 2094 aligned with -mno-split-addresses @ps2as, 2453 / 2329 with
 * split addresses, 2219 by position under the file's own line with 1946 instructions).
 * The line is the split-address one, not k8's -mno-split-addresses: retail builds D_L39_0047E998's address with
 * a lui $v0 and an addiu two instructions later (gcc's split form; -mno-split-addresses gives the adjacent la
 * pair), and its `lui $at; lwc1 %lo` loads of D_L39_002495xx are Ps2EeAs macro loads of small-data scalars
 * (declared here as f32 scalars without .extern hints). All four other C functions of L39_006BE580.c MATCH
 * under this line, so the whole file can take it.
 * Changed against k8's draft: the D_L39_002495xx floats as scalars, and the two slot columns D_L39_0024957C /
 * D_L39_00249580 as locals x1/x2 assigned inside item 8's (x1 + x2) * 0.5f (retail keeps them in $f22/$f23
 * across the calls; the frame is now retail's 0x24A0 with $f20-$f23 saved).
 * Still differs: register allocation and sched1 placement of the shared constants (0x706EC8FF in three pseudos,
 * 1.0f in two, see k8's notes below), 46 instructions short.
 */
#include "common.h"

/* func_L39_006BE7E0: near miss (k8, 2026-11-26), from the functional C. Same length as retail (2505 words) but
   2455 word differences, under `-O2 -G8 -fopt-stack -mno-check-zero-division -mno-split-addresses @ps2as`
   (the file's line has neither): retail's float constants are lui/ori/mtc1 (SN's assembler expanding li.s) and its
   D_L39_002495xx loads are `lui $at; lwc1 %lo` (no split addresses), so the file needs that line.
   Found: every item is its own local in creation order (retail's stack offsets 0, 0x50, 0xA0, ... match); the
   empty label D_L39_00249550 is $gp-relative (size hint); all 96 constructor calls have the right args in order.
   Left: register allocation and sched1 placement of the shared constants. Retail holds 0x706EC8FF in three
   pseudos ($s0 spilled to 0x23B4, $a2 spilled to 0x2428, $fp), 1.0f in two ($f20, then $f21 from item 63 on),
   and keeps D_L39_0024957C / D_L39_00249580 in $f22/$f23 across calls (so the source had locals for those two
   columns; frame 0x24A0 with $f20-$f23 saved). Copies of the same constant point at cse.c's hash-table flush
   every 1000 insns, so the exact RTL count of the source matters. Locals x1/x2 for the two columns, assigned at
   the first use (inside the (x1 + x2) * 0.5f) gave the f22/f23 shape but a 0x24B0 frame.
   Tried: constructors returning the item pointer (sibling func_L39_0068CDA8's shape): worse (2832). */
/* localdecomp:start func_L39_006BE7E0 */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char label[0x34];
    /* 0x38 */ f32 x;
    /* 0x3C */ f32 y;
    /* 0x40 */ f32 w;
    /* 0x44 */ f32 h;
} Base_006BE7E0;

typedef struct {
    Base_006BE7E0 b;
    u8 pad48[8];
} Label_006BE7E0;

typedef struct {
    Base_006BE7E0 b;
    u8 f48;
    u8 pad49[3];
    s32 f4C;
} Choice_006BE7E0;

typedef struct {
    Base_006BE7E0 b;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} Value_006BE7E0;

typedef struct {
    Base_006BE7E0 b;
    s32 f48;
    s32 count;
    Base_006BE7E0 *items[0x60];
} Desc_006BE7E0;

extern u8 D_L39_0047E998[];
__asm__(".extern D_L39_00249550, 4");
extern char D_L39_00249550[];
extern f32 D_L39_00249578;
extern const f32 D_L39_0024957C;
extern const f32 D_L39_00249580;
extern f32 D_L39_00249584;
extern f32 D_L39_00249588;
extern f32 D_L39_0024958C;
extern f32 D_L39_00249590;
extern f32 D_L39_00249594;
extern f32 D_L39_00249598;
extern f32 D_L39_0024959C;
extern f32 D_L39_002495A0;
extern f32 D_L39_002495AC;
extern f32 D_L39_002495B8;
extern f32 D_L39_002495BC;
extern f32 D_L39_002495C0;
extern void *func_L39_00688388(void *);
extern s32 func_0059A970(s32);
extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);

static __inline__ void item_base_006BE7E0(Base_006BE7E0 *b, s32 label, f32 x, f32 y, f32 w, f32 h)
{
    b->type = 0;
    func_L39_0068CD28((u8 *)b, label, x, y, w, h);
}
static __inline__ void label_init(Label_006BE7E0 *p, s32 label, f32 x, f32 y, f32 w, f32 h)
{
    item_base_006BE7E0(&p->b, label, x, y, w, h);
    p->b.type = 1;
}
static __inline__ void choice_init(Choice_006BE7E0 *p, s32 label, f32 x, f32 y, f32 w, f32 h, s32 v)
{
    item_base_006BE7E0(&p->b, label, x, y, w, h);
    p->b.type = 4;
    p->f4C = v;
    p->f48 = 0;
}
static __inline__ void value_init(Value_006BE7E0 *p, s32 label, f32 x, f32 y, f32 w, f32 h, s32 id)
{
    item_base_006BE7E0(&p->b, label, x, y, w, h);
    p->b.type = 12;
    p->f5C = 0x706EC8FF;
    p->f48 = 0;
    p->f58 = id;
    p->f50 = 0;
    p->f54 = 1.0f;
    p->f4C = 1.0f;
}
void *func_L39_006BE7E0(u8 *this)
{
    Label_006BE7E0 i0;
    Label_006BE7E0 i1;
    Label_006BE7E0 i2;
    Label_006BE7E0 i3;
    Label_006BE7E0 i4;
    Label_006BE7E0 i5;
    Choice_006BE7E0 i6;
    Label_006BE7E0 i7;
    Label_006BE7E0 i8;
    Value_006BE7E0 i9;
    Label_006BE7E0 i10;
    Label_006BE7E0 i11;
    Label_006BE7E0 i12;
    Label_006BE7E0 i13;
    Value_006BE7E0 i14;
    Value_006BE7E0 i15;
    Value_006BE7E0 i16;
    Value_006BE7E0 i17;
    Value_006BE7E0 i18;
    Value_006BE7E0 i19;
    Label_006BE7E0 i20;
    Value_006BE7E0 i21;
    Value_006BE7E0 i22;
    Label_006BE7E0 i23;
    Value_006BE7E0 i24;
    Value_006BE7E0 i25;
    Value_006BE7E0 i26;
    Value_006BE7E0 i27;
    Value_006BE7E0 i28;
    Value_006BE7E0 i29;
    Label_006BE7E0 i30;
    Value_006BE7E0 i31;
    Value_006BE7E0 i32;
    Label_006BE7E0 i33;
    Value_006BE7E0 i34;
    Value_006BE7E0 i35;
    Value_006BE7E0 i36;
    Value_006BE7E0 i37;
    Value_006BE7E0 i38;
    Value_006BE7E0 i39;
    Label_006BE7E0 i40;
    Value_006BE7E0 i41;
    Value_006BE7E0 i42;
    Label_006BE7E0 i43;
    Value_006BE7E0 i44;
    Value_006BE7E0 i45;
    Value_006BE7E0 i46;
    Value_006BE7E0 i47;
    Value_006BE7E0 i48;
    Value_006BE7E0 i49;
    Label_006BE7E0 i50;
    Value_006BE7E0 i51;
    Value_006BE7E0 i52;
    Label_006BE7E0 i53;
    Value_006BE7E0 i54;
    Value_006BE7E0 i55;
    Value_006BE7E0 i56;
    Value_006BE7E0 i57;
    Value_006BE7E0 i58;
    Value_006BE7E0 i59;
    Label_006BE7E0 i60;
    Value_006BE7E0 i61;
    Value_006BE7E0 i62;
    Label_006BE7E0 i63;
    Value_006BE7E0 i64;
    Value_006BE7E0 i65;
    Value_006BE7E0 i66;
    Value_006BE7E0 i67;
    Value_006BE7E0 i68;
    Value_006BE7E0 i69;
    Label_006BE7E0 i70;
    Value_006BE7E0 i71;
    Value_006BE7E0 i72;
    Label_006BE7E0 i73;
    Value_006BE7E0 i74;
    Value_006BE7E0 i75;
    Value_006BE7E0 i76;
    Value_006BE7E0 i77;
    Value_006BE7E0 i78;
    Value_006BE7E0 i79;
    Label_006BE7E0 i80;
    Value_006BE7E0 i81;
    Value_006BE7E0 i82;
    Label_006BE7E0 i83;
    Value_006BE7E0 i84;
    Value_006BE7E0 i85;
    Value_006BE7E0 i86;
    Value_006BE7E0 i87;
    Value_006BE7E0 i88;
    Value_006BE7E0 i89;
    Label_006BE7E0 i90;
    Value_006BE7E0 i91;
    Value_006BE7E0 i92;
    Value_006BE7E0 i93;
    Value_006BE7E0 i94;
    Desc_006BE7E0 page;

    func_L39_00688388(this);
    *(u8 **)(this + 0x60) = D_L39_0047E998;
    *(u8 *)(this + 0x2B4) = 0;
    *(u8 *)(this + 0x2C0) = 0;
    *(u8 **)(this + 0x2A4) = this + 0x304;
    *(s32 *)(this + 0x2B0) = -1;
    *(s32 *)(this + 0x2AC) = -1;

    label_init(&i0, (s32)D_L39_00249550, 0.5f, 0.163f, 0.825f, 0.05f);
    label_init(&i1, (s32)D_L39_00249550, 0.287f, 0.227f, 0.38f, 0.38f);
    label_init(&i2, (s32)D_L39_00249550, 0.287f, 0.269f, 0.38f, 0.38f);
    label_init(&i3, func_0059A970(0xFD1), 0.287f, 0.34149998f, 0.38f, 0.05f);
    label_init(&i4, func_0059A970(0xFF9), 0.287f, 0.3905f, 0.38f, 0.05f);
    label_init(&i5, func_0059A970(0x1666), 0.287f, 0.3905f, 0.38f, 0.05f);
    choice_init(&i6, (s32)D_L39_00249550, 0.704f, 0.31f, 0.39999998f, 0.21000001f, 0x25);
    label_init(&i7, func_0059A970(0x1332), D_L39_00249578, 0.46488887f, D_L39_002495A0, 0.05f);
    label_init(&i8, func_0059A970(0x1607), ((D_L39_0024957C + D_L39_00249580) * 0.5f), 0.46488887f, D_L39_002495C0, 0.05f);
    value_init(&i9, (s32)D_L39_00249550, D_L39_0024958C, 0.46488887f, 0.03f, 0.04f, 0xED3F);
    label_init(&i10, func_0059A970(0x1631), D_L39_00249590, 0.46488887f, D_L39_002495B8, 0.05f);
    label_init(&i11, func_0059A970(0x1632), D_L39_00249594, 0.46488887f, D_L39_002495BC, 0.05f);
    label_init(&i12, func_0059A970(0x1633), D_L39_00249598, 0.46488887f, D_L39_002495C0, 0.05f);
    label_init(&i13, (s32)D_L39_00249550, D_L39_00249578, 0.51066667f, D_L39_002495A0, 0.05f);
    value_init(&i14, (s32)D_L39_00249550, D_L39_0024957C, 0.51066667f, 0.03f, 0.04f, 0xED26);
    value_init(&i15, (s32)D_L39_00249550, D_L39_00249580, 0.51066667f, 0.03f, 0.04f, 0xED26);
    value_init(&i16, (s32)D_L39_00249550, D_L39_00249584, 0.51066667f, 0.03f, 0.04f, 0xED26);
    value_init(&i17, (s32)D_L39_00249550, D_L39_00249588, 0.51066667f, 0.03f, 0.04f, 0xED26);
    value_init(&i18, (s32)D_L39_00249550, D_L39_0024958C, 0.51066667f, 0.03f, 0.04f, 0xED3D);
    value_init(&i19, (s32)D_L39_00249550, D_L39_00249590, 0.51066667f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i20, (s32)D_L39_00249550, D_L39_00249594, 0.51066667f, D_L39_002495AC, 0.05f);
    value_init(&i21, (s32)D_L39_00249550, D_L39_00249598, 0.51066667f, 0.03f, 0.04f, 0xED3D);
    value_init(&i22, (s32)D_L39_00249550, D_L39_00249590, 0.51066667f, 0.03f, 0.04f, 0xED3D);
    label_init(&i23, (s32)D_L39_00249550, D_L39_00249578, 0.55644447f, D_L39_002495A0, 0.05f);
    value_init(&i24, (s32)D_L39_00249550, D_L39_0024957C, 0.55644447f, 0.03f, 0.04f, 0xED26);
    value_init(&i25, (s32)D_L39_00249550, D_L39_00249580, 0.55644447f, 0.03f, 0.04f, 0xED26);
    value_init(&i26, (s32)D_L39_00249550, D_L39_00249584, 0.55644447f, 0.03f, 0.04f, 0xED26);
    value_init(&i27, (s32)D_L39_00249550, D_L39_00249588, 0.55644447f, 0.03f, 0.04f, 0xED26);
    value_init(&i28, (s32)D_L39_00249550, D_L39_0024958C, 0.55644447f, 0.03f, 0.04f, 0xED3D);
    value_init(&i29, (s32)D_L39_00249550, D_L39_00249590, 0.55644447f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i30, (s32)D_L39_00249550, D_L39_00249594, 0.55644447f, D_L39_002495AC, 0.05f);
    value_init(&i31, (s32)D_L39_00249550, D_L39_00249598, 0.55644447f, 0.03f, 0.04f, 0xED3D);
    value_init(&i32, (s32)D_L39_00249550, D_L39_00249590, 0.55644447f, 0.03f, 0.04f, 0xED3D);
    label_init(&i33, (s32)D_L39_00249550, D_L39_00249578, 0.6022222f, D_L39_002495A0, 0.05f);
    value_init(&i34, (s32)D_L39_00249550, D_L39_0024957C, 0.6022222f, 0.03f, 0.04f, 0xED26);
    value_init(&i35, (s32)D_L39_00249550, D_L39_00249580, 0.6022222f, 0.03f, 0.04f, 0xED26);
    value_init(&i36, (s32)D_L39_00249550, D_L39_00249584, 0.6022222f, 0.03f, 0.04f, 0xED26);
    value_init(&i37, (s32)D_L39_00249550, D_L39_00249588, 0.6022222f, 0.03f, 0.04f, 0xED26);
    value_init(&i38, (s32)D_L39_00249550, D_L39_0024958C, 0.6022222f, 0.03f, 0.04f, 0xED3D);
    value_init(&i39, (s32)D_L39_00249550, D_L39_00249590, 0.6022222f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i40, (s32)D_L39_00249550, D_L39_00249594, 0.6022222f, D_L39_002495AC, 0.05f);
    value_init(&i41, (s32)D_L39_00249550, D_L39_00249598, 0.6022222f, 0.03f, 0.04f, 0xED3D);
    value_init(&i42, (s32)D_L39_00249550, D_L39_00249590, 0.6022222f, 0.03f, 0.04f, 0xED3D);
    label_init(&i43, (s32)D_L39_00249550, D_L39_00249578, 0.648f, D_L39_002495A0, 0.05f);
    value_init(&i44, (s32)D_L39_00249550, D_L39_0024957C, 0.648f, 0.03f, 0.04f, 0xED26);
    value_init(&i45, (s32)D_L39_00249550, D_L39_00249580, 0.648f, 0.03f, 0.04f, 0xED26);
    value_init(&i46, (s32)D_L39_00249550, D_L39_00249584, 0.648f, 0.03f, 0.04f, 0xED26);
    value_init(&i47, (s32)D_L39_00249550, D_L39_00249588, 0.648f, 0.03f, 0.04f, 0xED26);
    value_init(&i48, (s32)D_L39_00249550, D_L39_0024958C, 0.648f, 0.03f, 0.04f, 0xED3D);
    value_init(&i49, (s32)D_L39_00249550, D_L39_00249590, 0.648f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i50, (s32)D_L39_00249550, D_L39_00249594, 0.648f, D_L39_002495AC, 0.05f);
    value_init(&i51, (s32)D_L39_00249550, D_L39_00249598, 0.648f, 0.03f, 0.04f, 0xED3D);
    value_init(&i52, (s32)D_L39_00249550, D_L39_00249590, 0.648f, 0.03f, 0.04f, 0xED3D);
    label_init(&i53, (s32)D_L39_00249550, D_L39_00249578, 0.6937778f, D_L39_002495A0, 0.05f);
    value_init(&i54, (s32)D_L39_00249550, D_L39_0024957C, 0.6937778f, 0.03f, 0.04f, 0xED26);
    value_init(&i55, (s32)D_L39_00249550, D_L39_00249580, 0.6937778f, 0.03f, 0.04f, 0xED26);
    value_init(&i56, (s32)D_L39_00249550, D_L39_00249584, 0.6937778f, 0.03f, 0.04f, 0xED26);
    value_init(&i57, (s32)D_L39_00249550, D_L39_00249588, 0.6937778f, 0.03f, 0.04f, 0xED26);
    value_init(&i58, (s32)D_L39_00249550, D_L39_0024958C, 0.6937778f, 0.03f, 0.04f, 0xED3D);
    value_init(&i59, (s32)D_L39_00249550, D_L39_00249590, 0.6937778f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i60, (s32)D_L39_00249550, D_L39_00249594, 0.6937778f, D_L39_002495AC, 0.05f);
    value_init(&i61, (s32)D_L39_00249550, D_L39_00249598, 0.6937778f, 0.03f, 0.04f, 0xED3D);
    value_init(&i62, (s32)D_L39_00249550, D_L39_00249590, 0.6937778f, 0.03f, 0.04f, 0xED3D);
    label_init(&i63, (s32)D_L39_00249550, D_L39_00249578, 0.73955554f, D_L39_002495A0, 0.05f);
    value_init(&i64, (s32)D_L39_00249550, D_L39_0024957C, 0.73955554f, 0.03f, 0.04f, 0xED26);
    value_init(&i65, (s32)D_L39_00249550, D_L39_00249580, 0.73955554f, 0.03f, 0.04f, 0xED26);
    value_init(&i66, (s32)D_L39_00249550, D_L39_00249584, 0.73955554f, 0.03f, 0.04f, 0xED26);
    value_init(&i67, (s32)D_L39_00249550, D_L39_00249588, 0.73955554f, 0.03f, 0.04f, 0xED26);
    value_init(&i68, (s32)D_L39_00249550, D_L39_0024958C, 0.73955554f, 0.03f, 0.04f, 0xED3D);
    value_init(&i69, (s32)D_L39_00249550, D_L39_00249590, 0.73955554f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i70, (s32)D_L39_00249550, D_L39_00249594, 0.73955554f, D_L39_002495AC, 0.05f);
    value_init(&i71, (s32)D_L39_00249550, D_L39_00249598, 0.73955554f, 0.03f, 0.04f, 0xED3D);
    value_init(&i72, (s32)D_L39_00249550, D_L39_00249590, 0.73955554f, 0.03f, 0.04f, 0xED3D);
    label_init(&i73, (s32)D_L39_00249550, D_L39_00249578, 0.78533334f, D_L39_002495A0, 0.05f);
    value_init(&i74, (s32)D_L39_00249550, D_L39_0024957C, 0.78533334f, 0.03f, 0.04f, 0xED26);
    value_init(&i75, (s32)D_L39_00249550, D_L39_00249580, 0.78533334f, 0.03f, 0.04f, 0xED26);
    value_init(&i76, (s32)D_L39_00249550, D_L39_00249584, 0.78533334f, 0.03f, 0.04f, 0xED26);
    value_init(&i77, (s32)D_L39_00249550, D_L39_00249588, 0.78533334f, 0.03f, 0.04f, 0xED26);
    value_init(&i78, (s32)D_L39_00249550, D_L39_0024958C, 0.78533334f, 0.03f, 0.04f, 0xED3D);
    value_init(&i79, (s32)D_L39_00249550, D_L39_00249590, 0.78533334f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i80, (s32)D_L39_00249550, D_L39_00249594, 0.78533334f, D_L39_002495AC, 0.05f);
    value_init(&i81, (s32)D_L39_00249550, D_L39_00249598, 0.78533334f, 0.03f, 0.04f, 0xED3D);
    value_init(&i82, (s32)D_L39_00249550, D_L39_00249590, 0.78533334f, 0.03f, 0.04f, 0xED3D);
    label_init(&i83, (s32)D_L39_00249550, D_L39_00249578, 0.83111113f, D_L39_002495A0, 0.05f);
    value_init(&i84, (s32)D_L39_00249550, D_L39_0024957C, 0.83111113f, 0.03f, 0.04f, 0xED26);
    value_init(&i85, (s32)D_L39_00249550, D_L39_00249580, 0.83111113f, 0.03f, 0.04f, 0xED26);
    value_init(&i86, (s32)D_L39_00249550, D_L39_00249584, 0.83111113f, 0.03f, 0.04f, 0xED26);
    value_init(&i87, (s32)D_L39_00249550, D_L39_00249588, 0.83111113f, 0.03f, 0.04f, 0xED26);
    value_init(&i88, (s32)D_L39_00249550, D_L39_0024958C, 0.83111113f, 0.03f, 0.04f, 0xED3D);
    value_init(&i89, (s32)D_L39_00249550, D_L39_00249590, 0.83111113f, 0.021f, 0.027999999f, 0xED3D);
    label_init(&i90, (s32)D_L39_00249550, D_L39_00249594, 0.83111113f, D_L39_002495AC, 0.05f);
    value_init(&i91, (s32)D_L39_00249550, D_L39_00249598, 0.83111113f, 0.03f, 0.04f, 0xED3D);
    value_init(&i92, (s32)D_L39_00249550, D_L39_00249590, 0.83111113f, 0.03f, 0.04f, 0xED3D);
    value_init(&i93, (s32)D_L39_00249550, D_L39_0024959C, 0.46488887f, 0.03f, 0.04f, 0xED2B);
    value_init(&i94, (s32)D_L39_00249550, D_L39_0024959C, 0.46488887f, 0.03f, 0.04f, 0xED2B);
    item_base_006BE7E0(&page.b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page.f48 = 0x2E;
    page.count = 0;
    page.b.x = 0;
    page.b.y = 0;
    page.b.w = 1.0f;
    page.b.h = 1.0f;
    page.items[0] = &i0;
    page.items[1] = &i1;
    page.items[2] = &i2;
    page.items[3] = &i3;
    page.items[4] = &i4;
    page.items[5] = &i5;
    page.items[6] = &i6;
    page.items[7] = &i7;
    page.items[8] = &i8;
    page.items[9] = &i9;
    page.items[10] = &i10;
    page.items[11] = &i11;
    page.items[12] = &i12;
    page.items[13] = &i93;
    page.items[14] = &i94;
    page.items[15] = &i13;
    page.items[16] = &i23;
    page.items[17] = &i33;
    page.items[18] = &i43;
    page.items[19] = &i53;
    page.items[20] = &i63;
    page.items[21] = &i73;
    page.items[22] = &i83;
    page.items[23] = &i14;
    page.items[24] = &i24;
    page.items[25] = &i34;
    page.items[26] = &i44;
    page.items[27] = &i54;
    page.items[28] = &i64;
    page.items[29] = &i74;
    page.items[30] = &i84;
    page.items[31] = &i15;
    page.items[32] = &i25;
    page.items[33] = &i35;
    page.items[34] = &i45;
    page.items[35] = &i55;
    page.items[36] = &i65;
    page.items[37] = &i75;
    page.items[38] = &i85;
    page.items[39] = &i16;
    page.items[40] = &i26;
    page.items[41] = &i36;
    page.items[42] = &i46;
    page.items[43] = &i56;
    page.items[44] = &i66;
    page.items[45] = &i76;
    page.items[46] = &i86;
    page.items[47] = &i17;
    page.items[48] = &i27;
    page.items[49] = &i37;
    page.items[50] = &i47;
    page.items[51] = &i57;
    page.items[52] = &i67;
    page.items[53] = &i77;
    page.items[54] = &i87;
    page.items[55] = &i18;
    page.items[56] = &i28;
    page.items[57] = &i38;
    page.items[58] = &i48;
    page.items[59] = &i58;
    page.items[60] = &i68;
    page.items[61] = &i78;
    page.items[62] = &i88;
    page.items[63] = &i22;
    page.items[64] = &i32;
    page.items[65] = &i42;
    page.items[66] = &i52;
    page.items[67] = &i62;
    page.items[68] = &i72;
    page.items[69] = &i82;
    page.items[70] = &i92;
    page.items[71] = &i19;
    page.items[72] = &i29;
    page.items[73] = &i39;
    page.items[74] = &i49;
    page.items[75] = &i59;
    page.items[76] = &i69;
    page.items[77] = &i79;
    page.items[78] = &i89;
    page.items[79] = &i20;
    page.items[80] = &i30;
    page.items[81] = &i40;
    page.items[82] = &i50;
    page.items[83] = &i60;
    page.items[84] = &i70;
    page.items[85] = &i80;
    page.items[86] = &i90;
    page.items[87] = &i21;
    page.items[88] = &i31;
    page.items[89] = &i41;
    page.items[90] = &i51;
    page.items[91] = &i61;
    page.items[92] = &i71;
    page.items[93] = &i81;
    page.items[94] = &i91;
    page.count = 0x5F;
    func_L39_00689670(this, &page);
    return this;
}
/* localdecomp:end func_L39_006BE7E0 */
