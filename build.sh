#!/usr/bin/env bash
set -euo pipefail

TARGET="${1:-wasm}"
ROOT="$(cd "$(dirname "$0")" && pwd)"

build_wasm() {
  local EMXX="${EMXX:-em++}"
  echo "Building WebAssembly bundle -> web/gridlock.js + web/gridlock.wasm ..."
  # The extra pass option keeps functions apart that are called from one place. Without it the whole game loop becomes a
  # single function of half a megabyte, and Safari on a phone may close the page while it compiles that.
  "$EMXX" -std=c++17 -O2 "$ROOT/src/gridlock.cpp" \
    -o "$ROOT/web/gridlock.js" \
    -sUSE_WEBGL2=1 \
    -sFULL_ES3=1 \
    -sALLOW_MEMORY_GROWTH=1 \
    -sINITIAL_MEMORY=268435456 \
    -sSTACK_SIZE=8388608 \
    -sEXPORTED_FUNCTIONS="['_main','_malloc','_free','_wasm_key','_wasm_stick','_wasm_look','_wasm_pointer','_wasm_wheel','_wasm_resize','_wasm_state','_wasm_audio_pull','_wasm_set_quality','_wasm_toggle_mute','_wasm_set_mobile','_wasm_set_touch_ui','_wasm_set_cover','_wasm_save','_wasm_release_all','_wasm_select_weapon','_wasm_teleport','_wasm_spawn_ride','_wasm_set_vibe','_wasm_toggle_slowmo','_wasm_award_cash','_wasm_refill_ammo','_wasm_get_stat']" \
    -sEXPORTED_RUNTIME_METHODS="['HEAPF32']" \
    -sENVIRONMENT=web \
    -sBINARYEN_EXTRA_PASSES=--one-caller-inline-max-function-size=400 \
    -Wno-deprecated-declarations
  ls -lh "$ROOT/web/gridlock.js" "$ROOT/web/gridlock.wasm"
}

build_macos() {
  echo "Building native macOS binary -> ./gridlock ..."
  clang++ -std=c++17 -O2 -Wno-deprecated-declarations "$ROOT/src/gridlock.cpp" \
    -o "$ROOT/gridlock" \
    -framework Cocoa \
    -framework OpenGL \
    -framework AudioToolbox \
    -framework CoreText \
    -framework CoreGraphics \
    -framework CoreFoundation
  ls -lh "$ROOT/gridlock"
}

case "$TARGET" in
  wasm)  build_wasm ;;
  macos) build_macos ;;
  all)   build_wasm && build_macos ;;
  *)
    echo "Usage: $0 [wasm|macos|all]" >&2
    exit 1
    ;;
esac
