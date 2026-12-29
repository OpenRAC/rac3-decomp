# Crow CI

Checks for [Crow CI](https://ci.openrac.dev). The agent setup is the same as OpenRAC's (its
`.crow/README.md`). Each workflow runs `.crow/scripts/ci.sh <job>` on a Linux x86_64 agent
(docker or podman). `checks` and `build` run once per merge queue batch, not on every pull request push; `progress`
runs on pull requests too, merged into their target branch. All four decomp
repositories (rac1-decomp to rac4-decomp) use the same workflows, scripts and progress branch.

| Workflow | Runs on | What it does |
|---|---|---|
| `checks` | `queue/master`, by hand | Unit tests, sources and tables (no game data), the tools compile |
| `progress` | pull requests, `queue/master`, by hand | The committed progress reports are current, the versions in step, and the reports pass objdiff |
| `build` | `queue/master`, by hand | The game built from the agent's discs matches them, and so do the reports |
| `port` | `queue/master`, by hand | [OpenRAC](https://git.openrac.dev/OpenRAC/OpenRAC), the port, still reads the C ([below](#openrac)) |
| `publish` | push to `master` | `progress`, then the reports go to the `progress` branch |

`queue/master` is the merge queue's branch ([merge-queue](https://git.openrac.dev/OpenRAC/merge-queue)).

The log shows one line per step and a short result. A long tool's output goes to
`.crow-out/<name>.log`; when it fails, its last 100 lines are shown. A failed job ends with the
command, the line, and the free disk and memory.

## Scripts

| File | What it is |
|---|---|
| `scripts/ci.sh` | The jobs. Only this file differs between the decomp repositories. |
| `scripts/lib.sh` | Log, cache, pixi, pull request merge, report checks and publish. The same everywhere. |
| `scripts/reports.py` | The reports' index (`reports.json`) and the progress summary. The same everywhere. |
| `scripts/discs.py` | Finds a disc image and checks its SHA-256. The same everywhere. |

## OpenRAC

`port` clones OpenRAC and has its translator read every version of the game from the changed C, without
a disc. It fails when the change breaks one, for example with a renamed struct that OpenRAC's own code
uses. What failed before the change too is only a warning.

When OpenRAC has to change as well, push that change to a branch of OpenRAC and name it in a commit
message of the pull request here, on a line of its own:

```
OpenRAC-branch: <branch>
```

`port` then uses that branch, or `develop` once the branch is merged and gone. Merge here first, then the
OpenRAC branch with the new pin. To run it by hand, in OpenRAC:
`python3 tools/decomp_check.py rac3/decomp --source <this checkout> --base <commit before>`.

## Tools

`checks`, `progress` and `publish` run in a plain Ubuntu container. Every tool comes from
[`pixi.toml`](../pixi.toml) at the versions [`pixi.lock`](../pixi.lock) pins: Python and git.
pixi itself and objdiff's command-line tool are downloaded at fixed versions and checked by
SHA-256. To change a version, edit `pixi.toml`, run `pixi lock` and commit both files.

`build` runs in 32-bit Debian (`i386/debian`, a fixed digest) with `tools/requirements.txt` and
MinGW (for the 2.9-ee-991111-01 back end). The toolchains are the ones docs/build/versions.md (Machines) lists:
SN's ee-gcc 2.95.3 v1.36, the `sce_ps2_sdk_24` mirror's `ee/gcc` (with `ee-as` patched by
`tools/eeas.py --patch`), ee-gcc 2.96, wibo 1.2.0 and the `-01` back end built from source with
Bison 1.28 (docs/build/ee29-01.md). Each is checked by SHA-256 or fetched at a fixed commit.

The Debian packages (`ci.sh`, `debian_packages`) come from snapshot.debian.org at the date in
`lib.sh` (`debian_snapshot`), so every run gets the same ones. The .deb files and the Python
environment stay in the cache. pixi has nothing 32-bit, so this step does not use it.

## Discs

`build` runs only on an agent labelled `discs-rac3=yes` (in its `CROW_AGENT_LABELS`), and fails
when that agent lacks the PAL image, so a pass always means the discs were checked. `checks` and
`progress` never need a disc. To build, put the images on the agent, one name each, as in OpenRAC's
CI, and give it the label:

| File | Release |
|---|---|
| `rac3-pal.iso` | PAL (`SCES_524.56`), the primary: needed to build anything |
| `rac3-ntsc.iso` | NTSC-U v1.00 (`SCUS_973.53`) |

The job looks in `OPENRAC_DISCS` (folders, `:` between them), then in `discs` beside the cache
folder (`/ci-cache/discs` in containers). An image counts only when its SHA-256 is the one in
`scripts/ci.sh`; the hash is read once per copy. A release without a good image is not built,
and the log says why.

With the PAL disc it dumps the programs, runs `tools/setup_asm.py --target all`, builds the three
core programs (`tools/build.py --target all`) and the 49 levels (`tools/build_levels.py --setup`),
each checked against the disc. With the NTSC-U disc too it runs the steps of `tools/carry_us.sh`.
It then makes the reports again and fails when `config/`, `progress/` or `README.md` differ from
what is committed. A full build takes long: give the repository a Crow timeout of 3 hours.

Nothing from a disc leaves the agent: the build stays in the workspace, what it keeps for the
next runs stays in the agent's cache folder (Caches), and nothing is uploaded. Pull request code
runs on the agent and can read its disc folder, so keep Crow's approval for fork pull requests
on.

## Caches

pixi's environment, objdiff and the build's tools stay on the agent, in the folder OpenRAC uses:
`/ci-cache` in containers (the owner mounts a host folder there), `/var/cache/openrac-ci` or
`~/.cache/openrac-ci` on a local agent, in a `rac3-decomp` folder. Without one, each run starts
from nothing. Every download is checked again at each use. The toolchains are kept under a key of everything that makes them; pull requests only read
them (without them they make their own in the workspace).

The build keeps what the next run can reuse in the same folder, under `kept/` (lib.sh, `kept`):
the compiled objects (`tools/objcache.py`), each level's setup (`tools/setup_asm.py`) and the
NTSC-U checks with their objects (`tools/c_objects.py`), each under a key of everything that
makes it (docs/build/incremental.md), so a run compiles, sets up and checks again only what its
changes reach. What no run has used for three days goes.

## Progress branch

`publish` puts the reports on the `progress` branch, one commit per change, as Lombyte does.
ByteMatch reads them there. Only master's newest commit publishes. A pull request's log shows
its change against its target branch.

`reports.json` on that branch lists every version: its ByteMatch id, its objdiff report and, if
there is one, its functional C list. ByteMatch reads it the same way in every decomp repository.
`default` is the version ByteMatch shows first.

| Version | Report | Made by |
|---|---|---|
| `SCES_524.56` | `report.json` | the default; `progress/report.json`, with `functional.tsv` (`nonmatching/functional.tsv`) |
| `SCUS_973.53` | `us/report.json` | `progress/us/` |
| `SCPS_150.84` | `jp/report.json` | `progress/jp/` |
| `SCKA_200.37` | `kr/report.json` | `progress/kr/` |

The token is `FORGEJO_REPO_TOKEN`: the `openrac-ci` bot's Forgejo token, from the OpenRAC
organization secret `forgejo_repo_token` in Crow (events push, tag, cron, manual; never pull
requests), the same in every OpenRAC repository. The bot needs write access here. Only
`publish` names it, and the repository does not need to be trusted in Crow. The token reaches
git only for publish's fetches and push, never the tools the job runs, its command line or the
log. The repositories are visible only to signed-in users, so a pull request's
clone step, the only one signed in, merges it into its target branch.

`.github/workflows/wiki-sync.yml` still copies `docs/wiki/` to the GitHub wiki.
