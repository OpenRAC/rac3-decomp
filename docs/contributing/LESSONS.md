# Matching lessons

The rules agents keep rediscovering, in one place. Read this once before the first function.
It does not replace [AGENTS.md](../../AGENTS.md) (the rules), [Matching patterns](../wiki/Matching-Patterns.md)
(the long catalogue, by level and date) or [docs/build/](../build/) (how the build works); it
is the short list of causes that closed real matches, ordered by what you see in the diff.

Maintenance: when a function closes (or stays open) for a reason that is not here, add one row to
the right table with the function and file. Keep entries to a line or two and link, don't copy.
The evidence for an entry lives in the commit message or in the draft's header under
`nonmatching/`.

## Before you write any C

1. **Look for a twin first.** Most matches in the last rounds were ports, not rewrites.
   - Another level's copy, or the frontbin/boot_elf copy, already matched: `tools/sister_twins.py`,
     `tools/twin_mask.py`, `tools/port_verify.py`.
   - The same engine routine in rac2 or rac4 (moby motion, gravity, explosions, particles, level
     setup, beams): read their matched C, find the counterpart by structure and call pattern, port
     it with rac3's constants and prototypes ([sister-twins.md](sister-twins.md)). Example:
     `func_L19_00302998` is rac2's `func_L01_00390A50`.
   - NTSC-U's C for the same function ([versions.md](../build/versions.md),
     `tools/port_from_us.py`). PAL has its own constants: the x1.2 rounding makes `0.060000002f`,
     not `0.06f`. This took `func_L01_0039FEB0` from 104 aligned diffs to 0.
   - The other way, a PAL C ported to its NTSC-U counterpart (`src/us/levels/`): drop PAL's
     `(n * 5 + 2) / 6` frame scaling and its language test `if (D_001A5810[0xB7] == 3)` (keep the
     default branch), and leave folded products such as `0.02f * 210000.0f` as they are. 19
     counterparts went in this way in round c10 (`func_L01_0034FC70`, `func_L01_004C5E38`, ...).
     Its names are NTSC-U addresses, and one can be spelled like PAL's name of another variable
     or function. The full build gives a name one value, so the later function stays assembly:
     `config/us/built.tsv` drops it to 0 levels with `X is 0x... here, 0x... for Y`. Give such
     data a caller alias (`D_L01_001DD3D8_00348A38`), such a callee `func_U_LNN_XXXXXXXX`, and
     name each `D_XXXXXXXX_sda` from the offset NTSC-U's bytes use: `func_L39_0067AC48` reads
     every slot 0x20 below PAL's.
     The 60 Hz constants are the PAL ones rescaled: rates x5/6, second-order rates (accelerations,
     drag steps) x25/36, frame counts x6/5, per-frame factors to the 5/6 power (0.952 -> 0.96).
     A few are not proportional (`func_L23_00309748` keeps 40% of the glow a frame, PAL 28%). To
     find them, compile the PAL C at the NTSC-U place and line the `lui`/`ori`/`addiu`/`slti`
     immediates up against retail's: everything else is the same.
2. **Start from the draft.** `nonmatching/levels/<func>.c` and `nonmatching/functional/` are the
   brief: the header lists what was tried, so do not repeat it.
3. **Check the real flags.** A diff that starts in the prologue, or has constants in the wrong
   place everywhere, is usually the file's flag line, not the C (see "Flags and file cuts").
4. **Verify the right way.** `tools/check.py` at every place of the function in
   `config/levels/functions.tsv` (all in parallel), plus the file's other C functions whenever you
   change a flag line or a shared declaration. Snippet mode drops the file's earlier `.extern`
   size hints: repeat each hint a block needs inside the block. A match that passes alone can
   still fail the full build (see "Declarations that break the file").
5. **Is it C at all?** Retail code with no prologue, `$at` as a working register, trapping
   `addi`, direct GIF/VIF DMA writes: hand-written, see "Hand-written assembly".

## Symptoms in the diff

