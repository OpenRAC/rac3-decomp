#!/usr/bin/env bash
# The jobs of Crow CI (.crow/*.yaml), one per workflow:
#
#   .crow/scripts/ci.sh checks     unit tests, sources and tables, tools compile
#   .crow/scripts/ci.sh progress   the committed progress reports are current and valid
#   .crow/scripts/ci.sh publish    progress, then the reports go to the progress branch
#   .crow/scripts/ci.sh build      the game built from the agent's discs (none: it fails)
#   .crow/scripts/ci.sh port       OpenRAC, the port, still reads this C (no disc)
#
# A pull request is checked as it will land: merged into its target. checks, progress and
# publish take their tools from pixi (lib.sh); build has them in its image.
set -euo pipefail

job=${1:?usage: ci.sh checks|progress|publish|build|port}

# --- this repository ---

ci_name=rac3-decomp
base_branch=master

# shellcheck source=.crow/scripts/lib.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

# The versions (docs/build/versions.md, tools/version.py). pal is the primary.
versions=(pal us)
# Each version's disc image on the agent, its SHA-256, and its name in baserom/.
declare -A discs=(
    [pal]="rac3-pal.iso 71743350507de0fd29579384ef3e2e3daea14329fb13220f168e6f1b2d1d7093"
    [us]="rac3-ntsc.iso d2bb15c7c5b2205db868713fc0362c2b10e87751ca5bcc4e96c1e244a8c42444"
)
declare -A baserom=([pal]=SCES_524.56.iso [us]=SCUS_973.53.iso)

# --- checks ---

job_checks() {
    say "Unit tests"
    python3 -m unittest discover -b -q -s tests
    say "Sources, tables and no game data"
    python3 tests/check_repository.py
    say "Tools compile"
    python3 - << 'PY'
import py_compile
from pathlib import Path
files = sorted({*Path("tools").rglob("*.py"), *Path("tests").glob("*.py")})
for f in files:
    py_compile.compile(str(f), doraise=True)
print(f"{len(files)} files compile")
PY
}

# --- progress ---

# The reports as the progress branch holds them. PAL's functional C list rides along with its
# report, as the old GitHub artifact had it.
stage_reports() {
    rm -rf "$reports"
    mkdir -p "$reports/us" "$reports/jp" "$reports/kr"
    cp progress/report.json "$reports/"
    cp progress/us/report.json "$reports/us/"
    cp progress/jp/report.json "$reports/jp/"
    cp progress/kr/report.json "$reports/kr/"
    cp nonmatching/functional.tsv "$reports/functional.tsv"
    python3 .crow/scripts/reports.py index "$reports" SCES_524.56 \
        SCES_524.56=report.json,functional.tsv SCUS_973.53=us/report.json \
        SCPS_150.84=jp/report.json SCKA_200.37=kr/report.json
}

# The committed reports (progress/, tools/progress.py). They count from src/ and the committed
# tables, so no disc is needed. --check also fails when the versions are out of step.
job_progress() {
    say "The committed reports are current and the versions in step"
    quiet progress-pal python3 tools/progress.py --check
    echo "pal: current"
    quiet progress-us python3 tools/progress.py --version us --check
    echo "us: current"
    # the Japanese and Korean discs: from their committed tables (docs/build/asian-versions.md)
    for v in jp kr; do
        quiet "progress-$v" python3 tools/progress.py --version "$v" --check
        echo "$v: current"
    done
    stage_reports
    check_reports
}

# --- build ---

# The build step's Debian packages and Python requirements (lib.sh, setup_debian).
debian_packages=(ca-certificates curl git make patch xz-utils gcc g++ python3 python3-venv python3-dev gcc-mingw-w64-i686 flex m4)
debian_requirements=tools/requirements.txt

