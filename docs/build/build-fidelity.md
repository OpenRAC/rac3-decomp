# Build fidelity

What "matched" means here and the rules that keep the build honest. They are rac1-decomp's
(its `docs/build/build-fidelity.md`), applied to this repository.

## What "matched" means

A function is matched when its C in `src/` builds, through `tools/build.py` (or the Makefile),
into the bytes retail has at its address, and the whole program still links byte for byte: the
build prints `MATCH` with the program's SHA-1. `tools/port_verify.py` and `tools/check.py`
compare single functions; neither replaces the full build. The full build reuses the objects of
an earlier run whose inputs it has not changed ([incremental.md](incremental.md)); its output is
byte for byte that of a build with `--no-cache`.

## The rules

1. **Flags apply to whole files.** `config/<program>/text_parts.txt` has one line per source file
   (`tests/test_tools.py` and `tools/pr_check.py` check it). A function that needs options its
   neighbours do not was in another object in retail or is not matched yet: it stays
   `INCLUDE_ASM`. The US project matched many functions with a flag range of their own (a
   "single-function override", or `@ps2as` for one function); those are not carried here as
   matched. Their US C is in `nonmatching/<program>/` as a draft (docs/history/porting-from-us.md).
2. **Library code is its own files.** Sony's library code was compiled by Sony with Sony's ee-gcc
   2.9-ee-991111, separately from the game: a run of such functions is a file of its own with
   `@ee29` flags, and libgcc's members are rebuilt from GCC's own source (src/libgcc/README.md).
   The boot timer and its neighbours use the [991111-01 revision](ee29-01.md) for their whole file.
   Its Windows `cc1` runs from a copy with one missing bounds check added (`tools/ee29.py`,
   `fixed_cc1`): as shipped it read past an array, so a loop's code could depend on the host's
   heap; the copy gives what Windows, and so retail, has.
   Level 39's DNAS2 library is Sony's ee-gcc 2.96-ee-001003-1 (`@ee296`). Sony assembled its
   objects with its own assembler, ee-as 2.10-ee-001003-1: `@eeas` on the file's line
   (tools/eeas.py) assembles the file with it instead of with one of SN's. Like any flag, it
   applies to the whole file.
   The binary is patched first (`python3 tools/eeas.py --patch`): as shipped it moves macro
   expansions with an overlapping `memcpy`, so its output depended on the machine's glibc, CPU and
   locale; the patch makes that copy the forward copy retail's objects have (docs/wiki/
   Toolchain-and-Build.md, `@eeas`).
3. **No step may change what the compiler emitted**, except what retail's assembler or linker did
   to that code. The steps that do this are the US project's (`tools/asm_filter.py`: the
   short-loop and divide padding of SN's assembler, `sq`/`lq` saves of `$ra` for the functions in
   `sq_ra_funcs.txt`), documented in docs/wiki/Toolchain-and-Build.md. They are SN's, so a file
   compiled by Sony's compilers (`@ee29`, `@ee296`) or assembled by Sony's assembler (`@eeas`)
   skips them. One more tool of the original build ran on compiled code: Sony's protection of
   its DNAS library, which encrypted 112 blocks of level 39's library objects before they were
   linked. `tools/dnas.py` does the same to our objects ([dnas.md](dnas.md)): it writes each
   block's random words from the version's table and encrypts the block's words that carry no
   relocation. It touches only blocks the C marks with `include/dnas.h`'s macros, in
   `build_text.py`, `check.py` and the NTSC-U objects alike.
4. **Assembly blocks are not compiled code.** In an `@ps2as` file, an `INCLUDE_ASM` /
   `ASM_FUNC` / `LINKER_REMNANT` block is assembled with GNU as, as its own slice (SN's Ps2EeAs
   cannot read the GNU assembler macros the `.s` files use). The bytes are the
   `.s` file's either way; when the function becomes C, it is compiled with its file's flags.
5. **A function that only matches through a new transform or a new flag range is not matched.**
   Leave it in `nonmatching/` and write down what differs.

## Choosing a file's flags

A file's flags are the ones that make its C match. For a file carried from the US project, they
are the flags of the US non-override range the file's functions sat in; a US file whose ranges
changed inside it was split where they change (at an 8-aligned function, since an object's code
starts 8-aligned). Moving a file boundary, or giving a whole file other flags because more of its
functions match with them, is allowed; giving one function its own flags is not. Code in the middle of
a file that matches only with other flags than the C on both sides of it may become a file of its own,
cut on both sides, when that file starts and ends on 8-aligned functions as an object's code does: the
original compiled each file with one set of flags, so such code was a file of its own (the maintainer,
2026-11-19).

A file boundary can change `@ee296` code even when both sides have the same flags. With exceptions
off, Sony's 2.96 cc1 marks every function it has compiled as one that cannot throw
(`nothrow_function_p`, `TREE_NOTHROW`), so a later call to it in the same file carries a
`REG_EH_REGION` note. reorg's liveness scan of a branch's other path (`find_dead_or_set_registers`)
reads past such a call, and stops at any other call, which `can_throw` reports as able to throw. A
call to a function of another file, or to one still in `INCLUDE_ASM`, therefore keeps more
registers live there, and a delay slot the original fills plainly is annulled or left empty in ours
(`beql` for `beqz`). When a 2.96 function differs only that way and that path starts with a call to
a C function before it, the two were one file: `src/mp_core/xml/parse.c`, `src/mp_core/rt/keys.c`, `src/mp_core/dme/block_pool.c`, `src/mp_core/dme/object.c`,
`src/mp_core/peer/stream_type.c`, `src/mp_core/peer/state.c` and `src/mp_core/medius/store_login_endpoint.c` in mp_core. The flags of a file that holds only `INCLUDE_ASM`
blocks are a guess, so such a file between two 2.96 files can be one of them.
