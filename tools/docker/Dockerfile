# The build environment, for every host (Windows, macOS, Linux): the toolchains CI uses, built
# once into the image, so nothing else is installed. 32-bit Debian, because the build's tools are
# 32-bit (wibo, Sony's ee-gcc). On Apple Silicon the container runs under QEMU.
#
# The build context is tools/ (so baserom/ and its disc images are never sent):
#
#   docker build --platform linux/386 -t rac3-build -f tools/docker/Dockerfile tools
#   python3 tools/docker/run.py bash tools/docker/build.sh
FROM --platform=linux/386 docker.io/i386/debian:bookworm

LABEL org.opencontainers.image.source="https://git.openrac.dev/OpenRAC/rac3-decomp"
LABEL org.opencontainers.image.description="Build environment for the Ratchet & Clank: Up Your Arsenal PS2 matching decompilation"

# CI's build packages (.crow/scripts/ci.sh, debian_packages).
RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      ca-certificates curl git make patch xz-utils gcc g++ python3 python3-venv python3-dev \
      gcc-mingw-w64-i686 flex m4 rsync \
 && rm -rf /var/lib/apt/lists/*

COPY requirements.txt /tmp/requirements.txt
RUN python3 -m venv /opt/venv \
 && /opt/venv/bin/pip install --no-cache-dir -r /tmp/requirements.txt \
 && ln -sf /opt/venv/bin/python3 /usr/local/bin/python3 \
 && ln -sf /opt/venv/bin/python3 /usr/local/bin/python

# The toolchains, made as CI makes them (tools/docker/toolchains.sh).
COPY eeas.py /tmp/tools/eeas.py
COPY compiler /tmp/tools/compiler
COPY docker/toolchains.sh /tmp/tools/docker/toolchains.sh
RUN cd /tmp && bash /tmp/tools/docker/toolchains.sh /opt/rac3-toolchains && rm -rf /tmp/tools

# What tools/build.py, build_levels.py, asm_build.py and c_objects.py read when no option is given.
ENV PATH=/opt/venv/bin:$PATH \
    UYA_TOOLCHAIN=/opt/rac3-toolchains/eegcc_2.95.3_sn_v1.36 \
    UYA_RUNNER=/opt/rac3-toolchains/wibo \
    UYA_EE29=/opt/rac3-toolchains/sn-prodg-24-ee/gcc \
    UYA_EE296=/opt/rac3-toolchains/ee296 \
    UYA_EEAS=/opt/rac3-toolchains/sn-prodg-24-ee/gcc/bin/ee-as \
    UYA_BINUTILS=/opt/rac3-toolchains/sn-prodg-24-ee/gcc/bin
