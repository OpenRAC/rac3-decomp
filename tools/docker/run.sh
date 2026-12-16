#!/usr/bin/env bash
# Run a command in the rac3-build container, as rac2-decomp's tools/docker/run.sh does
# (tools/docker/run.py does the work).
#
#   bash tools/docker/run.sh bash tools/docker/build.sh
set -euo pipefail
exec python3 "$(dirname "$0")/run.py" "$@"
