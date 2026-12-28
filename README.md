<p align="center">
  <a href="https://openrac.dev/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="docs/assets/openrac-logo-dark.svg">
      <img src="docs/assets/openrac-logo-light.svg" alt="OpenRAC" width="360">
    </picture>
  </a>
</p>

<h3 align="center">Ratchet &amp; Clank: Up Your Arsenal decompilation project</h3>

<p align="center">
  <a href="https://bytematch.dev/OpenRAC/rac3-decomp"><img src="https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Code&measure=matched_code_percent" alt="Code matched"></a>
  <a href="https://ci.openrac.dev/repos/6"><img src="https://ci.openrac.dev/api/v1/badges/6/status.svg?branch=master" alt="CI"></a>
  <a href="https://openrac.dev/"><img src="https://img.shields.io/badge/website-openrac.dev-e8a317" alt="openrac.dev"></a>
  <a href="https://discord.gg/Sfd2B54PDG"><img src="https://img.shields.io/badge/Discord-join%20us-5865F2?logo=discord&logoColor=white" alt="Discord"></a>
</p>

<p align="center">
  A matching decompilation of <i>Ratchet &amp; Clank: Up Your Arsenal</i> (2004) for PlayStation 2.<br>
  Four core programs, the multiplayer program included, and 49 levels (51 on NTSC-U).
</p>

