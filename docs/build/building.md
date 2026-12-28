# Building and checking

You need your own disc. No game data is in this repository ([LEGAL.md](../../LEGAL.md)).

## Setup

You need Python 3, [wibo](https://github.com/decompals/wibo) on Linux and macOS (Windows runs the compiler
directly), and two compilers: the SN Systems ee-gcc 2.95.3 v1.36 and Sony's ee-gcc 2.9-ee-991111 with
the [991111-01 C compiler](ee29-01.md) in its folder. [Setup](../wiki/Setup.md) has every step for both systems.

Put the disc image in `baserom/SCES_524.56.iso`, and `boot_elf.elf`, `frontbin.elf` and `i5bootn.elf` from it
in `baserom/` (the [README](../../README.md#quick-setup) has the commands). Then:

```sh
python3 -m venv venv && venv/bin/pip install -r tools/requirements.txt
python3 tools/setup_asm.py --target all
```

## Core programs

```sh
python3 tools/build.py --target all -j 8 --toolchain <SN ee-gcc dir> --runner <wibo> --ee29 <2.9-ee dir>
```

It builds each core program and compares it with the disc's: each must print `MATCH`
([targets.md](targets.md)).

## Levels

```sh
python3 tools/levels.py dump      # baserom/levels/<NN_name>.elf, from the disc image
python3 tools/build_levels.py --setup -P 8 -j 4 --toolchain <SN ee-gcc dir> --runner <wibo> --ee29 <2.9-ee dir>
```

It builds the 49 levels and compares each with the disc ([levels.md](levels.md)).

## NTSC-U

`TOOLCHAINS=<dir> JOBS=<n> sh tools/carry_us.sh` checks the same source against the NTSC-U disc
([versions.md](versions.md)).

## Data

`tools/data_in_c.py verify` compares the initialised data in `src/data/` with the disc
([data-in-c.md](data-in-c.md)).

## Progress

`python3 tools/progress.py` prints the functions in C by program. With `--write` it writes
`progress/report.json`, and with `--version us` the NTSC-U report. Both reports need no disc: they
are made from `src/` and from tables in `config/` and `progress/`.

## Checks without a disc

```sh
python3 -m unittest discover -s tests
python3 tests/check_repository.py
```
