# Docs

Every doc of this repository, by folder. New here? Read [building.md](build/building.md), then
[CONTRIBUTING.md](../CONTRIBUTING.md) and the [workflow](wiki/Workflow.md).

## build/: build and check the match

| Doc | What it covers |
|---|---|
| [building.md](build/building.md) | Setup, the build, the levels, the progress table and the tools |
| [versions.md](build/versions.md) | PAL and NTSC-U: one source checked against both discs |
| [asian-versions.md](build/asian-versions.md) | The Japanese and Korean discs: how they are built from the same source and what is left |
| [targets.md](build/targets.md) | The three core programs, their layout and their tables |
| [data-in-c.md](build/data-in-c.md) | The initialised data in C, and how it is counted on each disc |
| [levels.md](build/levels.md) | The 49 level programs, how they are built and counted |
| [dnas.md](build/dnas.md) | Level 39's encrypted DNAS blocks: the cipher, the tables of random words, the build step, how to write a protected function |
| [globals.md](build/globals.md) | Each program's `$gp` and how C names globals |
| [build-fidelity.md](build/build-fidelity.md) | What the build reproduces of retail's toolchain, and the rules that keep it honest |
| [trailing-padding.md](build/trailing-padding.md) | Zero words after functions and `TEXT_PADDING` |
| [return-types.md](build/return-types.md) | Definitions against declarations: the return-type check for a linked port (report only) |

## contributing/: write and review code

| Doc | What it covers |
|---|---|
| [names.md](contributing/names.md) | How symbols get readable names |
| [style.md](contributing/style.md) | How the code and its comments look |
| [refactor.md](contributing/refactor.md) | How to clean up a file without changing its bytes |
| [includes.md](contributing/includes.md) | What belongs in which header |
| [reviewing.md](contributing/reviewing.md) | What a review checks |
| [permuter.md](contributing/permuter.md) | Using decomp-permuter |
| [large-function-families.md](contributing/large-function-families.md) | Per-level copies of large functions: match one, port it to the rest |
| [sister-twins.md](contributing/sister-twins.md) | Functions still in assembly that a sister decompilation already has in C (`tools/sister_twins.py`) |
| [cross-game-index.md](contributing/cross-game-index.md) | The same routine in any game, matched or not, with a score per fingerprint (`tools/xgame_index.py`) |

## game/: how the game works

Start with the [overview](game/README.md) or the [tour](game/tour.md). There is a page for each system, one for each level in
[levels/](game/levels/README.md) and a list of all functions by folder in [code/](game/code/README.md).

| Doc | What it covers |
|---|---|
| [conventions.md](game/conventions.md) | The words and marks that comments use |
| [architecture.md](game/architecture.md) | The programs, the frame and how a level is loaded |
| [data-structures.md](game/data-structures.md) | Where each struct is |
| [original_bugs.md](game/original_bugs.md) | Mistakes of the original game that the code keeps |
| [cheats.md](game/cheats.md) | The cheats, the button codes and the passwords |
| [cut-content.md](game/cut-content.md) | What was cut and is still in the code or data |
| [beta-disc.md](game/beta-disc.md) | The July 2004 beta disc |
| [protected-values.md](game/protected-values.md) | Scrambled game-state values in levels 39-53 |

## research/: open questions and the other games

| Doc | What it covers |
|---|---|
| [raw-offsets.md](research/raw-offsets.md) | Raw offsets that are left in the source, and why |
| [asian-discs.md](research/asian-discs.md) | The Japanese and Korean discs: how much of their code is the same, and what they fixed |
| [shared-with-rac2.md](research/shared-with-rac2.md) | What is the same in RAC2, the particles most of all |

## research/us/: NTSC-U notes (US addresses)

| Doc | What it covers |
|---|---|
| [targets.md](research/us/targets.md) | The executables the US repository builds |
| [boot_elf.md](research/us/boot_elf.md), [i5bootn.md](research/us/i5bootn.md) | The main executable and the loader |
| [source_files.md](research/us/source_files.md) | Source files |
| [shared_code_findings.md](research/us/shared_code_findings.md) | Code shared between executables and overlays |
| [compiler_matrix_findings.md](research/us/compiler_matrix_findings.md), [compiler_matrix_i5bootn.md](research/us/compiler_matrix_i5bootn.md) | Compiler and flag matrix |
| [full_match_roadmap.md](research/us/full_match_roadmap.md) | Road to 100%: blockers and plan |
| [permuter_todo.md](research/us/permuter_todo.md) | decomp-permuter worklist |

## history/

| Doc | What it covers |
|---|---|
| [porting-from-us.md](history/porting-from-us.md) | How this tree was made from the US decompilation |

## wiki/: the GitHub wiki

The pages in [wiki/](wiki/Home.md) are published to the GitHub wiki by `.github/workflows/wiki-sync.yml`, so they
stay in this folder: [Setup](wiki/Setup.md), [Workflow](wiki/Workflow.md), [Matching patterns](wiki/Matching-Patterns.md), [Matching lessons](contributing/LESSONS.md),
[Cross-repository resources](wiki/Cross-Repository-Resources.md), [Tools](wiki/Tools.md),
[Toolchain and build](wiki/Toolchain-and-Build.md), [Pull requests](wiki/Pull-Requests.md), [Credits](wiki/Credits.md).