> [!IMPORTANT]
> **rac3-decomp has moved to [git.openrac.dev](https://git.openrac.dev/OpenRAC/rac3-decomp)**
>
> - **This GitHub repository** stays up to date, but it is a read-only mirror
> - **Pull requests:** [sign in](https://git.openrac.dev/user/login) with your Discord or GitHub account

> [!WARNING]
> This repository has no game data, executables, disc images or proprietary toolchains.
> You need your own copy of the game. Read [LEGAL.md](LEGAL.md) before contributing.

## Progress

Progress is tracked on [ByteMatch](https://bytematch.dev/OpenRAC/rac3-decomp), one badge per version below.
`python3 tools/progress.py` prints the counts by program; how they are made is in [docs/build/building.md](docs/build/building.md).
The initialised data is counted for each disc too: [docs/build/data-in-c.md](docs/build/data-in-c.md).

The [multiplayer program](docs/build/targets.md#pal-multiplayer-program) inside the loader has its own build target, `mp_core`. Both reports count it as a core program.

## Supported versions

| Release | Region | Disc | Code | Data | Notes |
| --- | --- | --- | --- | --- | --- |
| v1.00 | PAL (Europe and Australia) | `SCES-524.56` | [![Code](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac3-decomp) | [![Data](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Data&measure=matched_data_percent)](https://bytematch.dev/OpenRAC/rac3-decomp) | Primary version |
| v1.00 | NTSC-U | `SCUS-973.53` | [![Code](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Code&measure=matched_code_percent&version=SCUS_973.53)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCUS_973.53) | [![Data](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Data&measure=matched_data_percent&version=SCUS_973.53)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCUS_973.53) | Shares the PAL C source |
| v1.03 | Japan | `SCPS-150.84` | [![Code](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Code&measure=matched_code_percent&version=SCPS_150.84)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCPS_150.84) | [![Data](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Data&measure=matched_data_percent&version=SCPS_150.84)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCPS_150.84) | [Built on NTSC-U](docs/build/asian-versions.md) |
| v1.00 | Korea | `SCKA-200.37` | [![Code](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Code&measure=matched_code_percent&version=SCKA_200.37)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCKA_200.37) | [![Data](https://bytematch.dev/OpenRAC/rac3-decomp.svg?mode=shield&label=Data&measure=matched_data_percent&version=SCKA_200.37)](https://bytematch.dev/OpenRAC/rac3-decomp?version=SCKA_200.37) | [Built on NTSC-U](docs/build/asian-versions.md) |

A function whose code is the same on both discs is one C source, checked against both. Expected SHA-1 of the
PAL disc image (`baserom/SCES_524.56.iso`):

```text
5593eab45eac8814ce4b95fa1c23510fc0a21ebf
```

The core programs, their hashes and how the versions fit together are documented in [docs/build/targets.md](docs/build/targets.md)
and [docs/build/versions.md](docs/build/versions.md).

## Quick setup

You need Python 3, [wibo](https://github.com/decompals/wibo) (Linux and macOS), [Wrench](https://github.com/chaoticgd/wrench)
to unpack the disc, and the SN Systems ee-gcc 2.95.3 v1.36 and Sony ee-gcc 2.9-ee-991111 toolchains.
The boot timer also requires the [991111-01 C compiler](docs/build/ee29-01.md) in the Sony toolchain directory.

```sh
git clone https://github.com/OpenRAC/rac3-decomp.git && cd rac3-decomp
wrenchbuild unpack baserom/SCES_524.56.iso -o out    # your own disc image
cp out/uya_sces_524_56/boot_elf.elf out/uya_sces_524_56/globals/misc/frontbin.elf out/uya_sces_524_56/files/i5bootn.elf baserom/
python3 -m venv venv && venv/bin/pip install -r tools/requirements.txt
python3 tools/setup_asm.py --target all
python3 tools/build.py --target all -j 8 --toolchain <SN ee-gcc dir> --runner <wibo> --ee29 <2.9-ee dir>
```

It checks each program, including the PAL multiplayer ELF and its loader records. Windows, the levels and every step in detail:
[docs/build/building.md](docs/build/building.md).

## Contributing

Start with [CONTRIBUTING.md](CONTRIBUTING.md) and [AGENTS.md](AGENTS.md). All docs are listed in [docs/README.md](docs/README.md):

- [docs/build/](docs/build) - building, versions, levels, targets and globals
- [docs/contributing/](docs/contributing) - names, the permuter and large function families
- [docs/game/](docs/game) - how the game works, and the beta disc
- [docs/research/us/](docs/research/us) - NTSC-U research notes, with US addresses
- [docs/history/](docs/history) - how this repository was made from the US decompilation
- [docs/wiki/](docs/wiki) - the wiki pages: setup, workflow, matching patterns, pull requests

Keep the build matching retail. Never commit game images, extracted game data or proprietary compiler binaries.

## Credits

rac3-decomp is led by [Veradictus](https://github.com/Veradictus), both the PAL and the NTSC versions.
[CREDITS.md](CREDITS.md) and [docs/wiki/Credits.md](docs/wiki/Credits.md) name everyone else. The main projects:

- [rac3-uya-decomp](https://github.com/OpenRAC/rac3-uya-decomp) by vetusmagnus - the NTSC-U decompilation this
  repository was made from: its tools, its layout and the C of every function whose PAL bytes are the US ones.
- [rac1-decomp](https://github.com/OpenRAC/rac1-decomp) and [rac2-decomp](https://github.com/OpenRAC/rac2-decomp) -
  function finding, linker remnants, the level catalogue and the report categories.
- [Lombyte](https://github.com/lombyte-project/Lombyte) - function pairing and symbol names.
- [ReRAC](https://github.com/re-rac/rerac) - formats and overlay mechanics.
- [Wrench](https://github.com/chaoticgd/wrench) by chaoticgd - modding tools; it unpacks the disc.
- [wibo](https://github.com/decompals/wibo), [splat](https://github.com/ethteck/splat),
  [spimdisasm](https://github.com/Decompollaborate/spimdisasm), [m2c](https://github.com/matt-kempster/m2c),
  [asm-differ](https://github.com/simonlindholm/asm-differ), [decomp-permuter](https://github.com/simonlindholm/decomp-permuter),
  [objdiff](https://github.com/encounter/objdiff), [ByteMatch](https://bytematch.dev) and
  [AngheloAlf](https://github.com/AngheloAlf)'s PS2 toolchain mirrors.

## License

Code written for this project is under the [GNU General Public License v3.0](LICENSE). Code reconstructed from
third-party binaries belongs to its copyright holders; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
