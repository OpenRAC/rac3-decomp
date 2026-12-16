#!/usr/bin/env bash
# Every toolchain of the build in DIR, as CI makes them (.crow/scripts/ci.sh, make_toolchains):
# all public, each download checked by SHA-256 or fetched at a fixed commit. The Dockerfile runs
# it from a folder holding tools/eeas.py and tools/compiler/. The pins below must equal ci.sh's
# (tests/test_docker.py checks it).
#
#   bash tools/docker/toolchains.sh DIR
set -euo pipefail

dir=${1:?usage: toolchains.sh DIR}

sn_url=https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/releases/download/1/eegcc_2.95.3_sn_v1.36.tar.gz
sn_sha256=7c48ee95bade0251fdd36c315595c449175077c98437b396c99dfefbecc7f39b
sdk_url=https://github.com/AngheloAlf/sce_ps2_sdk_24
sdk_commit=5c8bdf31f6bdd82ba4456413594198b5bd469f43
ee296_url=https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz
ee296_sha256=0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a
wibo_url=https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
wibo_sha256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
gnu_ee_url=https://github.com/SSXModding/ps2-ee-toolchain
gnu_ee_commit=b595ded606227e93b8c4a447446c1d2ac093827d
bison_url=https://ftp.gnu.org/gnu/bison/bison-1.28.tar.gz
bison_sha256=c5d3e4858e17cb440cee9de7837f07277bcfb03507e9d2f0c506cab5efe36c3a

# URL into FILE, checked against SHA256.
fetch() {
    local got
    curl -sSfL --retry 5 --retry-delay 5 --connect-timeout 20 -o "$2" "$1"
    got=$(sha256sum "$2" | cut -d' ' -f1)
    [ "$got" = "$3" ] || { echo "$1: the SHA-256 is $got, not $3" >&2; exit 1; }
}

# A shallow checkout of URL at COMMIT in DIR.
checkout() {
    git init -q "$3"
    git -C "$3" fetch -q --depth=1 "$1" "$2"
    git -C "$3" checkout -q FETCH_HEAD
}

work=$dir.part
rm -rf "$work"
mkdir -p "$work/eegcc_2.95.3_sn_v1.36" "$work/ee296" "$work/src"
echo "SN ee-gcc 2.95.3, ee-gcc 2.96, wibo"
fetch "$sn_url" "$work/src/sn.tar.gz" "$sn_sha256"
tar -xzf "$work/src/sn.tar.gz" -C "$work/eegcc_2.95.3_sn_v1.36"
fetch "$ee296_url" "$work/src/ee296.tar.xz" "$ee296_sha256"
tar -xJf "$work/src/ee296.tar.xz" -C "$work/ee296"
fetch "$wibo_url" "$work/wibo" "$wibo_sha256"
chmod +x "$work/wibo"
echo "Sony's SDK 2.4 (ee-gcc 2.9-ee-991111)"
checkout "$sdk_url" "$sdk_commit" "$work/src/sdk"
mkdir -p "$work/sn-prodg-24-ee"
mv "$work/src/sdk/local/sce/ee/gcc" "$work/sn-prodg-24-ee/gcc"
# The mirror keeps no execute bits: its i386 Linux programs (ee-as, ee-cpp, cc1...) run natively.
find "$work/sn-prodg-24-ee/gcc/bin" "$work/sn-prodg-24-ee/gcc/lib/gcc-lib" -type f -exec chmod a+x {} +
# Sony's ee-as 2.10-ee with its overlapping copy fixed (docs/wiki/Toolchain-and-Build.md).
python3 tools/eeas.py --patch "$work/sn-prodg-24-ee/gcc/bin/ee-as"
echo "Bison 1.28 and the 2.9-ee-991111-01 back end (docs/build/ee29-01.md)"
fetch "$bison_url" "$work/src/bison.tar.gz" "$bison_sha256"
tar -xzf "$work/src/bison.tar.gz" -C "$work/src"
(
    cd "$work/src/bison-1.28"
    env CFLAGS="-O2 -fcommon -std=gnu89" ./configure --prefix="$work/src/bison" > /dev/null
    make -j"$(nproc)" install > /dev/null
)
checkout "$gnu_ee_url" "$gnu_ee_commit" "$work/src/gnu-ee"
python3 tools/compiler/build_ee29_01.py --source "$work/src/gnu-ee" \
    --bison "$work/src/bison/bin/bison" --output "$work/sn-prodg-24-ee/gcc/991111-01/cc1.exe" \
    -j "$(nproc)"
rm -rf "$work/src"
rm -rf "$dir"
mv "$work" "$dir"
echo "toolchains in $dir"
