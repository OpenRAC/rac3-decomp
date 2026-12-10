# Third-party notices

The repository is split-licensed ([LICENSE](LICENSE) is the GPL-3.0 the project's own work
carries; [LEGAL.md](LEGAL.md) says what that covers and what it does not). The following parts keep
their own licence or come from another project.

## rac3-uya-decomp (the US decompilation)

This repository was made from [rac3-uya-decomp](https://github.com/OpenRAC/rac3-uya-decomp), the
decompilation of the NTSC-U version (`SCUS-97353`), at

- branch `cleanup/restructure` (pull request #59 there), commit
  `13cf5c592de88ca8f76e22d81f1684d9c06f8f58` (2026-10-20),

which is licensed under the GNU General Public License version 3, as this repository is.
From it come:

- the tools in `tools/` and `tests/` (adapted to PAL; `tools/port_from_us.py`,
  `tools/port_verify.py`, `tools/resolve_symbols.py` and the rewritten `tools/progress.py` are
  new), `include/`, the linker scripts and splat configurations (with PAL addresses), the
  Makefile, the GitHub workflow, the wiki sources in `docs/wiki/` and the research notes in
  `docs/research/us/`;
- the C in `src/` of every function whose PAL bytes equal the US ones, with its names moved to
  PAL addresses (docs/history/porting-from-us.md), and the drafts in `nonmatching/` marked "US draft".

[CREDITS.md](CREDITS.md) names its contributors.

## open-rac-engine

[open-rac-engine](https://github.com/manstie/open-rac-engine), a character controller for Ratchet
with reverse-engineering notes on R&C3 PAL and UYA NTSC-U, licensed under the GNU General Public
License version 3 or later, read at commit `c9306a5ccedfc29f5bfa930666f5f51600e4b282`
(2026-11-06). Facts come from it, no code:

- the names in `config/names.tsv` whose source is open-rac-engine ([docs/contributing/names.md](docs/contributing/names.md),
  "Sources");
- the field layouts and state numbers in `include/structs/` and `include/enums/`;
- what `I5BOOTN.ELF`'s payload is ([docs/build/targets.md](docs/build/targets.md)), checked again here.

## Horizon Private Server

[Horizon Private Server](https://github.com/Horizon-Private-Server), the online revival of
*Up Your Arsenal* and *Deadlocked*, publishes reverse-engineered game headers for them, libuya and
libdl (MIT, © 2021 Daniel Gerendasy). Facts come from them, no code:

- open-rac-engine seeded part of its symbol tables and moby layouts from them (its README), so
  some of the names and layouts above trace back to Horizon;
- the names of the moby fields at 0x30-0x32 (`update_dist`, `drawn`, `draw_dist`) in
  `src/levels/shared/L01_002F7800.c` and `src/levels/shared/L01_0035E450.c`.

## GCC runtime library (libgcc)

`src/libgcc/` (except its README.md), `src/i5bootn/libgcc/` and `src/boot_elf/core/libgcc/` hold
source from GCC 2.95.2's libgcc, copyright the Free Software Foundation, Inc., under the GNU
General Public License version 2 or later with the libgcc runtime exception, as each file's header
states.

## Patches to other projects

`tools/decomp-permuter-aligned-scorer.patch` and `tools/decomp-permuter-asm-passes.patch` are
changes to [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (Simon Lindholm),
applied to a separate checkout of it; they are offered under decomp-permuter's own licence.

## Tools used, not redistributed

splat, spimdisasm, rabbitizer, objdiff, asm-differ, pyelftools, Capstone, NumPy, Wrench and wibo
are installed or downloaded separately under their own licences (`tools/requirements.txt`,
docs/wiki/Setup.md). The SN Systems and Sony compilers are proprietary and are never included.

## OpenSSL 0.9.x

The SHA1_Update implementation in `src/levels/39_multiplayer_menu/L39_004ECE38.c` and its
retained historical draft in `nonmatching/levels/func_L39_004ED888.c` are derived from OpenSSL 0.9.x.
This product includes software developed by the OpenSSL Project for use in
the OpenSSL Toolkit (https://www.openssl.org/). This product includes
cryptographic software written by Eric Young (eay@cryptsoft.com).
See [the OpenSSL and original SSLeay licenses](docs/licenses/openssl-0.9.6.txt).
