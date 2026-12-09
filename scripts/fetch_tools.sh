#!/usr/bin/env bash
# Fetch the pinned toolchain into build/ (gitignored).
#
# Only these pre-approved tools are downloaded:
#   dtk v1.9.1, gc-wii-binutils 2.42-2, compilers_20251118,
#   wibo 1.0.0 and objdiff-cli v3.5.1,
#   plus m2c and decomp-permuter at the commits pinned below, with their
#   Python dependencies in build/tools/venv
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

clone() { # clone <repo> <commit>
  local out=build/tools/${1#*/}
  if [[ $FORCE -eq 0 && "$(git -C "$out" rev-parse HEAD 2>/dev/null)" == "$2" ]]; then
    echo "== ${1#*/} already present ($out), skipping"
    return
  fi
  echo "== ${1#*/} $2 -> $out"
  [[ -d "$out/.git" ]] || git clone -q "https://github.com/$1" "$out"
  git -C "$out" -c advice.detachedHead=false checkout -q "$2"
}

clone matt-kempster/m2c             c632946b8cfbe8fce442b522dba92dfa72f1f317
clone simonlindholm/decomp-permuter 860b6d95b5350c2677c89b0c195c7bf3bb6bad0b

[[ -x build/tools/venv/bin/pip ]] || python3 -m venv build/tools/venv
build/tools/venv/bin/pip install -q --disable-pip-version-check \
  graphviz==0.20.3 toml==0.10.2 Levenshtein==0.27.1

echo
echo "== versions"
build/tools/dtk --version
build/tools/binutils/powerpc-eabi-as --version | head -1
build/tools/objdiff-cli --version
build/tools/wibo --version 2>/dev/null || true
echo "compilers:"
ls build/compilers | head -40
