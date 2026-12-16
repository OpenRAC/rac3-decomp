#!/usr/bin/env bash
# The whole build in the rac3-build container (tools/docker/run.py), CI's steps
# (.crow/scripts/ci.sh, job_build) with the image's toolchains:
#
#   python3 tools/docker/run.py bash tools/docker/build.sh dump      # the programs from your discs
#   python3 tools/docker/run.py bash tools/docker/build.sh           # PAL: core programs and levels
#   python3 tools/docker/run.py bash tools/docker/build.sh us        # then NTSC-U, PAL's C carried
#
# PAL needs baserom/SCES_524.56.iso, NTSC-U baserom/SCUS_973.53.iso too. Each program prints MATCH
# when it equals retail byte for byte. JOBS sets how many compilers run at once (default: every
# CPU, at most 8: tools/c_objects.py's workers take about 210 MB each).
#
# The programs are read from the discs here, in the repository; the build then runs in a copy of
# it in /work (run.py's rac3-work volume), without the disc images: Sony's 32-bit compilers cannot
# read files through a Windows or macOS folder mount. The build's output stays in that copy, so a
# second build redoes only what changed (docs/build/incremental.md).
set -euo pipefail
cd "$(dirname "$0")/../.."

step=${1:-pal}
jobs=${JOBS:-$(nproc)}
[ "$jobs" -le 8 ] || [ -n "${JOBS:-}" ] || jobs=8

dump() {
    [ -e baserom/SCES_524.56.iso ] || { echo "no baserom/SCES_524.56.iso: put your PAL disc image there" >&2; exit 1; }
    echo "== PAL: the programs from the disc"
    python3 tools/levels.py dump
    if [ -e baserom/SCUS_973.53.iso ]; then
        echo "== NTSC-U: the programs from the disc"
        python3 tools/levels.py --version us dump
    fi
}

# Into the copy in /work, when run.py mounted one.
to_work() {
    [ -d /work ] || return 0
    echo "== the sources into the build folder (/work)"
    rsync -a --delete --exclude '/.git' --exclude '/build/' --exclude '/asm/' --exclude '*.iso' ./ /work/
    cd /work
}

pal() {
    echo "== PAL: the three core programs"
    python3 tools/setup_asm.py --target all
    python3 tools/build.py --target all -j "$jobs"
    echo "== PAL: the 49 levels"
    # Under full load an assembler can now and then read a file as empty ("Expected N bytes but
    # read 0"), and its level fails; built again, it matches. The second pass reuses every object
    # already built (docs/build/incremental.md), so it redoes only what failed.
    python3 tools/build_levels.py --setup -P "$(( (jobs + 3) / 4 ))" -j 4 \
        || { echo "== PAL: the levels that failed, again"; python3 tools/build_levels.py -P 2 -j 4; }
}

us() {
    pal
    echo "== NTSC-U: PAL's C carried (tools/carry_us.sh)"
    python3 tools/version_map.py --write -j "$jobs"
    python3 tools/c_objects.py -j "$jobs"
    python3 tools/asm_build.py --version us --c -P "$jobs"
}

case $step in
    dump) dump ;;
    pal)
        [ -e baserom/boot_elf.elf ] || dump
        to_work
        pal
        ;;
    us)
        [ -e baserom/boot_elf.elf ] || dump
        [ -e baserom/us/boot_elf.elf ] || python3 tools/levels.py --version us dump
        to_work
        us
        ;;
    *) echo "usage: build.sh [dump|pal|us]" >&2; exit 2 ;;
esac