# The toolchains, the layout docs/build/versions.md (Machines) gives rac3-toolchains. All public;
# each download is checked by SHA-256 or fetched at a fixed commit.
sn_url=https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/releases/download/1/eegcc_2.95.3_sn_v1.36.tar.gz
sn_sha256=7c48ee95bade0251fdd36c315595c449175077c98437b396c99dfefbecc7f39b
sdk_url=https://github.com/AngheloAlf/sce_ps2_sdk_24
sdk_commit=5c8bdf31f6bdd82ba4456413594198b5bd469f43
ee296_url=https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz
ee296_sha256=0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a
wibo_url=https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
wibo_sha256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
# The 2.9-ee-991111-01 back end (docs/build/ee29-01.md), built from source with Bison 1.28.
gnu_ee_url=https://github.com/SSXModding/ps2-ee-toolchain
gnu_ee_commit=b595ded606227e93b8c4a447446c1d2ac093827d
bison_url=https://ftp.gnu.org/gnu/bison/bison-1.28.tar.gz
bison_sha256=c5d3e4858e17cb440cee9de7837f07277bcfb03507e9d2f0c506cab5efe36c3a

# A shallow checkout of URL at COMMIT in DIR.
checkout() {
    git init -q "$3"
    retry git -C "$3" fetch -q --depth=1 "$1" "$2"
    git -C "$3" checkout -q FETCH_HEAD
}

# Every toolchain in DIR (built in DIR.part, moved there at the end).
make_toolchains() {
    local dir=$1 work=$1.part
    rm -rf "$work"
    mkdir -p "$work/eegcc_2.95.3_sn_v1.36" "$work/ee296" "$work/src"
    fetch "$sn_url" "$work/src/sn.tar.gz" "$sn_sha256"
    tar -xzf "$work/src/sn.tar.gz" -C "$work/eegcc_2.95.3_sn_v1.36"
    fetch "$ee296_url" "$work/src/ee296.tar.xz" "$ee296_sha256"
    tar -xJf "$work/src/ee296.tar.xz" -C "$work/ee296"
    fetch "$wibo_url" "$work/wibo" "$wibo_sha256"
    chmod +x "$work/wibo"
    checkout "$sdk_url" "$sdk_commit" "$work/src/sdk"
    mkdir -p "$work/sn-prodg-24-ee"
    mv "$work/src/sdk/local/sce/ee/gcc" "$work/sn-prodg-24-ee/gcc"
    # The mirror keeps no execute bits: its i386 Linux programs (ee-as, ee-cpp, cc1...) run natively.
    find "$work/sn-prodg-24-ee/gcc/bin" "$work/sn-prodg-24-ee/gcc/lib/gcc-lib" -type f -exec chmod a+x {} +
    # Sony's ee-as 2.10-ee with its overlapping copy fixed (docs/wiki/Toolchain-and-Build.md).
    python3 tools/eeas.py --patch "$work/sn-prodg-24-ee/gcc/bin/ee-as"
    # The -01 back end needs MinGW (debian_packages) and Bison 1.28.
    fetch "$bison_url" "$work/src/bison.tar.gz" "$bison_sha256"
    tar -xzf "$work/src/bison.tar.gz" -C "$work/src"
    (
        cd "$work/src/bison-1.28"
        quiet bison-configure env CFLAGS="-O2 -fcommon -std=gnu89" ./configure --prefix="$work/src/bison"
        quiet bison-make make -j"$(nproc)" install
    )
    checkout "$gnu_ee_url" "$gnu_ee_commit" "$work/src/gnu-ee"
    quiet ee29-01 python3 tools/compiler/build_ee29_01.py --source "$work/src/gnu-ee" \
        --bison "$work/src/bison/bin/bison" --output "$work/sn-prodg-24-ee/gcc/991111-01/cc1.exe" \
        -j "$(nproc)"
    rm -rf "$work/src"
    mv "$work" "$dir"
}

