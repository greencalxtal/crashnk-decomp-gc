#!/bin/bash
# Boot the ARM build under qemu with drawing; frames go to build/port-run/.
#   F=frames EV=dump-every T=timeout-s PRE=preload.so port/tools/run_arm.sh
# Needs build/port-arm (PORT_GL=ON), build/armhf-root (armhf sysroot with Mesa) and build/assets.
R=$(cd "$(dirname "$0")/../.." && pwd)
O=$R/build/port-run
mkdir -p "$O" && rm -f "$O"/*.ppm
export PORT_DISC_ROOT=$R/build/assets EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 GXV_FIX_LINES=1
export PORT_GX_DUMP=$O/f PORT_GX_DUMP_EVERY=${EV:-20}
timeout "${T:-100}" qemu-arm ${PRE:+-E LD_PRELOAD="$PRE"} -L "$R/build/armhf-root" \
    "$R/build/port-arm/crashnk_port" --boot --frames "${F:-60}" --survey > "$O/log.txt" 2>&1 < /dev/null
echo "exit $?, log $O/log.txt"
