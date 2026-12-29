# Level 39's protected DNAS blocks

Level 39 (the multiplayer menu) links Sony's DNAS client library, the code that authenticates the
disc with Sony's servers before going online. 112 runs of that library's code are stored
**encrypted** in the level's `.text`. Each run (a *block*) sits inside a function, between a stub
that decrypts it when the function is entered and, for 94 of them, one that encrypts it again
before the function returns. 97 functions of the catalogue hold a block: 58,100 bytes, of
which 23,944 are encrypted.

These functions were C. They are matched as C, with two macros around each block
(`include/dnas.h`) and a build step that does to the compiled object what Sony's tool did to
its objects (`tools/dnas.py`). This page says what is in the program, what the build does, and
how to write such a function.

Everything here was measured from the two retail level-39 programs (2026-11-14). No Sony
source, header or sample was used: the cipher was read from the level's own routines, and the
macros' text is ours.

## What is in the program

Per block, in address order:

| Words | What |
| --- | --- |
| `la $v1, record; lw $v0, 0($v1); bnez $v0, skip; la $a0, block; lw ...; jal driver; lw ...` | the first stub: decrypt the block unless the record's flag says it is decrypted |
| `b +0xC; nop` | jump over the next eleven words, to the block |
| 6 words | filler: random words that decode as instructions; nothing reads them |
| 5 words | record 1: `flag (0), k2, k3, k1, 0` |
| `len` bytes | **the block**, encrypted |
| `b +0xB; nop` | jump over the next ten words |
| 6 words | filler |
| 4 words | record 2: `k2e, k3e, k1e, 0` |
| `la $v0, record2; la $a0, block end; lw ...; jal driver; lw ...` | the second stub: encrypt the block again (94 blocks; the allocator's 18 have none) |

The driver is `func_L39_004BD350` in the first library (63 blocks) and `func_L39_004F7890` in the
second (49): `driver(block, k1, k2, k3)`.

- `len = k1 ^ k2`; `k3 & 1` is the direction (0 decrypt `[block, block + len)`, 1 encrypt
  `[block - len, block)`); `k3 >> 1` is a key id.
- The key id names an entry of a key table in `.text` (one per library): a list of offsets of
  words the cipher **leaves alone**. They are exactly the words a linker relocates (`jal`,
  `lui`, `%lo` users): Sony's tool encrypted object files before linking, and a relocated word
  that had been encrypted would be garbage after it. A block with no relocated word has key 0.
- The schedule comes from `k2`: `(k2 >> 28) & 7` steps (5 when that is 0), step `i` applying
  transform `(k2 >> 4i) & 7` to every word not left alone. There are eight transforms of one
  32-bit word, built from two XOR constants, two rotations and one byte permutation
  (`tools/dnas.py`, `E` and `D`).
- Encrypting and decrypting both run their steps first to last, so record 2 holds record 1's
  schedule reversed: `k2e` is `k2` with its low `steps` nibbles in reverse order.

Checked on all 112 blocks of both discs (`tools/dnas_blocks.py --check` repeats it on your disc):
decrypting a block and encrypting it again gives the stored words, and both records are what
`tools/dnas.py` computes from `k2`, `k3` and the length.

## What a build cannot compute: the tables

Fifteen words per block were drawn at random when Sony's tool ran: **`k2`**, **`k3`** and the
**twelve filler words**. They are not functions of the code: the first library was built once
per region, and 60 of its 63 blocks have identical plaintext on the two discs and different
`k2`, key ids and filler. (The second library is the same object code on both discs, words
included.) So each version has a table of them:

| Version | Table |
| --- | --- |
| PAL | `config/levels/dnas_blocks.tsv` |
| NTSC-U | `config/us/levels/dnas_blocks.tsv` |
| Japan, Korea | `build/jp/dnas_blocks.tsv`, `build/kr/dnas_blocks.tsv`: never committed |

One line per block, tab-separated:

    function  block  offset  length  k2  k3  six filler words  six filler words

- `function`: the catalogue name of the function the block is in, **on that disc**
  (`config/levels/functions.tsv`, `config/us/levels/functions.tsv`), as
  `config/us/levels/boundaries.tsv` names NTSC-U's rows;
- `block`: its number in the function, in address order, from 0;
- `offset`, `length`: where the block starts in the function and how long it is, in bytes
  (retail's layout; the build does not need them, `check.py` uses them to say when your block
  is somewhere else);
- `k2`, `k3`, the six filler words before record 1 and the six before record 2, in hexadecimal.

Everything else in the stubs follows: `k1 = k2 ^ len`, `k2e`, `k3e = k3 | 1`,
`k1e = k2e ^ len`, and the flag and pad words are 0.

The Japanese and the Korean disc have the same functions with words of their own. Their build always needs the disc, so
`tools/asian.py objects` writes their table from it when it is missing. It then compiles a function as for NTSC-U and
gives its blocks the words of the disc (`change_object` in `tools/dnas.py`). Only the names of the servers and of a
folder differ in the C.

**The tables of PAL and NTSC-U are the one exception to "never commit game data"** (the lead maintainer's
ruling, 2026-11-14): 1,680 words per disc that no source can produce. Nothing else from a disc
is committed: not the plaintext, not the key tables (plain data in `.text`, final as assembly:
[The key tables](#the-key-tables)), not the ciphertext.

    python3 tools/dnas_blocks.py --write                 # the PAL table, from baserom/levels/
    python3 tools/dnas_blocks.py --version us --write    # NTSC-U's, from baserom/us/levels/
    python3 tools/dnas_blocks.py --version jp --write    # Japan's, from baserom/jp/levels/ (kr: Korea's)
    python3 tools/dnas_blocks.py [--version us] --check  # the committed table is your disc's
    python3 tools/dnas_blocks.py [--version us] --list   # every block: function, number, place, length

`--write` and `--check` first check every block of the disc as above and stop on any that is
not as `tools/dnas.py` computes it, or that crosses a function boundary of the catalogue.
**Write both tables again whenever the catalogue's rows for level 39 change**
(`tools/levels.py catalogue` after a `boundaries.tsv` edit): the lines are keyed by catalogue
name, so a row that is cut or renamed moves its blocks to another key.
`tests/test_dnas.py` checks, with no disc, that both tables parse, are as `--write` writes them
and describe the same 112 blocks.

## The build step

`tools/dnas.py`, `protect_object()`, on an assembled object, before anything links it:

1. it finds every block from its stub and its two records (`b +0xC; nop`, a record whose
   `k1 ^ k2` leads to `b +0xB; nop` and a second record that agrees), and names it from the
   label the macros give it, `dnas_blk_<function>_<n>`;
2. it takes that block's line from the version's table and writes the twelve filler words and
   both records;
3. it encrypts every word of the block that carries no relocation, with `k2e`: what the
   driver's encrypt direction does at run time.

A block the assembler emitted from an `INCLUDE_ASM` function has no label and is retail's
stored words already: it is left alone. The step stops the build when a block made by the
macros has no line in the table, when a label has no whole block (a `DNAS_BEGIN` without its
`DNAS_END`, or the compiler moved code out of the block), or when `DNAS_BEGIN` names another
function than the one it is in.

Where it runs:

| Build | Where |
| --- | --- |
| a level (`tools/build_levels.py`, `tools/build.py --target level_39`) | `tools/build_text.py`, right after assembling a file, whichever assembler its line names (`@newas`, `@eeas`). `tools/level_symbols.py` then lays the protected object over retail's `.text` as it does any object: the words without relocations must be retail's stored words |
| one function (`tools/check.py`, `tools/try_in_context.py`) | on the object just compiled, before the diff: `MATCH` is against retail's stored bytes |
| NTSC-U (`tools/c_objects.py`, `tools/asm_build.py --version us --c`) | through `check.py --version us`, which takes NTSC-U's table; the function's line is under its twin's NTSC-U name (`config/us/map.tsv`). The object `c_objects.py` keeps is the protected one |

It is the same kind of step as `tools/asm_filter.py` ([build-fidelity.md](build-fidelity.md),
rule 3): it changes what the compiler emitted only in the way a tool of the original build
did, and the result is still judged by the full build's `MATCH`.

**One source for both discs.** The C names a block and never holds its words, so the first
library's functions are one source for PAL and NTSC-U like any shared code. Their stored bytes
differ between the discs, which the catalogue's identity cannot see through, so
`tools/version_map.py` pairs a protected function with the NTSC-U function in its place that
has the same blocks (same offsets and lengths, same size) and makes it a twin (`match`) when
the shared C checks MATCH there. A source file with `DNAS_BEGIN` hashes together with both
tables in `config/us/map.tsv`, so writing a table again is a change `tools/version_map.py
--check` asks to carry, like a change to the C.

## Why the stub is C plus two address loads

`include/dnas.h` has the evidence in full. In short: every block decrypts to ordinary ee-gcc
2.96 `-O2 -G0` output and the function around it is one frame; the stub always sits at a
statement boundary with nothing live in a caller-saved register across it, as around a call;
the compiler's own instructions are scheduled between the stub's argument loads in several
functions, so the flag test, the loads and the call were compiled; but the two address loads
are always an adjacent `lui`/`addiu` (an assembler `la`) where the compiler's own are split
and scheduled apart, and no compiler emits a `b` over data. So the macros are C for the test
and the call, and asm only for the two `la` and for the `b`, filler and record. This is the
fifth allowed kind of asm in `AGENTS.md` ("Matching rules"): in that one header, for these
blocks only.

## Writing a protected function

1. **Read it decrypted.**

       python3 tools/dnas_blocks.py --show func_L39_004B4620

   prints the function's words with its blocks decrypted and marked: each stub, the filler and
   records, and `block N` on the words the C between the macros must compile to (`relocated`
   on the ones stored as they are). Its `.s` under `asm/` shows the ciphertext, which decodes
   as nonsense (MMI, VU0, `syscall`): ignore it.

2. **Write the C** in the function's file. The file's prelude includes the header and declares
   its library's driver once:

       #include "common.h"
       #include "dnas.h"

       /* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
       extern void func_L39_004BD350(s32, s32, s32, u32);

   and the function puts the macros where retail has the stubs:

       /* localdecomp:start func_L39_004B4620 */
       extern u8 D_L39_00464634;

       s32 func_L39_004B4620(u8 *a0) {
           DNAS_BEGIN(func_L39_004B4620, 0, func_L39_004BD350);
           D_L39_00464634 = *a0;
           DNAS_END(func_L39_004B4620, 0, func_L39_004BD350);
           return 1;
       }
       /* localdecomp:end func_L39_004B4620 */

   - The first argument is the function's own name, the second the block's number
     (`--show` prints both), the third the driver the stub calls (`jal` in the stub:
     `func_L39_004BD350` or `func_L39_004F7890`).
   - What retail does before the first stub goes before `DNAS_BEGIN` (a local initialised in
     the prologue, `s32 ret = -1;`), what it does after the second call goes after `DNAS_END`
     (`return ret;`).
   - A block with no second call (the allocator's, `--show` prints no `jal` after record 2)
     ends with `DNAS_END_ONCE(function, n);`.
   - Text stored inside a block (`--show` prints `b`, `nop`, two zero words, words that decode
     as nonsense, then a `lui`/`addiu` of their address) is `DNAS_STRING("the text")`, used
     where the code uses the address: `func_L39_004B5958(DNAS_STRING("recursive call."));`.
     Where retail loads the address before the instructions that compute where it is stored,
     give it a local first (`name = DNAS_STRING(" in _sce_dnas_free():"); D_L39_003E43EC =
     name;`). Read the text from the words (little-endian, up to the first zero byte). One
     string literal, text only: "Text inside a block" below has its limits.
   - Binary data stored the same way (the two certificate blocks' DER tables) is
     `DNAS_BYTES(var, bytes...)`, which loads the table's address into a variable: "Binary
     tables inside a block" below.
   - A branch out of a block (an early exit to after the second record) is a `goto` to a label
     after `DNAS_END`/`DNAS_END_ONCE`; the allocator's functions end with their unlock as
     `do { func_00126280(D_L39_003E4398); } while (0);`, which keeps it a call (2.96 makes a
     bare last call a sibling call). `func_L39_004B7748` and `func_L39_004B7A80` show both.
   - The allocator's `abort()` (a loop of five `nop`s, a `b` back and a `nop`) is an empty
     infinite loop, `for (;;) { }`: Sony's 2.96 pads every short loop to six instructions
     itself (`func_L39_004B5F68`; the same in Sony's 2.9 code in the core, `func_0012DA60`).
   - Never write the fifteen words, the record or a label in the C, and never copy the
     macros: the header is the only place for them (`tests/test_dnas.py` checks it).

3. **Check it** on both discs, as any level function:

       python3 tools/check.py FILE.c func_L39_004B4620
       python3 tools/check.py --version us FILE.c func_L39_004B4620

   `MATCH` means the compiled function, protected with that disc's words, equals retail's
   stored bytes. When it does not match, the listing shows both sides with their blocks
   decrypted (`**` marks a word whose stored form differs), and a `note:` says when your block
   has another length or place than retail's: fix the code before the block first, then the
   block.

4. The file's flags are the library's, `@ee296 ... -O2 -G0` with the assembler its line names.
   A protected function in a file with other flags (`@ee29`) belongs to a file of its own that
   starts at it, like any code built with other flags ([build-fidelity.md](build-fidelity.md),
   rule 1).

5. Then the full build of level 39, as for any match: the function counts when it says `MATCH`.

## Text inside a block

30 blocks hold text the code beside them reads: the allocator's messages (`recursive call.`,
`out of memory.`), the HTTP client's strings, the DNAS servers' names. It is stored where it is
used so that it is encrypted with the code: `b` over it with a `nop` in the delay slot, two zero
words, the text and its NUL, zero bytes up to the next 8-byte boundary, a `nop`, then an
adjacent `lui`/`addiu` of the text's address into the register the code uses.
`DNAS_STRING("text")` in `include/dnas.h` is that sequence as one asm statement whose value is
the address. The lead maintainer allowed it on 2026-11-14, after two independent reviews.

The evidence (both discs, all 112 blocks decrypted):

- **All 65 text sites have exactly that sequence**, in the 30 blocks with text, in 15 functions
  of both libraries; NTSC-U has the same 65 at its own addresses, the texts differing only in
  `eu`/`us` in the server names. Level 39 has the sequence nowhere outside a block. (Counted as:
  a `b` inside a decrypted block whose target is followed by an adjacent `lui`/`addiu` loading
  an address inside the words it jumps over is a site, 77 of them in 32 blocks; a site is text
  when its bytes are printable up to a NUL and zero after it, 65; the other 12 are the binary
  tables of the two DER blocks below. A count of 70 counts five of those tables as text,
  because they happen to end in a zero byte and zero padding.)
- **The address load is asm.** 2.96 writes its own address loads as `%hi`/`%lo`, splits and
  schedules them (often lifting the `lui` into the prologue) and fills a following `jal`'s delay
  slot with the `addiu`; retail's text loads are never split, and 21 of the 22 followed by a
  `jal` leave its slot a `nop` (the 22nd has an unrelated `move`).
- **The text is not compiled data.** 2.96 keeps one copy of a literal per file; retail stores
  the text again at each use (`modified (page-) pointer.` four times in two functions,
  `debug_fermat/ng/busy` twice in one block). No C form puts data inline behind a branch; on
  `func_L39_004B7A80` (`free`):

  | Wording of its two texts | PAL (`@eeas` / SN's) | NTSC-U (`@eeas` / SN's) |
  | --- | --- | --- |
  | `DNAS_STRING` as committed | MATCH / MATCH | MATCH / MATCH |
  | a string literal, a file-scope array, a named extern at the text's address, a `section(".text")` array | 67 / 67 diff | 68 / 68 diff |
  | the `b` and the text in asm, the address taken in C | 43 / 43 | 43 / 43 |
  | the macro stored straight into the global (`D = DNAS_STRING(...)`) | 32 / 32 | 32 / 32 |
  | the macro without `volatile` | 33 / 33 | 33 / 33 |
  | the macro without `.set noreorder` | 39 / 63 | 39 / 63 |

  The first four leave the text outside the block, which shrinks (`check.py` notes "0x7C bytes
  here, 0xD4 in retail").
- **`volatile`** because the asm puts a branch and data in the instruction stream: without it
  the compiler may move, merge or drop it. **`.set noreorder`** (inside `.set push`/`.set pop`)
  because Sony's assembler would otherwise move the instruction before the `b` into its delay
  slot and the `addiu` into the delay slot of a following `jal`; retail has neither. It acts
  only on the asm's own instructions.
- The code around each site is the compiler's code around an opaque `asm volatile`: in
  `func_L39_004D6488`'s `switch` the cases branch to the text's `b` and the `.p2align 3` before
  the next case label gives the `nop` before it.

The text's words carry no relocation, so the build step encrypts them with the rest of the
block, and the object has no data section of its own ([levels.md](levels.md)'s limit holds).
`.align 3` is relative to the file's `.text`, whose functions start 8-aligned as retail's do.

**Its limits** (`tests/test_dnas.py` checks the first and the third):

- only between a block's `DNAS_BEGIN` and its `DNAS_END`/`DNAS_END_ONCE`, in level 39's
  sources, and only where the decrypted block (`--show`) has the sequence;
- the text is the one retail stores there, read from the words;
- exactly one string literal: `DNAS_STRING("CONN" "ECT ")` would store `CONN\0ECT \0` (the
  assembler ends each part with its own NUL), and a macro name is stringized, not expanded;
  no `%` in the text (a format character in an asm with operands; no retail text has one);
  C escapes such as `\r\n` are fine;
- text only: never binary data. The two DER blocks' tables have the same envelope but are not
  text, and one (the 172 bytes at PAL `0x4B839C`) has no NUL at all, which `.asciz` cannot give.
  They are `DNAS_BYTES`'s (below).

## Binary tables inside a block

Two blocks hold binary tables in `DNAS_STRING`'s envelope: the certificate setup
`func_L39_004B8208` and the certificate check `func_L39_004BAA78` (the callback the first installs),
six tables each. They are the DER objects the code hands to OpenSSL's decoders: X.509 names (78 to
172 bytes: Sony's DNAS CA, a test root, three VeriSign classes, RSA's secure server CA) in the
first, the matching RSA public keys (94 to 294 bytes) in the second. Each function stores the six
addresses into the same six-entry table (`D_L39_004646F8`, 0x14 bytes an entry: name, its
length, key, its length, the decoded object). The envelope is the text one word for word: a `b`
over the data with a `nop` in its slot, two zero words, the DER object, zero bytes up to the next
8-byte boundary, a `nop`, then an adjacent `lui`/`addiu` of the data's address. The bytes are no
text: the object's own header gives its length, nothing after it is part of it, and the 172-byte
name ends on the boundary with no zero after it. NTSC-U stores the same twelve tables.

`DNAS_BYTES(var, bytes...)` in `include/dnas.h` (allowed by the maintainer on 2026-11-28) is that
sequence as one asm statement that loads the table's address into `var`:

    DNAS_BEGIN(func_L39_004B8208, 0, func_L39_004BD350);
    DNAS_BYTES(t,
        0x30, 0x81, 0xA9, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x4A, 0x50,
        ...
        0x69, 0x2E, 0x73, 0x6F, 0x6E, 0x79, 0x2E, 0x63, 0x6F, 0x2E, 0x6A, 0x70
    );
    D_L39_004646F8[0].name = t;

- **Why not C data.** For the same reasons as the text: no C form puts data inline in `.text`
  behind a branch, inside the block, where it is encrypted with the code. A C array is the
  file's data, outside the block, and the block is then shorter than retail's (`check.py` notes
  the length). The address load is the same adjacent `lui`/`addiu` as at every text site.
- **Why a variable, not a value.** Each of the six tables is stored right after its address is
  loaded, and retail loads all six into one register (`$v1` in `func_L39_004B8208`, `$v0` in
  `func_L39_004BAA78`). A macro with a value of its own, as `DNAS_STRING` has, makes a new
  short-lived register at each site, and the allocator gives a register born in the instruction
  after another one dies a different one (`local-alloc.c` keeps them apart for the second
  scheduling pass): in `func_L39_004B8208` tables 0, 2 and 4 then come out in `$a0` (9 diff). One
  variable written six times is one register for the six, as retail has it.
- **Its limits** (`tests/test_dnas.py` checks them): only in level 39's sources, only between a
  block's `DNAS_BEGIN` and its `DNAS_END`/`DNAS_END_ONCE`, only where the decrypted block has
  this sequence around binary data; the first argument a variable, the others integer constants
  from 0 to 0xFF, exactly the DER object retail stores there (not its padding). Read the bytes
  from `--show`'s words (little-endian) up to the length the DER header gives.

Both functions written with it check `MATCH` on both discs and build to `MATCH` in level 39.

## The key tables

Each library has one key table in `.text`, where the catalogue has a function:

| Library | PAL | NTSC-U |
| --- | --- | --- |
| first (driver `func_L39_004BD350`) | `func_L39_004BE388`, 2,220 bytes | `func_L39_004BE188`, same layout, that disc's ids |
| second (driver `func_L39_004F7890`) | `func_L39_00509558`, 2,208 bytes | `func_L39_00509358`, the same bytes |

A table is a count, then `count` pairs (key id, offset of its entry), sorted by key id, then the
entries: the block's offset in its object file's `.text`, a number `n`, and the `n` offsets (in
that object too) of the words the cipher leaves alone, in the order the assembler wrote the
object's relocations. The library's C reads them as data
(`func_L39_004BD428` and `func_L39_004F7968` search them). They are not functions:

- no code: no call, jump or branch of either library goes into them (the only words that decode
  as branches toward them are encrypted words and stub filler);
- the ids are the blocks' `k3` with the direction bit clear, which Sony's tool drew at random
  (the words of [the tables above](#what-a-build-cannot-compute-the-tables)), and the offsets are
  positions in the library's object files before the link (five of the 101 entries match no block
  of the program). None of that is in any source.

So they are not C, and the build cannot make them: their words would have to be committed, which
the "never commit game data" rule forbids. They are final as assembly, with their own macro:

    DNAS_KEY_TABLE("asm/levels", func_L39_004BE388);

`DNAS_KEY_TABLE` (`include/dnas.h`) assembles the table's `.s` as `ASM_FUNC` does. The
`.s` is not committed: `tools/setup_asm.py` makes it from your own disc, as it makes every other
`.s`, and moves it with the `ASM_FUNC` and `LINKER_REMNANT` ones. Only the macro's line is in the
repository. `tools/progress.py` counts both tables as final on both discs (NTSC-U's
`func_L39_004BE188` too, although its bytes differ: it is that disc's table, in the same
place), `tools/todo.py` no longer lists them and localdecomp refuses to save C for them. They
are not functions to match: don't try.

## What is not covered yet

- The one first stub with a compiler instruction between its `jal` and its `b`
  (`func_L39_004B6108`'s second block at 0x4B61E8).
- The block of length 0 (`func_L39_004D9508`): the macros compile to it, no function with it
  is matched yet.