### Calls, arguments, return values

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| Argument loads in the wrong order before a `jal`; `$a0`/`$a1` swapped | The expand order of the arguments is the load order, and both schedulers keep it when instructions tie. A prototype with the wrong parameter order is wrong. | Use the parameter order the matched callers use. When two orders are EABI-equivalent, only one matches: try them all (35 orders for one function). | `func_L19_00332948` (`func_L01_00451FE0` takes the order level 28's matched callers use); `func_L01_00448890` and `func_L01_0046B458` (zero int argument after the floats) |
| `cvt.d.s`, a float in the wrong register, wrong arguments | No prototype: `float` is promoted to `double` | Declare the callee with its float parameters (`extern f32 f(f32, f32);`), or cast the call | Matching-Patterns, "Floats" |
| Result moved into the wrong register, an extra `move`, a result that retail ignores is kept | Wrong return type. `void` vs `int` vs `u8 *` changes whether the value is live and how it is allocated | Declare the real return type. A callee used as `s32` in one function and `void` in the file: call it through a per-function alias with the other type | `func_L05_0035B3F0` (`func_0038CB00`, `func_0038CAD0` called through `_0035B3F0` aliases); `func_L01_00455550` (float functions were implicitly `int`) |
| Argument moves fill the wrong branch delay slot | The moves keep their expand order through both schedulers | Usually a prototype or the argument order, not a barrier. If five wordings give the same bytes, park it | `func_L05_00359C78` (19 left) |
| A result gets passed on through an extra temporary | Random-call results should go straight into the next call's arguments | Pass the call as the argument | `func_L01_0039FEB0` |

[return-types.md](../build/return-types.md) says how return types are set in the shared headers.

### Globals: `$gp` against `lui`/`addiu`

`-G8` makes gcc address any object of 8 bytes or less through `$gp` and anything bigger or
unsized through `%hi`/`%lo`. Retail did not always. The declaration decides, not the access.
Full rules: [globals.md](../build/globals.md).

| You see in retail | You get | Declaration that fixes it | Example |
| --- | --- | --- | --- |
| `lw $v0, -0x3e40($gp)` | `lui` + `lw` | A sized scalar: `extern s32 D_001D8A70;` | |
| `lui $v0, %hi(X)` + `lw %lo(X)($v0)` | `$gp` load | An unsized array read as `X[0]`: `extern s32 X[];`. Not `*(T *)0xADDR` and not a `#define` | `func_L01_0044F450` (loads the address as split `lui`/`addiu`, which `-mno-split-addresses` cannot produce) |
| `lui $at; sw` before the `jal`, not in its delay slot | The store was moved into the slot | Small data **at an offset**: gcc keeps `symbol+offset` unsplit but never fills a delay slot with it. Declare a run of values as one array and index it | `D_L09_001DBDCC[3]`, globals.md "Small data at an offset" |
| `$gp` where `lui` is produced | An object too big for small data | `__attribute__((section(".sdata")))` on the `extern`, with the real type. Never change a type's size to steer `-G` | `D_L01_001E001C` |
| `lui` where `$gp` is produced | The reverse | `section(".data")` on the extern | `D_00142725` |
| Adjacent `lui`/`addiu` rebuilt at every use, address not kept in a register | The address is a small object (assembler `la`), not gcc's split form | Declare it with its real small size (`extern u8 X[8];`) and add `.extern X, 16` | `D_001D5570[8]` and `D_001D5470[8]` in `func_L01_003F08C8` (30 to 14 rows) |
| `lbu $v0, sym+6` expanded as `lui` + load, `nop` slots around it | A small-symbol + offset address: gcc gives it length 8, so reorg never uses it as a filler, and the assembler expands it with `lui` once it has a size hint | `extern u8 D_001D5470_003B8E60[8]; __asm__(".extern D_001D5470_003B8E60, 16");` and read `[6]` | `func_L01_003B8E60` (21 to 8 rows) |
| A load that is `$gp` in one level and `lui` in another | One name for two different slots | Level data: `D_LNN_XXXXXXXX`, its own address per level. A `$gp` slot the multiplayer levels also read: `D_XXXXXXXX_sda` | `D_L01_001E0020` (`func_L01_002F88E0`) |
| Same constant read once through `$gp` and twice with `lui` | One global needed two spellings in one function | A per-function alias (`D_001D545C_003C0EA8`): 913 differences with the plain name | `func_L05_003C0EA8` |
| `.extern` hint needed by NTSC-U or another level's build but missing | Check.py's snippet mode drops hints, and the multiplayer trees take a function without the block that carried the hint | Repeat `__asm__(".extern X, N");` in the function's own block | `func_L01_00331230` (`D_L01_001DCF00, 4`) |

Pitfalls: an `.extern X, N` size hint only helps when its size matches an access that really
exists; a hint placed after the first access is too late (Ps2EeAs sees it early only if the
declaration comes first). Scalars declared as arrays, or the reverse, are the most common reason a
whole file needed `-mno-split-addresses`: declare the globals as the scalars they are first (the
file `L01_0044E130.c` dropped the flag that way).

### `div.s`, `sqrt.s` and the `mtc1` nop

| You see | Cause | Fix |
| --- | --- | --- |
| `jal; x; nop; nop; div.s` in retail, the function is otherwise exact | Retail pads most `div.s`/`sqrt.s` with 0-3 `nop`s, which neither gcc nor the assemblers keep. `tools/asm_filter.py` puts them back from `config/levels/divs_nops.txt` (frontbin: `config/frontbin/divs_nops.txt`). The function may only be missing its row | Add the row: `func_NAME c1 c2 ...`, one count per `div.s`/`sqrt.s` in order |
| `div.s` right after the `mtc1` that set its register, under `@ps2as` | Ps2EeAs adds its own hazard `nop` | The row's count is one less than retail's (`func_00381250`: 2 to 1) |
| `sqrt.s` printed as a raw `c1` word by the disassembler | Missed by older table generators | Check the row has one count per `sqrt.s` too |
| The function got 4 bytes longer per `nop` and everything after it shifted | A stale row | The row travels with the function: change it when the count changes |

Compute the counts with `tools/gen_divs_nops.counts()` (it reads retail's from the function's
`.s`). **Never run `tools/gen_divs_nops.py` with no arguments:** it rewrites
`config/frontbin/divs_nops.txt`. The row is only read when the function is compiled from C, so a
row can sit ahead of the match. A draft's header should say which row it needs.

### Conditional moves and compares

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| Retail `movn`/`movz` where you get a branch (or the reverse) | `x = c ? a : b` and `if/else` compile differently; so do `x = 0; if (c) x = 1;` and a selector local written as a comparison | Try both. A local written as `s32 s = p[0x1AE] == 0 ? 4 : 5;` gives `move` + `movn`; `x = 0; if (c) x = 1;` gives `movn`; a block-scoped `s32 one = 1;` gives `movz` | `func_L07_003B3798`; `func_L11_003A9E60` |
| `xori`/`sltu` where retail has a `movz` chain | With `int`, gcc folds `r = 1; if (x == -2) r = 0;` into `xor`/`sltu` | A `long` working variable keeps the `movz` chain | Matching-Patterns, batch 21 |
| `sltu` against `slt`, `srl` against `sra`, `andi` masks | Signedness of the variable | Use the signedness retail shows: `u8` vs `s32` flag, `u32` array for `sllv`/`and` bit tests (an `s32` array gives `srav`/`andi 1`) | `func_L09_00316710` (bit-mask tables) |
| `sltu` + `and` where you get `movz` | `ok &= f() != 0` makes gcc use `movz` | A temporary: `t = f() != 0; ok = ok & t;` | `func_003E3A80` |
| `nor`/`sltu` pair for `r = (x != -1)` | The comparison form | An early `return 1` in the branch | `func_L05_00360280` |
| `xori; li; move; movz` in retail but your registers roles are reversed | cse2 rewrites `b = a` after the insn that set `a` | Not found yet: needs a constant cse1 does not fold into `b = a`, and a `b = a` not right after the setter | `func_L01_003F08C8` (14 rows) |

### Branches, delay slots, early returns

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| `beql`/`bnel` with a store in the delay slot where you get `bnez` + `nop` | Retail flags as `a || b` / early exits; the annulled form comes from the shape of the test | `D[i].flag = bit_test \|\| call();` gives `bnel`/`beql` with `0` in the slot; an `if/else` gives `movz`. An early `return` and an `if/else` give different `beql`/`bnel` use | `func_L02_004722E0`; Matching-Patterns, "Early `return` vs `if/else`" |
| An `&&` chain evaluated into a register and then tested | gcc folds `s0 = a && b; if (s0)` into direct branches | Every spelling tried folds it. Leave it parked | `func_L09_00316710` |
| Retail has one shared tail, you have two | Cross-jumping merges only **identical** tails | Write both arms out with identical statements (the same helper, e.g. `vec_sub_ab` / `vec_add_ab` from `include/vu0.h`, in both). With `call(x, 1); return;` written out arm by arm, gcc merges them; one variable for the argument gives `movn` instead | `func_L05_003560C8` (shared vsub/sqc2 tail); `func_L05_003CA628`; `func_L02_004BDA00` |
| Two arms end in the same call, the statements after the if are shared, and the calls still do not merge | The scheduler adds `(use (const_int 0))` after a call that ends a basic block (the arm that falls into the join), so that arm's last insn is not the call | Write the statements after the call out in both arms; cross-jumping then merges the call and everything after it | `func_L01_003036D8` (draft) |
| Retail keeps two identical call tails (`jal A; jal B; b end` twice), here jump2 merges them | After the join of the two arms the source has a statement that leaves no code (a store to a variable that is dead there). Until flow deletes it, the arm that falls through ends at a label, the scheduler puts `(use (const_int 0))` after its last call, and the tails are no longer equal | The statement after the if / else (`ok = 0;` in `func_L01_0033AC78`, where ok is not read again). Check first that the file line is right: this function also needed the next file's line (split addresses, `-mvu0-use-vf0-vf2`, `@ps2as`) | `func_L01_0033AC78` |
| Retail loads a constant in each arm (`li 6` twice), you share it | A variable kept the constant alive | Compute it in both arms; cross-jumping then merges the rest, leaving the constant in each arm as retail has it | `func_L01_0039A320` (frame count `(D * 5 + 2) / 6`) |
| Found-exit blocks (`p94 = e; break;`) land after loop 1, retail has them after the early `return 0` | loop.c puts each exit block at the nearest BARRIER before its jump target, at the target's loop depth | Write the exits as `goto`s to labelled blocks placed after the early return; the shape of the loop (`while` vs `for (;;)` with a leading test) decides whether cse follows the first test into arm 2 | `func_L04_003D0C40` (89 to 24 rows, header has the mechanism) |
| A condition is reloaded in an `else` branch where you keep it in a register | `n` assigned in the test makes gcc keep the first load for the whole chain (264 diffs) | Read the field in place in each test (89) | `func_L04_003D0C40` |

### Loops and induction variables

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| A count-down pointer loop (`bgez`) where you get an up-counting `slti` loop | Indexed vs pointer-walk loop shapes compile differently | `fl = p->f1C; for (i = 0; i < 4; i++) { if (*fl) n++; fl++; }` | `func_L09_00316710` (678 to 636 raw) |
| The loop pointer's `move` lands in the delay slot of the wrong branch, or in the wrong block | loop.c makes a walked pointer a giv whose init goes to the preheader after the copied exit test | Index with `p[i]` instead of walking a pointer | `func_L01_003B8E60` (8 to 6 rows) |
| A loop counter sits in the wrong place after the hoisted constants | Where the counter starts | A variable that starts as 0 at the top of the function (`start`) changes the register's place | `func_L01_003DF1B0` |
| Two giv increments in the wrong order (destination before source) | LUID of the sched tie = loop.c creation order = reverse giv discovery order; the store's DEST_ADDR giv is found after the load's | Nothing found: 96+ forms tried. Park it (4 raw left) | `func_L01_003B8E60` |
| A pointer hoisted out of the loop, retail reloads it, or the reverse | Store through a typed struct is `MEM_IN_STRUCT_P`, so loop.c can hoist the global pointer's load out | Store through a typed struct field, as the header describes. A base that must not hoist: take the row pointer after the last call in the loop | `func_L09_00316710`; the homing-missile update (`Row (base + index)->field`) |
| A local declared inside the loop body changes the preheader | The inner loop.c hoists a block-scope pointer to its own preheader and keeps it as a separate pseudo | Declare `R *vp = &V[2];` inside the loop body (not at the block top, not just before the loop) | `func_L01_003B8E60` |
| `for` header against separate counters | Retail has one counter per loop, not a shared one | Separate loop counters; a shared one changes allocation | `func_L01_0039FEB0` |
| Two strength-reduced offsets step together and the wrong one gets the saved register (the other is spilled); retail steps them before an earlier call | The draft has one index variable per table, so loop.c makes one giv per biv and their lives differ by a few insns. In retail both tables use one counter | Index both tables with the one counter (`A[total]`, `B[total]`, `total += 2`): no per-table index variables | `func_L07_003D7680` |
| Two spill slots in the other order (a spilled pointer at 0x110 and a spilled vector at 0x100, retail the reverse) | reload gives slots to pseudos that got no register in pseudo-number order; a pointer that loop.c made is numbered after every variable | Make the spilled value a user variable (here the loop's destination pointers, set in the for-init), so it is numbered before the other one | `func_L01_00303228` (draft) |
| A draft stays a few rows (or hundreds by position) off and nothing in the C moves it | The file's line is wrong for this function, or its `divs_nops.txt` row is missing: both hide a draft that is already right | Before working on the C, check the draft under the lines of the files before and after it, under its own line plus `@ps2as`, and with the row `tools/gen_divs_nops.py` computes from the asm. Then confirm the file's other functions still match under the new line | `func_L39_00519910` (the line without `-fno-strict-aliasing`), `func_L01_004BDF78` (`@ps2as` and the row `2 2 0 1 1`), `func_L01_0033AC78` (the next file's line) |
| Retail hoists one more constant out of a loop than we do (the `-dL` dump says `move-insn savings 1 not desirable` for it), and so spills a parameter | loop.c's threshold is `1 + the number of non-fixed registers`, minus 3 per moved constant; the file was built with more VU0 registers allocatable than `-mvu0-use-vf0-vf2` gives | `-mvu0-use-vf0-vf5` on the file's line (vf6 and vf7 give the same code here; vf3 and vf4 are not enough). Check that the file's other functions still match | `func_L40_0053E1A8` (L40_0053DE38.c) |
| A 16-byte vector local sits 0x10 higher than in retail, where it shares its stack slot with an inlined helper's buffer | A block-scope aggregate is a temporary slot (assign_temp) and reuses a freed inline frame; a TImode scalar whose address is taken is a fixed slot | Declare the vector as a struct of four floats (aligned 16), copy into it through a TImode cast | `func_L40_0053E1A8` |
| `move $a0` in the branch slot and `mov.s $f12` in the `jal` slot, retail has the float first | Argument moves keep the prototype's order | The callee's definition takes the float first (`(f32, s32, u8 *)`: same registers) | `func_L40_0053DE38` / `func_L40_0053E1A8` |
| The last return is a branch-likely here, retail has a plain branch with the first value's move in its slot | Two `return` statements against one conditional expression | `return bestB < bestA ? bestId : TABLE[bestIdx].w0;` | `func_L40_0053E1A8` |
| A loop entered at its bottom test (`b test` before the body), with one invariant high half copied to a saved register at the end of the block before it; a goto-built loop gets the registers of that block wrong, a plain `while` duplicates the test and hoists too much | The exit test is too long to duplicate when it re-reads its operand; loop.c then only moves what the test itself needs | A real `while` whose condition does the read: `while ((u8)(group = state->group) != 0xFF && group <= LIMIT && p != 0 && ((s16)p[-1] >= 0 \|\| p == TABLE[group])) {` (the same condition is in L01_003241A0.c) | `func_L01_003D1210` |
| A loop counter gets a later saved register than two address temporaries (`base` and `index * 4` kept for a store after a call) | Allocation priority: the counter has too few references | Each early-out steps the counter itself (`if (m[0x20] == 0xFE) { index++; goto next; }` twice) instead of jumping to one shared `index++`; jump2 merges the copies again | `func_L01_003D1210` |
| check.py is two `nop`s long after adding the row gen_divs_nops.counts() prints | A `nop` the assembler itself puts between `mtc1` and the `div.s` that uses it is counted by the generator but is not padding | Leave that one out of the row (`0 2 0 0`, not `0 2 1 1`) and confirm with check.py and the level build | `func_L01_003D1210` |
| Spill slots in another order than retail's (the loop counter's slot comes before a temporary's here, after it in retail) | reload gives slots in pseudo-number order; a variable that exists only because the draft added it (`n = face + 1; ... face = n;`) moves the spill to an older pseudo | Compare slot order with retail to see which pseudo is spilled; step the counter itself (`face++`) | `func_L07_003D7680` |
| A constant compared in a loop is hoisted to the preheader in retail (`addiu $fp, $zero, 1`) but rebuilt in the loop here, or the reverse | loop.c moves an invariant only when `threshold * savings * lifetime >= insn_count`; for a life-1 constant in a loop with calls that is a loop of 64 RTL insns or fewer (`-dL`: "move-insn savings 1 not desirable") | Change the loop's RTL insn count without changing its code: a three-case `switch` leaves two jump insns that an `if (m != 1) { if (m < 2) { if (m == 0) ... } } else ...` chain does not have (65 to 63 insns) | `func_L39_006025F0` (3 to 0, with `s32 c` and `(u8)c == 1` for the `andi`) |
| One loop constant too many (or too few) is hoisted; a constant used again after the loop is reloaded there instead of reusing the loop's register | The loop pass runs twice and in each run every moved life-1 constant lowers the threshold by 3, so only the first few candidates in insn order move. A constant loop.c leaves in the loop is shared with the code after the loop by cse2 | Change how many candidates come first and their order: write a constant in place in the loop instead of a local set before it (`* 0.02f`, not `* speed_scale`), and give the callee its usual parameter order so the arguments are evaluated in retail's order. `-dL` prints `moved` / `not desirable` per constant | `func_L01_0034EAA0` |
| Retail loads an integer constant once into a saved register and passes it to two calls (`lui $s0` / `ori $s0`, then `move $a3, $s0` twice); here each call loads it again (`lui $a3` / `ori $a3`) | An integer constant costs nothing to cse, so it is folded into every argument move however the local is written (`u32`, `long`, `register`, set twice, an inline helper's parameter). It stays a register only when the variable has two reaching assignments that are separate insns until after cse | The variable is set on both sides of a test and both values are the same: `u32 col = 0x1010FF; if (parent->type == 0x1BF6) { col = 0x1010FF; }` (the sibling picks two different colours the same way). The test itself leaves no code | `func_L05_003BD5E0` |
| A loop hoists one life-1 constant fewer than retail although the loop is the same | loop.c's threshold for a loop with a call is `1 + n_non_fixed_regs`, minus 3 per moved insn; `-mvu0-use-vf0-vf2` makes three more registers allocatable, so the same loop moves one more constant | Check the file's flag line: a line estimated without `-mvu0-use-vf0-vf2` can be wrong even when the file's other functions match both ways. `-dL` shows `moved` / `not desirable` | `func_L40_0053E1A8` (draft; L40_0053DE38.c's three matched functions match with and without the flag) |
| You need loop.c's exact budget for one more (or one fewer) hoisted insn | Measured in `-dL` dumps: the threshold of a loop with calls starts at 66 on a `-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as` line (three less without the VU0 flag) and loses 3 per moved insn, in insn order; both runs of the loop pass apply it | Count the movables `-dL` lists before the one you need: a life-1 candidate moves while the threshold left (66 minus 3 per insn already moved) is at least the loop's RTL insn count | `func_L01_00314620` (still open) |
| The loop is one RTL insn too long for the constant retail hoists (`addiu $fp, $zero, 0x40` before the loop, rebuilt in it here) | `extern u8 func_0013D3E0(void);` (the game's `rand`) narrows `rand() & 2` to QImode, and the zero-extension it leaves in the loop goes away only in combine, after loop.c | Declare the callee the way most of src/ does, `extern s32 func_0013D3E0(void);`: 61 to 60 insns at the second loop pass, and the constant is hoisted | `func_L01_00371430` (44 to 0) |
| Two constants passed to several calls in a row (`v.x = f(-a, a); v.y = f(-a, a); v.z = f(-a, a);`) are hoisted after an address that retail hoists later, and no plain C spelling moves them | loop.c moves an insn once `threshold * savings * lifetime` reaches the loop's insn count, and a lifetime counts notes as well as insns. g++ leaves a `NOTE_INSN_DELETED` after each expression statement, cc1 does not: here the constants live 14 LUIDs under cc1plus and 12 under cc1, and 57 * 14 = 798 reaches the loop's 692 insns in the first run of the pass where 57 * 12 = 684 does not | Compare the `life` figures of `-dL` under both front ends. When the C++ figure is what moves the constant, the file is a C++ unit: `-x c++ -g -fno-exceptions` on its flags line. A block or a local added in C to lengthen the life also matches, but that is its only job, so it does not go in | `func_L01_00304C48` (6 to 0) |
| Insns of a loop's tail block (a conversion, the counter step) sit in earlier blocks here; retail keeps each in its own block | sched1's interblock motion; retail's file is built with `-fno-sched-interblock` | Try `--flags=-fno-sched-interblock`; if the file's other functions match both ways, add it to the file's line. Also drop draft-only temporaries first (`odd = k & 1` used in both arms: write `k & 1` in each) | `func_L20_003372C8` (L20_00337140.c) |
| `slti $v0, $a0, 0` / `bnel $v0, $zero` in retail, `bltzl $a0` here | The lower bound is not a literal at expand time, so the compare is a set-on-less-than that cse later gives the constant 0 | Named bounds for the range check: `s32 lo = 0; s32 hi = 31; if (index < hi) { if (index >= lo) {` (a `const` local folds too early; an inline helper returning 0 / 1 gives other code) | `func_L20_003372C8` |
| Integer and float argument copies before a `jal` in another order (`move $t2, $zero` against `mov.s $f14, $f23`) | EABI gives integer and float registers independently, so every interleaving of the parameters is the same ABI but another evaluation order | Use the order most other callers declare, and reorder each call the same way | `func_L01_0034EAA0` (`func_L01_0046B458`) |
| `lwc1 $f13, GLOBAL` before `lwc1 $f12, 0xc($s1)` in retail, after it here, with the previous call's result stored in the `jal` slot | The global's load may alias the store of the previous result, so written after that store it waits two cycles behind it | Read the global before storing the previous result: `r = f(...); d = G; *p = r; r = g(*q, d);` | `func_L01_0034EAA0` |
| An early exit keeps its own `b done` / `sw $v0, slot` in retail; here its branches go to the store before `done:` (the last call's result store) | jump2 cross-jumps an unconditional jump with the code just before its target label when one insn matches, so `v0 = 1; sw; goto done` shares the `sw` of `ret = f(); done:`. Any insn between that store and the label stops it | A redundant assignment after the last call, `ret = f(...); if (ret != 0) goto done; ret = 0; done:`: it leaves nothing in the final code but sits between the store and the label when jump2 runs. It is also one more set of `ret`, which lengthens its recorded life and gets it the stack slot retail has | `func_L39_004E3FC0` (`@ee29`) |
| A status variable is in a stack slot in retail (`sw $v0, 0x44($sp)` at each assignment) but in a saved register here | With every saved register taken, the variable with the lowest refs / live length loses; each extra assignment of a multi-set variable about doubles its recorded live length (`-dl`: `used 6 times across 220 insns; set 4 times` against `7 / 456 / 5`) | Count the assignments retail needs: two separate `if (..) { ret = 1; goto done; }` tests instead of one `\|\|`, a final `ret = 0` | `func_L39_004E3FC0` |
| Loop 2's counter, pointer giv and a hoisted address sit in the wrong saved registers; retail counts down in the count's own register | One variable (`k`, `g`) serves both loops, so it is one pseudo with one register for the whole function | A counter and a global-pointer local of its own for the second loop, declared in that block (`s32 j; u8 *g2;`) | `func_L01_00314C90` (11 to 0) |
| `mul.s $f20, $f20, $f25` after the call in retail, hoisted above it (or computed into `$f12`) here | An insn that sets a pseudo which crosses no call cannot move above a call; `size *= 6.0f` on a variable that lives across calls can. local-alloc ties `size * 6.0f` to `size`'s register only when `size` is local to the block | Declare the variable inside each arm (`f32 size;` per arm) and pass `size * 6.0f * K` without assigning | `func_L01_00314620` |
| A loop's index giv starts from `sll $s0, $a6, 6` in the preheader in retail (the parameter kept in a saved register until there), and `a6 * 4` is computed once early and spilled for a later call; here the giv starts from gcse's hoisted `a6 * 4` (`sll 4`) | gcse PRE always hoists `a6 * 4` to the first block where it is anticipated; what matters is what it leaves in the loop's preheader. A statement `base = a6 * 4;` just before the loop becomes `base = R` there with a REG_EQUAL `a6 * 4` note, and cse2 (after loop.c) uses that note to rewrite the giv's init `R * 16` as `a6 << 6` in the same block. `a6 * 4` written only inside the loop leaves the copy in the loop body, another block, so the init keeps `R` | Name the shared index in a variable set right before the loop, and give every loop its own counter (`func_L01_00423068`, 85 to 0) |
| A parameter sits in `$s0` where retail has `$s1` (two parameters swapped) | The parameter is reassigned (`if (r != 0 && c == 0) c = r->b19;`), which gives it more references than retail's | Copy it into a local first (`v = c; if (r != 0 && v == 0) v = r->b19;`), as retail's `move $a2, $s1` shows | `func_L01_00314620` |
| Stores into a stack record wait behind a table load (`lwc1 0x6C($v1)`), retail stores the first fields before it | A load through a computed pointer may alias the record, so it stays after the stores written before it and before those written after it | Write the fields in retail's order and read the table field in place (`hit.damage = D[idx].f6C;`), not through a pointer local set earlier | `func_L01_00321A80` (9 to 0) |
| Two saved float registers swapped between a constant and a loop variable; retail copies the constant (`mov.s $f23, $f21`) just before the loop | The variable first holds the constant (`size = 210000.0f;` passed to the earlier calls) and is reassigned in the loop, so the literal inside the loop needs its own hoisted copy | Give the variable that role; a loop-only variable is allocated by local-alloc before the constants and takes `$f20` | `func_L01_003854F8` (27 to 13) |
| A call result is copied to `$a1` where retail has `$a0` (`move $a0, $v0; beqz $a0`) | The pointer variable has other lives in the function, where `$a0` is busy | A pointer variable of its own in that loop body (`u8 *q;`) | `func_L01_003854F8` (13 to 5) |
| Two `cvt.s.w` of the same truncated value merge into one | cse folds identical asm blocks with the same input | Convert in place in a variable that lives beyond the block (`d = cvtws_asm(x); d = cvtsw_asm(d);`), once per site: overwriting it drops the first conversion from cse's table | `func_L31_0034BCA8` (125 to 2; the last 2 with the temporary reused as the loop divisor, as retail's `$f1` holds both) |
| Several quadword loads and stores of one block in another order (`lq`/`sq` runs, a store to an unknown pointer in the wrong place) | Stores that may alias keep their source order; loads and provably distinct stores are free. The statement order decides the rest | Try every order of the block's statements with a script (24 orders for four statements) before hand-editing: the position copied first (`*dst = p[0];`) then the rows | `func_L01_004C0888` (16 to 0; needed `@ps2as` on its one-function file) |
| `mfc1 $v0, $f1; move $s0, $v0` where the conversion goes straight into the saved register | The value passes through a block temporary | `s32 t = (s32)(...); r = t;` | `func_L01_00390358` (still open at 5) |
| Split `lui ... addiu` here, adjacent `lui`/`addiu` at each use in retail, for a table passed as a pointer or walked in a loop | The array is unsized, so gcc splits its address and shares the high part | A sized small declaration (`extern f32 X[2];`, `extern u8 X[8];`); check the gain per symbol with a script that tries each unsized extern, and leave the ones retail splits unsized | `func_L01_0031BCA0` (71 to 35), `func_L01_0037F948` (876 to 160), `func_L01_00390358` |

### Register allocation and spill order (gcse, global.c)

The global allocator orders pseudos by priority (refs / live length) and breaks ties by creation
order. Both are functions of the source. `tools/regalloc.py` prints each pseudo's refs, live
length, priority and register, in allocation order (`-dlg`). `tools/sched_explain.py` explains one
scheduler decision. Use them instead of guessing: a hand rewrite is blind.

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| Two block-local values (VU0 `$vf1`/`$vf2` in a loop body) swapped against retail although their priorities say otherwise | local-alloc's `block_alloc` sorts a block with only 2 or 3 quantities by a special case that compares quantity numbers (0, 1, 2) instead of the `qty_order` entries, so the order is not the priority order (`floor_log2(refs) * refs * size / (death - birth)`) | Give the block another quantity: the last loop draws its own random values (`s1, s2`) instead of reusing the function's `r1, r2`, which are global pseudos | `func_L01_00446E68` (NTSC-U) |
| A value in a saved register in retail (`lw $s1, 0x34($sp)`), you rematerialise it | gcse PRE inserts the expression before the test, spills it, and the else branch reads it through a copy | Reassign the pointer as the first statement under the `if` (`p = s + 0xB0;`) so it joins the PRE register; one pseudo with `p` outranks `s` for `$s1`. A separate variable gives 86 diffs | `func_L04_0035BC10` (84 to 0) |
| `&dest`/`&vel` kept in a saved register in retail | gcse keeps an address expression live across a call | A shared block: several tests jump to one lost-target block so the GCSE'd `&vel` spills as retail | the homing-missile update, `func_L05_003CA628` (declare `dest` before `old`) |
| One register for an address, retail copies it in the loop's preheader | `pos = o + 0x10` used only for one copy | Use the same expression for the later calls so gcse keeps one register (`o + 0x10` passed to the distance calls) | `func_L05_0035B3F0` (519 to 1) |
| Two long-lived pointers swap by a hair (priorities 0.277 / 0.278 in `tools/regalloc.py`) | flow.c counts a reference inside a loop once per loop level (a read in a single loop adds 2 refs), so the refs count is not the number of uses in the source | One more use of the lower one outside the loop, or two inside it; weigh where a use sits before rewriting | `func_L01_003A9978` (header) |
| A pointer (`s`, `p`) swap in `$s0`/`$s1` | Which pseudo ranks first | Reuse one variable for both roles, or the reverse. Check priorities with `tools/regalloc.py` before editing | `func_L04_0035BC10` |
| Which saved register holds which hoisted high half (`lui`) | The last pseudos allocated, in the order gcse created them = order of expressions in its hash table, a function of the symbol **names** | Not controllable by declaration order (24 orders tried). Park it | `func_L09_00316710` (about 50 rows) |
| A constant kept in `$s0` for the whole function (or rematerialised in loop tests) | The file was built without gcse (`li $17,16` held for a loop bound; constants rematerialised in tests) | A file cut with `-fno-gcse` on its own `text_parts.txt` line, the way three level files already are, then recheck the neighbours | `func_L01_003E25B8` (`-fno-gcse`); `func_L01_00369E28` reaches 27 rows that way |
| Copies of the same constant not shared, `$f20` not reused | cse flushes its hash table every 1000 insns, so the exact RTL count of the source decides which copies survive | Write statements the way the original would; duplicated statements that gcc later merges (cross-jump) raise the RTL count at gcse and can fix spill order | `func_L39_006BE7E0` (header) |
| `x = 20.0` for a call and `1.0` later, retail reuses `$f20` | the 20.0 has one more use after the call that later passes delete: cse gives it the argument's pseudo, so the pseudo crosses the call (saved register) and combine cannot fold it into the move; flow drops the dead stores, jump2 the branch and compare | A dead clamp of the call's result into a variable recomputed later (`f32 sp = (f < 20.0f) ? f : 20.0f;`, dead initialiser at declaration) | `func_L05_0032A4D8` |
| A dead test: retail keeps `lw/bne/lw/slti` and no branch after the `slti` | The `&&` had a third test whose arm was a dead store: flow deletes the arm, flow2's one-pass tidy drops only the last test's jump (the `slti` block still has two successors), and jump2 deletes the `slti`'s emptied jump but not its compare (delete_computation is off after sched2). With two tests flow2 takes the `slti` too (lw/li left); an arm cse or jump1 can delete takes everything | A third condition (a load) and a dead load-store arm into a variable used elsewhere (`st = hero.f25C4;`), as rac2 src/pal/game/00335118-g8.c does | `func_L01_004E1638` |
| A frame 0x10 bigger than retail | Locals not in retail's slot order, or temporaries that share no slot | See "Stack layout" | `func_L01_0038BB10` (0x120 vs 0x110) |

How to diagnose: compile the function with the file's flags and ask cc1 for dumps (`-da`, or
`-dG` for gcse, `-dj` jump, `-ds` cse, `-dL` loop, `-dg`/`-dlg` global). The notes in
`nonmatching/levels/func_L04_003D0C40.c`, `func_L01_003B8E60.c` and `func_L09_00316710.c` show what
each pass decided and the C that moved it. `tools/flags_probe.py` tests a flag line.

### Stack layout

| You see | Cause | C that fixes it | Example |
| --- | --- | --- | --- |
| Locals at the wrong frame offsets | Slots are assigned in declaration order | Declare the locals in retail's slot order (read the offsets from the asm) | `func_L01_0038BB10`; `func_L39_006BE7E0` (every item its own local, in creation order, matches retail offsets 0, 0x50, 0xA0, ...) |
| Two locals that never live together share one slot in retail | Block-scope locals reuse slots when their scopes are disjoint | Put each in its own block `{ ... }`: three block-scoped spark temporaries per emitter (93 to 22 rows) | a level 1 near-miss draft that calls `func_L01_00448890` |
| Two stack-vector addresses hoisted out of a loop in the wrong order (`addiu $s1,$sp,0x20` / `addiu $s2,$sp,0x30` swapped) | A struct of two `u128_t` forms `&s.b` as `&s + 16`, so `&s.a` is created first; two scalar `u128_t` locals (TImode) get their slots lazily, at the first `&`, so the order of use decides the offsets | Two `vu0_v4` locals (`vu0_v4 v1, v2;`): structs get their slots at the declaration, and each address is its own expression in use order | `func_L01_004DF428` (2 to 0) |
| Two differently typed locals at one offset | Retail overlays them | A `union { Colors c; vu0_v4 old; } temporary;` | `func_L01_002F78B0` (`temporary`) |
| A struct reused as scratch space | Retail passes the hit record to a helper as storage | Reuse the existing local as scratch | `func_L01_0038BB10` |
| Spilled pointer at a different slot after you add a helper | A static inline helper that took `&v` forced the variable to memory | Write the shared sequence out in place instead of passing `&v90`/`&vA0` | `func_L05_0035B3F0` |
| A `u8` local becomes `sll`/`sra` | A `u8` local is promoted to SImode | Not fixable that way (280 diffs): retail has `andi` | `func_L03_003C2C18` |

### Static inline helpers and hoisting

A `static __inline__` helper in the file often reproduces retail's hoisting and spills (a
wrapper around `func_0038CF68` for gcse PRE of `&dest` in `func_L05_003CA628`; a local
quadword-copy helper in `func_L01_00348A98`, whose parameter copy is retail's `move`). It is a
tool, not a rule: sometimes the same code written in place is what matches (`func_L05_0035B3F0`),
and a helper taking addresses of locals spills them. Try both.

### VU0

| You see | Cause | Fix |
| --- | --- | --- |
| `vadd`/`lqc2`/`sqc2` where the compiler emits scalar code | It cannot emit COP2 | Use the helpers in `include/vu0.h` (`vec_add_ab`, `vec_sub_ab`, `vec_copy`, `qzero`, `mat_scale`, ...), or one asm block per VU0 sequence with real operands and clobbers (AGENTS.md lists the allowed cases) |
| The `vf` register roles or `vf0`/`vf2` differ everywhere, or the shared `sqc2` + call tail will not cross-jump | The file needs `-mvu0-use-vf0-vf2`; the helper's j-form lets the shared tail cross-jump as in retail | Add the flag on the file's own `text_parts.txt` line (cut the file) and recheck its other functions. Examples: `func_L39_00552920`, `func_L01_003241A0` |
| A VU0 value live across a branch in your draft | A "j" variable shared between separate asm blocks | Keep every VU0 value in real operands; use the helper in both arms |
| The VU0 instructions match but their base registers are swapped | Multiple memory outputs in one asm block increase the reference count of its address inputs | Separate the vector copy and the two direction calculations. Use `"j"` operands where argument setup interrupts the vector instructions (`func_L01_003DC780`) |
| The `lqc2` of a copy is hoisted into the `vadd` stall, spill | sched1 hoists it when the copy comes before the add's `sqc2` | The copy writes into the add's second operand (anti-dependence keeps it after the `vadd`); write the `sub` back into its `p` operand; `t` and `d` as TImode memory operands (`*(vu0_q *)&t`) not BLKmode | `func_L05_0035AFB8` (jform) |
| `vec_copy` for `lqc2` + `sqc2` copies | The original's macro | Use it at every site of the file or none |

## Flags and file cuts

A file has exactly one flag line in `config/*/text_parts.txt`; there are no per-function flags
([build-fidelity.md](../build/build-fidelity.md)). When one function needs other flags, **cut the
file**: the function gets its own `.c` and its own line, and the following functions go in a tail
file back on the old line. The neighbours must be rechecked (every function of every touched
file at every place).

| Flag | When | Example |
| --- | --- | --- |
| `@ps2as` | Constants as `lui/ori/mtc1`, retail's `li.s` expansion; needed by most of the level code | `func_L01_0044AF78` (cut into its own `@ps2as` file) |
| `-mvu0-use-vf0-vf2` | VU0 helper code (see VU0) | `func_L39_00552920` |
| `-fno-gcse` | Constants held in saved registers | `func_L01_003E25B8` |
| `-fno-strict-aliasing` | Library code from open source (`-O0` files with `$fp` frames: `@ee29 @eeas -O0 -G8 -fno-strict-aliasing`, SSLeay/OpenSSL RC2) | the level 39 RC2 file cut in k8 batch 1 |
| `-fno-strength-reduce` | Loops without induction pointers | `func_L39_00508690` (20 rows) |
| `-mno-split-addresses` | Retail loads addresses with `lui $at` unsplit | `func_L39_006BE7E0` (needs it plus `@ps2as`) |
| `-fopt-stack` | Present on most level lines; a function that saves `$s` with `sq` has none and gets its own file plus `sq_ra_funcs.txt`. Its NTSC-U counterpart needs a `sq_ra_funcs.txt` row of its own, under the native name, and a line without `-fopt-stack` | `func_L01_0044A030` (NTSC-U `func_L01_00446E68`) |

Cut files must start 8-aligned: Ps2EeAs pads a slice's text to 8 bytes, and the GNU-as slice of an
`INCLUDE_ASM` before it can shift every later function by 4 or 8 bytes (the `382410.c` fix:
`func_003824D0` alone got an `@ps2as` file). A near-miss that needs a flag no file line carries
goes in the draft header with the flag line it wants.

Match flags to the code that was really compiled: look for `-O0` library code (`$fp` frames),
SSLeay/OpenSSL (read the open source for the spelling), and BSD malloc.

## Declarations that break the file

A function that checks alone can fail the full build, or NTSC-U's carry, which compiles the
**whole file** or a block alone. Seen again and again:

- **Conflicting types.** A later block redeclares a name an earlier block of the same file
  declares with another type (`D_L05_001DFC80`, nine names in `func_L05_0035B3F0`; prototypes in
  `L06_00351930.c`). Use the file's own prototypes, or a per-function alias
  (`name_<FUNC>`, [levels.md](../build/levels.md)) whose type differs.
- **Implicit declaration.** The block compiles alone with no declaration in front of it (NTSC-U
  carry): give the call an alias, or declare the callee at file scope in the file
  (`func_L01_005003D0` before `func_L01_00505380`).
- **A name with two values.** `D_001E0020` read as `_sda` in one level and data elsewhere:
  `func_L01_002F88E0` became level data `D_L01_001E0020`.
- **A function only matched compiled after its neighbour's C.** `func_L01_00455550` matched only
  after `func_L01_00454728`'s prototypes: alone in its slice every level differed from `+0xF4`.
  Put the prototypes in the function's own block.
- **One read-only data place.** Jump tables of C functions join the file's `.rodata`; if retail keeps the
  tables of assembly functions between them, the file has no single place for its `.rodata`
  (`func_L01_002F78B0`: its table and `func_L01_002FC910`'s, with `func_L01_002FA1F8` and `func_L01_002FAAA0` in between).
- **A jump table's unreferenced tail.** Some tables carry words no code refers to; deleting the
  `INCLUDE_RODATA` line drops them. A `const u32 D_...[42]` after the function checks MATCH but
  is a variable definition and `pr_check.py` rejects it: leave those `INCLUDE_ASM`.
- **A declared name the carry reads wrongly.** An asm-label declaration (`extern T f(...)
  __asm__("g")`) was taken for its name by `split_text.py --refresh` and copied into later files.

## Per-level and per-place problems

- **Catalogue false folds.** `tools/level_catalogue.py` counts two places as one function when
  they are equal apart from linking. A field offset on a register reloaded later
  (`lw $v1, 0x68($a0); sw $v0, 0x2D8($v1)`) can hide a real difference between levels. Such places
  are listed in `config/levels/split_places.tsv` (one line per group: row, places, offsets that
  differ), and `func_L01_003A6BB0` has several (`+64:0x2D8`, `0x2E0`, `0x45C`, ...). When a function
  checks at 33 of 34 places, read the failing place's offsets before rewriting anything.
- **Multiplayer twins that differ.** Levels 39-53 have their own rows for a few functions whose
  story twin has other bytes (struct 0x30 smaller, `0x45E0` against `0x4610`): they are separate
  functions. Before adding a row, check that the C itself is right: `func_L39_00548648` and
  `func_L39_0058ACE0` looked like such twins (level 39 right, 40-52 off) but were one missing
  `divs_nops.txt` row and one `$gp`-small alias used for stores retail makes with `lui`.
- **Different callees by level.** One level's copy calls another twin: call through an alias
  (`func_L01_0038B988_0035BC10`: level 06 calls `0x36C318`, the catalogue says `0x38F4A8`;
  the plain name gave 1 diff there).
- **Two `$gp` values.** Multiplayer levels have `$gp` 0x247FC0 (PAL 39-53): a core name read
  through `$gp` there is refused; use `D_XXXXXXXX_sda` ([globals.md](../build/globals.md)).
- **A level function that cannot be linked.** `func_L39_005001E8`, `func_L39_004BA208`: their
  read-only data and the file's are apart in retail. They were reverted to `INCLUDE_ASM` after the
  full build. (`func_L39_004D7770`, reverted with them for a jump table loaded with `lui`, links
  as it was written: level 39's full build takes it.)

## Hand-written assembly (`ASM_FUNC`)

Mark a function `ASM_FUNC` only on evidence, never because it resisted matching:

- no prologue, or it saves `$ra`, `$fp`, `$sp`, `$s0`-`$s7` into the scratchpad by hand;
- `$at` used as a working register; trapping `addi` that gcc never emits (215 of them in
  `func_L39_005B25C8`);
- direct GIF/VIF1 DMA register writes; COP2 code in sequences no helper covers;
- it reads registers it never sets, or has no `jr $ra`.

Examples marked so: `func_L39_005B25C8`, `func_L39_005ACB68`, `func_L01_00440AD8`. A run of
functions that looks like compiled code but uses `sq`-saved `$ra` is not hand-written: it is
`sq_ra_funcs.txt`. Stop on a function when three different wordings compile to the same wrong
bytes or after about ten compiles without getting closer: record it in the draft header.

## Cross-game twins (rac2, rac4)

- rac2's and rac4's matched C is the first place to look for engine routines. Map their names to
  rac3's by call pattern and constants; rac3's flags differ (`@ps2as`, `-mvu0-use-vf0-vf2`).
- A construct that rac2 uses only to steer codegen is a precedent you may cite, never a lever you
  may invent: see the honesty rules below.
- Opcode-level near-twin search (`opnear.py` in the swarm's scratch) finds ports that exact-twin
  search misses; `exact_twins.py` + `port.py` do the renaming; `port_fe.py` maps relocations.
- When a twin is 95% or more equal but not exact, the diff is the constants and offsets: PAL has
  its own (x1.2 rounding, other struct layouts).
- Without the sisters' disc dumps (so no `tools/sister_twins.py`), shared float and hex constants
  still find twins: index every constant in a sister's `src/` and rank its files against a draft's.
  On 2026-12-01 this found rac2 twins for `func_L01_003036D8` (`projectile_update_trail_impact`),
  `func_L01_003B8E60` (`InitRailGroupMembers`) and `func_L01_00463A70`. A twin's declarations
  are worth as much as its statements: rac2 declares one global `section(".sdata")` in a split
  function, which gives one non-split address beside split ones (16 -> 6 rows).

## The compiler rules behind the last diffs

Measured on GCC 2.95.3's source and on SN cc1's dumps (2026-12-02); each one decided matches or near
misses of that round.

- **Global allocation priority** (`global.c` `allocno_compare`):
  - The formula is `floor_log2(refs) * refs / live_length`. The higher value takes the lowest free
    register (`$s0` first for values live across calls). On a tie, the lower pseudo number wins
    (declaration order).
  - `flow.c` adds the loop depth for every use and set: 1 outside loops, 2 in one loop, 3 nested. Only
    structured loops count; `goto` loops get no weight.
  - The live length has no loop weighting.
  - The strongest lever is a reference count crossing a power of 2 (8 -> x3, 16 -> x4).
  - `register` does nothing at -O2.
  - `func_L01_00370A48` and `func_L07_003B3C78` matched on these numbers.
- **Local allocation** (`local-alloc.c`): the same priority, but the length is death minus birth in
  half-insns. Quantities with a register suggestion go first.
- **Doubled live lengths** (`update_equiv_regs`): a pseudo whose first set carries a REG_EQUIV or
  REG_EQUAL note (`i = 0`, or a cse copy of a known address) gets its live length doubled. Moving the
  set can drop the note (`func_L09_003C92E0`, `func_L09_003C6388`).
- **Spill-slot order of hoisted stack addresses** (gcse PRE pseudos):
  - They are numbered in hash-bucket order, `(13258 + regno + offset) % N`. `N` is the gcse table size,
    set by the function's insn count at gcse time.
  - A wrong slot order means a different `N`. Natural shapes that add early RTL which jump2 later merges
    can move it: an if/else-if chain of failure tests that each do the same clear, or early-out gotos.
    This is how `func_L01_00370A48` was matched.
  - A loop's form can move it too: `while (1.0f < a) { a -= 1.0f; }` gives gcse two more insns than
    `for (; 1.0f < a; a -= 1.0f) { }`, and the final code is the same. In NTSC-U `func_L01_00396A20`
    the `for` form takes `N` from 793 to 791 and puts two spill slots back in retail's order (9 to 0).
  - So can how a narrow value is read. `(s16)q[-1]` costs an insn more than `*(s16 *)(q - 1)` until
    combine, and three tests of `e[0x20]` one more than the same tests of a `u8 st = e[0x20];`. NTSC-U
    `func_L19_003D6BB0` needs both in each of its two loops: four insns fewer, `N` from 207 to 205, and
    two hoisted high halves back in retail's `$s5`/`$s6` (10 to 0). Each form alone leaves `N` at 207.
  - Measure `N` from a `-dG` dump.
  - `-g` doesn't change it (tested).
  - SYMBOL_REF hashes come from the name, so symbol names decide some register rotations
    (`func_L09_00316710`).
- **Loop alignment** (`final.c` `shorten_branches`): the first CODE_LABEL after a `NOTE_INSN_LOOP_BEG`
  gets `.p2align 3`, so a nop when it sits at an odd word. The search counts the loop's own `LOOP_END`
  as a nesting level and goes on past it, so for a `do { } while (0)` with no label inside, the label
  aligned is the next one anywhere after the loop. The extra reference weight such a wrap gives (above)
  therefore costs a nop unless that label is 8-aligned in retail: `func_L39_0068BAD8`'s
  `do { s = *state; } while (0);` gives the register order of its NTSC-U counterpart
  `func_L39_00688ED8` too, but aligns that function's else label at 0x134 (still assembly).
- **Narrowing a conditional:** `u8 ok = t ? t->f18 >= 0 : 0;` has no `andi 0xff` where retail has one:
  `convert_to_integer` pushes the u8 conversion into both arms of the `?:`, and each arm is already 0
  or 1. Merge into an int first and narrow after: an inline `s32 v = 0; if (t) v = t->f18 >= 0; return v;`
  assigned to the u8 gives the `andi`. The `v = 0; if (t) v = ...;` form also keeps cse on one path
  through the test, so a register already known to hold 1 stands in for the constant 1 later, as
  retail does (seen on `func_L39_00688ED8`, the NTSC-U counterpart of `func_L39_0068BAD8`).
- **A flag load with no branch:** a `lw` of a global and an `li 1` that nothing reads, just before a
  `+ 0.0f`, come from `(flag == 1 ? z0 : z1)` with `f32 z0 = 0.0f, z1 = 0.0f;`: the branch goes away
  and the test's loads stay. The frontend writes its widescreen rounding this way
  (`src/frontbin/3B98A0.c`, NTSC-U `func_L10_003B3798`), and NTSC-U `func_L01_003282D8` rounds its
  panel the same way (482 to 0).
  The scheduling around it also needs the rounded values in `s32` locals, converted after the block.
- **cse** flushes its table about every 1000 RTL insns. In long straight-line functions, which constants
  are reloaded depends on how many RTL insns each source item makes (`func_L39_006BE7E0`).
- **Argument registers:**
  - The moves are always emitted in prototype order (`calls.c`; `PUSH_ARGS_REVERSED` is off on MIPS).
  - A higher register goes first only on sched weight (its source pseudo dies at the move) or on
    dependents (a later call in the same block still uses that register). On 2,023 matched functions,
    a higher register never won on luid.
  - Examples: `func_L01_0038B280`, `func_L01_0048F490`, `func_L23_00325868`.
  - Writing shared code into each arm, so that cross-jumping merges it, gives the "later call" case
    (`func_L05_00359C78`).
- **sched1 store order:** stores that are the last use of their value issue first, then the rest; each
  group keeps source order. So the statement order of plain field stores sets retail's store order and
  the life lengths of constants (`func_L05_00359C78`).
- **Stack slots:**
  - A then-arm's block-local slots are freed only at the end of the whole `if`, so a temporary scoped
    in its own block can share a slot (`func_L01_00370A48`). Some files instead need an inline helper's
    locals to share one (`func_L01_00343BD8`).
- **Struct types:** struct fields in place of raw `*(T *)(p + off)` don't alias stack locals, so values
  stay in registers. This took `func_L09_003C92E0` from 1137 to 683 diffs.
- **`sq` against `sd` saves** under `-fopt-stack`:
  - Every GPR save is DImode (`sd`), except a register that some insn writes in a mode wider than
    DImode (TImode), which is saved with `sq` (SN cc1.exe, about 0x4095c6).
  - `abs_asm` does not cause it.
- **Ruled out for the scheduling near misses:**
  - other compiler builds (compiler matrix);
  - compiling as C++ (same code), also func_003EE760 written as the g++ constructor it is
    (base constructor call, vtable store, members): 1370 forms, the same 6;
  - an empty `do { } while (0);` after each statement of 24 drafts (1457 variants, 2026-12-07): no draft
    improves, except func_L39_00692918 (11 to 6, its header);
  - 42 extra single flags, `-fargument-noalias` included;
  - `-g`;
  - the host's heap: SN cc1 run natively on Windows 10 and under Wine gives the same bytes as wibo
    for every remaining draft (2026-12-07). Its MSVC 7 runtime ignores `__MSVCRT_HEAP_SELECT` on
    Windows 2000 and later (it never reads the variable). Only Sony's 2.9-ee depends on the heap
    (`func_L39_004ED888`, issue #228).
- **Vidcomic join blocks:** in the vidcomic join blocks (`func_L32_003B66A0`,
  `func_L24_003A9C10`, `func_L32_003A7F48`, `func_L30_00343E10`, `func_L31_003AC578`, `func_L33_0034EE00` and
  siblings), retail issues one insn a cycle later than SN cc1's unit model allows. Checked 2026-12-03: SN
  2.95.3 v1.14 and 2.95.2 v2.74 (without `-fopt-stack`), 63 single flags and other `-mcpu` pipeline models
  all give our order. A split before the arithmetic, such as a goto or case label still in use at sched2,
  could explain the different scheduling. The original source construct is still unknown.
  A goto/both-arms form gives retail's sched2 order (jump2 runs after sched2) but makes the values
  cross-block, so local-alloc gives other registers: retail's split existed only at sched2 (w16n).

## The honesty rules

[AGENTS.md](../../AGENTS.md) is the authority; these are the ways the rules most often bite.

1. **No steering.** No variables, dead stores, dummy reads or barriers whose only job is to move
   registers or scheduling. A variable is fine when the original plausibly had it (a loop
   counter, a row pointer, a scoped temporary that makes the stack layout right).
2. **Codegen-only constructs** (`do { } while (0)`, statement expressions, comma conditions):
   only when rac2's matched C uses the same construct for the same effect, and the function's
   comment cites that rac2 file. Precedent: rac2 `src/core/00124568.c` `cd_shutdown` wraps a store
   in `do { } while (0)` as a scheduler barrier. No precedent, not a match.
3. **Uninitialised reads** where retail reads an unset local: only with a rac2 precedent for the
   same pattern, cited in a comment. Precedent: rac2 `src/pal/game/002C19C0-flags.c`
   `part_update_fading_split_spark_pal` scales an unset stack struct in place.
   **Dead stores** follow the same rule as a last resort: only when no live form can produce
   retail's code (show which pass removes it) and a matched rac2 file uses a dead store for the
   same effect, cited in a comment. Precedent: rac2 `src/pal/levels/06_notak/L06_00405FA8-hz.c`
   (`velocity[2] = 0.0f;` gives the constant a second use); in rac3, `func_L05_0032A4D8`.
4. **No permuter artifacts.** Reject duplicated calls in both branches, dead stores,
   uninitialised reads and casts that no human would write. Accept only plausible C.
5. **No inline asm** except `.extern` hints, the helpers in `include/vu0.h` and `include/cpu.h`,
   VU0/COP2 sequences, the assert trap and the DNAS stubs. No `volatile` as a barrier. No
   `#define` aliases. No hardcoded addresses (except hardware registers and the scratchpad).
6. **No per-function flags.** Cut the file (see Flags and file cuts).
7. **A match is `MATCH` from `tools/check.py` at every place**, then the full build once, at the
   end. Report exactly what you ran.

## What does not work

| Idea | Why not | Do instead |
| --- | --- | --- |
| The permuter on `vu0.h` code | The helpers and VU0 asm are opaque to it; candidates mostly break the function or add the artifacts above. It also left orphaned workers on every machine and found nothing usable in the last rounds. The lead's rule since 2026-11-27: do not run the permuter (stock or `tools/permuter_engine.py`) | Work by hand with `check.py`, `regalloc.py`, `sched_explain.py` |
| Chasing a register-only diff past about 90 minutes | A last-register difference is usually one allocation order decided by gcse hash-table order, a LUID tie, or the symbol names; `func_L01_00304C48`, `func_L01_003F08C8`, `func_L01_003B8E60`, `func_L09_00316710` each spent hours there | Time-box at about 90 minutes without progress, write what differs and what was tried in the draft header, park it |
| Declaration order of symbols to change gcse order | The order follows the names' hash table (24 orders tried) | Different C structure, or park |
| `goto`s everywhere | Sometimes closes found-exit placement (`func_L04_003D0C40`) but only where retail's block layout shows it | Use the plain loop shape first |
| A `u8` local for a flag | Promoted to SImode: 280 diffs | `s32` or a typed field |
| A static inline helper that takes `&local` | Forces the local to memory | Write the sequence in place |
| `-O3`, `-Os`, `-G0`, other global flags | Do not match (`-O3` equals `-O2`) | The file's line plus `@ps2as` |
| Expecting the US function's C to check on PAL | Constants (x1.2), offsets and layouts differ | Port, then fix by the diff |
| Compiling as C++ (`cc1plus`, `-x c++`) because retail has `hud.cpp` | Plain C gives the same code under cc1plus (func_L31_00349E10, 2026-12-02); a C++ vector temporary with an inline operator goes to the stack (5 -> 97 diffs). Other compiler builds were ruled out earlier (docs/research/us/compiler_matrix_findings.md) | Stay with C on SN 2.95.3 unless a dump shows what the C++ front end changes (`func_L01_00304C48`: lifetimes in loop.c); a one-slot schedule tie needs a source shape, not a toolchain change |
| Running `gen_divs_nops.py` bare | Rewrites `config/frontbin/divs_nops.txt` | `gen_divs_nops.counts()` for one function |

## Order of work, in one paragraph

Twin or draft first; flags and prototypes from matched callers next (these two close most of a
diff at once); then globals and sizes (`$gp` vs `lui`, `.extern` hints); then `divs_nops` rows;
only then statement order, loop shape, stack layout and allocation, with `regalloc.py` instead of
guessing. Time-box, document the best draft in its header, and keep the function's row in
`nonmatching/README.md` current.
