# Contributing

Thanks for helping. The guide is in [docs/wiki/](docs/wiki) and [AGENTS.md](AGENTS.md). The short
version:

1. **Set up** the SN ee-gcc 2.95.3 v1.36 toolchain, Sony's ee-gcc 2.9-ee-991111 and your own
   programs in `baserom/` ([building.md](docs/build/building.md), [Setup](docs/wiki/Setup.md)).
2. **Match** a function with `tools/check.py`, using its file's flags
   ([Workflow](docs/wiki/Workflow.md), [Matching patterns](docs/wiki/Matching-Patterns.md); read the short [matching lessons](docs/contributing/LESSONS.md) first). Many
   functions have a US draft in `nonmatching/` to start from.
3. **Check** with `python3 tests/check_repository.py`, `python3 -m unittest discover -s tests` and a
   full build that prints `MATCH` for every program.
4. **Open one pull request** against `master` from a branch of your fork, and keep adding
   clustered commits to it (NTSC-U: 10+ functions per commit, about 20+ per pull request; PAL: a
   single match is fine) instead of opening one per small set of matches
   ([Pull requests](docs/wiki/Pull-Requests.md), AGENTS.md "Pull requests: batch your matches").

## Rules

- **Sources.** Use the retail programs of your own disc, SDK library *binaries*, open-source code
  under its licence, public decompilations and tools, and public hardware documentation. Never use
  Sony's SDK source, samples or headers, or leaked or NDA material, not even as a reference. If a
  function looks like SDK sample code, decode it from the assembly. AGENTS.md has the full rule.
- **Never commit game data**: the retail programs, level overlays, disc images, the generated `asm/`,
  build output, or the proprietary toolchains. They stay in ignored places. (The one exception is
  the pair of tables `config/levels/dnas_blocks.tsv` and `config/us/levels/dnas_blocks.tsv`:
  random words of level 39's protected DNAS blocks that no source can produce, docs/build/dnas.md.)
- **Never post game data either**, not in an issue, a pull request, the Discord or anywhere else,
  including files a tool generated from your own copy of the disc. Describe what you see in words;
  a note about a function's behaviour or a screenshot of a disassembly is welcome, retail bytes are
  not. This is the rule the whole project rests on ([LEGAL.md](LEGAL.md)).
- Plain C. No inline assembly for ordinary instructions (asm only for `__asm__(".extern X, N")` size hints and for VU0 macro-mode/COP2 code the compiler cannot emit, AGENTS.md), `volatile` only on named hardware/IOP/DMA memory, no register pins, no hand-written `#define` aliases, no hardcoded addresses (except EE hardware registers (`0x1000xxxx`) and the scratchpad (`0x70000000`), read and written as `*(volatile u32 *)0x10000800`: AGENTS.md), no tricks to defeat the compiler. A function that needs one stays a near miss.
- The full build must match byte for byte; a function that only compiles to the right bytes on its
  own is not matched.
- One flag set per source file; no per-function flags ([BUILD_FIDELITY](docs/build/build-fidelity.md)).
- Variables in `src/` are always `extern`, never defined. Only the made files in `src/data/` define them
  ([data-in-c.md](docs/build/data-in-c.md)).
- Conventional commit subjects (`feat(levels):`, `fix(tools):`, `docs:`, ...) with a body that says
  what changed and what you verified.

## Working with other people

A decompilation is a big job: thousands of functions, each of which has to come out as exactly the
same bytes as the original. Nobody finishes that alone, and nobody is competing for a prize. When
another project figures out a function, it is not a point lost for us: it is one more piece of the
game that all of us now understand. So:

- **Disagree kindly.** Projects make different choices, and that is fine. Argue about the code,
  never about the person.
- **Credit what you reuse.** If you learned something from another project, a file or a function,
  say so in the source and in the commit, and name its licence
  ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).
- **Share what you find.** A symbol name, a structure, a compiler quirk: it helps everyone, whichever
  release or approach they work on.
- **Welcome newcomers.** Every one of us started out not knowing how any of this works. Reviewing,
  documenting function behaviour and improving the tooling all help, not just writing matches.
- **Be patient with people's work.** A pull request is someone's evening. Review it when you can,
  say why something does not match, and expect the same back.

## Coordinating work

So that two people (or their agents) don't match the same functions, matching work is coordinated
in the pinned issue [#3, Contributor coordination](https://github.com/OpenRAC/rac3-decomp/issues/3).
Before you start, add **one** comment there with the scope you're working on: a level, a shared
source file such as `src/levels/shared/hero/hero_joint_and_point_effects.c`, or a directory. Keep that comment up to date
as your scope changes, and remove a scope when it reaches `master` or you drop it. Read the other
comments first and pick something nobody holds. The issue is a noticeboard, not a record of finished
work: `master` is the source of truth.

## AI-assisted contributions

Tools that write code with a model's help are welcome here; several of the OpenRAC projects use
them, and AGENTS.md is written for them too. Two things follow from that:

- **You are responsible for what you contribute.** A pull request written with an AI is yours, the
  same as one written by hand: it has to match retail, it has to follow the rules above, and you
  have to be able to explain it.
- **The rules do not relax for generated code.** It is still your contribution, and the sourcing
  rules apply to it exactly as they apply to anything else.

## Questions, or a problem

The [OpenRAC Discord](https://discord.gg/Sfd2B54PDG) is open to everyone, and `info@openrac.dev`
reaches the maintainers privately. If you have a question, run into build issues, or want to
collaborate, either works. Please do not open a public issue to report a problem with someone; write
instead.
