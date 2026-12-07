#!/usr/bin/env bash
# Fetch the pinned toolchain into build/ (gitignored).
#
# Only the tools pre-approved in PLAN.md are downloaded:
#   dtk v1.9.1, gc-wii-binutils 2.42-2, compilers_20251118,
#   wibo 1.0.0 and objdiff-cli v3.5.1
#
# Usage: scripts/fetch_tools.sh [--force]
set -euo pipefail
cd "$(dirname "$0")/.."

FORCE=0
[[ "${1:-}" == "--force" ]] && FORCE=1

DL=(python3 tools/download_tool.py)

fetch() { # fetch <tool> <output> <tag> [marker]
  local tool=$1 out=$2 tag=$3 marker=${4:-$2}
  if [[ $FORCE -eq 0 && -e "$marker" ]]; then
    if [[ -f "$marker" || -n "$(ls -A "$marker" 2>/dev/null)" ]]; then
      echo "== $tool already present ($marker), skipping"
      return
    fi
  fi
  echo "== $tool $tag -> $out"
  "${DL[@]}" "$tool" "$out" --tag "$tag"
}

mkdir -p build/tools build/compilers

fetch dtk        build/tools/dtk        v1.9.1
fetch wibo       build/tools/wibo       1.0.0
fetch objdiff-cli build/tools/objdiff-cli v3.5.1
fetch binutils   build/tools/binutils   2.42-2
fetch compilers  build/compilers        20251118

echo
echo "== versions"
build/tools/dtk --version
build/tools/binutils/powerpc-eabi-as --version | head -1
build/tools/objdiff-cli --version
build/tools/wibo --version 2>/dev/null || true
echo "compilers:"
ls build/compilers | head -40