# The toolchains, kept in the cache under a key of everything that makes them, make_toolchains
# itself included. A pull request only reads them: without them, it makes them in the workspace.
toolchains() {
    local key
    key=$(printf '%s\n' "$sn_sha256" "$sdk_commit" "$ee296_sha256" "$wibo_sha256" "$gnu_ee_commit" \
        "$bison_sha256" "$(git rev-parse HEAD:tools/compiler HEAD:tools/eeas.py)" \
        "$(declare -f make_toolchains)" | sha256sum | cut -c1-16)
    toolchain=$cache/toolchains/$key
    if [ -d "$toolchain" ]; then
        echo "toolchains $key: from the cache"
        return 0
    fi
    if [ "$event" = pull_request ]; then
        toolchain=$root/.crow-cache/toolchains
        rm -rf "$toolchain"
        make_toolchains "$toolchain"
        echo "toolchains $key: made for this run"
        return 0
    fi
    lock_cache
    [ -d "$toolchain" ] || make_toolchains "$toolchain"
    # Toolchains of other keys beyond the newest two.
    # shellcheck disable=SC2012
    ls -dt "$cache"/toolchains/*/ 2> /dev/null | tail -n +3 | while IFS= read -r old; do rm -rf "$old"; done
    unlock_cache
    echo "toolchains $key: made and saved"
}

# The PAL programs and levels built from the disc, each checked byte for byte; with the NTSC-U
# disc too, PAL's C carried to NTSC-U as tools/carry_us.sh does. The reports are then made again
# and everything must equal what is committed. Nothing from a disc leaves the agent.
job_build() {
    local version image found=() jobs tc setups cobj
    for version in "${versions[@]}"; do
        # shellcheck disable=SC2086 # the table's two words
        if ! image=$(find_disc ${discs[$version]} 2> "$out/disc.txt"); then
            say "$version: no disc"
            cat "$out/disc.txt"
            continue
        fi
        mkdir -p baserom
        ln -sfn "$image" "baserom/${baserom[$version]}"
        found+=("$version")
    done
    if [ ! -e "baserom/${baserom[pal]}" ]; then
        echo "no PAL disc on this agent: nothing was built (.crow/README.md, Discs)" >&2
        exit 1
    fi
    say "Tools"
    bootstrap_download_tools
    toolchains
    # wibo sometimes hangs, in Ps2EeAs or in the ee-gcc driver, most often on a busy machine
    # (docs/wiki/Setup.md), and the build has no time limit of its own: queue runs #171 and #172
    # waited on a hung assembler until Crow's limit. Each program it runs gets ten minutes, and
    # runs again, three times at most, when it does not answer (timeout ends its children too).
    cat > "$out/wibo" << EOF
#!/bin/sh
for try in 1 2 3; do
    timeout -k 30 600 "$toolchain/wibo" "\$@"
    rc=\$?
    [ \$rc -eq 124 ] || [ \$rc -eq 137 ] || exit \$rc
    echo "wibo: no answer in ten minutes (try \$try of 3): \$*" >&2
done
exit 124
EOF
    chmod +x "$out/wibo"
    export UYA_RUNNER=$out/wibo
    tc=(--toolchain "$toolchain/eegcc_2.95.3_sn_v1.36" --runner "$out/wibo"
        --ee29 "$toolchain/sn-prodg-24-ee/gcc" --ee296 "$toolchain/ee296"
        --eeas "$toolchain/sn-prodg-24-ee/gcc/bin/ee-as")
    export UYA_BINUTILS=$toolchain/sn-prodg-24-ee/gcc/bin
    jobs=$(nproc)
    say "Programs from the discs"
    quiet dump-pal python3 tools/levels.py dump
    echo "pal: dumped"
    if [ "${#found[@]}" = 2 ]; then
        quiet dump-us python3 tools/levels.py --version us dump
        echo "us: dumped"
    fi
    # What the tools reuse from run to run, each under a key of everything that makes it, kept on
    # the agent (lib.sh, kept): tools/objcache.py's compiled objects, tools/setup_asm.py's setup of
    # each level (docs/build/incremental.md), tools/c_objects.py's NTSC-U checks and their objects.
    # A run compiles, sets up and checks again only what its changes reach.
    setups=$(kept setup_asm)
    cobj=$(kept cobj)
    mkdir -p build/us
    ln -sfn "$(kept objcache)" build/objcache
    ln -sfn "$setups" build/setup_asm
    ln -sfn "$cobj" build/us/cobj
    ln -sfn "$(kept cobj_reuse)" build/us/cobj_reuse
    say "PAL: the three core programs"
    quiet asm python3 tools/setup_asm.py --target all
    python3 tools/build.py --target all -j "$jobs" "${tc[@]}" > "$out/build.log" 2>&1 \
        || { tail -n 100 "$out/build.log" >&2; exit 1; }
    grep -E '^(MATCH|DIFF|MISMATCH)' "$out/build.log" || true
    say "PAL: the 49 levels"
    # a level that fails names its build.log, which goes with the workspace: shown here
    python3 tools/build_levels.py --setup -P "$(( (jobs + 3) / 4 ))" -j 4 "${tc[@]}" 2>&1 \
        | tee "$out/levels.log" || {
        sed -n 's/.* failed (see \(.*\))$/\1/p' "$out/levels.log" | while read -r log; do
            echo "--- the last 60 lines of $log: ---" >&2
            tail -n 60 "$log" >&2 || true
        done
        exit 1
    }
    # every level's setup was used: kept (tools/objcache.py refreshes the objects it reuses itself)
    find "$setups" -type f -exec touch {} +
    if [ "${#found[@]}" = 2 ]; then
        say "NTSC-U: PAL's C carried (tools/carry_us.sh)"
        quiet version-map python3 tools/version_map.py --write -j "$jobs" "${tc[@]}"
        # A check lost to the machine (timed out, killed, no verdict: a busy agent) is not stored,
        # but leaves its function as assembly in this run's tables: queue runs #178 and a test
        # made config/us/built.tsv one line off that way. Run it again, three times at most, until
        # every check has a verdict; each run reuses the results stored before (tools/c_objects.py).
        local try
        for try in 1 2 3; do
            quiet c-objects python3 tools/c_objects.py -j "$jobs" "${tc[@]}"
            grep -q "; not stored: " "$out/c-objects.log" || break
            grep "; not stored: " "$out/c-objects.log" >&2
            if [ "$try" = 3 ]; then
                echo "c_objects.py: checks still without a verdict after three runs" >&2
                exit 1
            fi
            echo "c_objects.py: checks without a verdict; again ($try of 3)"
        done
        # the objects of reused checks were used: kept (results.tsv is written at each run)
        find "$cobj" -type f -exec touch {} +
        python3 tools/asm_build.py --version us --c -P "$jobs"
        quiet c-collect python3 tools/c_objects.py --collect
        quiet progress-us python3 tools/progress.py --version us --write
        python3 tools/version_map.py --check
    else
        say "No NTSC-U disc: NTSC-U is not built"
    fi
    quiet progress-pal python3 tools/progress.py --write
    say "The tables and the reports equal the committed ones"
    if ! git diff --quiet -- config progress README.md; then
        git diff --stat -- config progress README.md >&2
        echo "these differ from what is committed: run tools/carry_us.sh and commit (docs/build/versions.md)" >&2
        exit 1
    fi
    echo "equal"
}

job_port() { openrac_reads rac3/decomp; }

# --- the job ---

case $job in
    publish)
        [ -n "$forgejo_repo_token" ] || { echo "publish needs the forgejo_repo_token secret (.crow/README.md)" >&2; exit 1; }
        setup_pixi
        ;;
    checks | progress) setup_pixi ;;
    # git for the clone; everything else comes with OpenRAC.
    port)
        bootstrap_download_tools
        command -v git > /dev/null || container_packages git
        ;;
    build) setup_debian "$debian_requirements" "${debian_packages[@]}" ;;
    *)
        echo "unknown job: $job" >&2
        exit 2
        ;;
esac
merge_target
"job_$job"
