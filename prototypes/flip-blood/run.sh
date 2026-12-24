#!/bin/sh
set -eu
cd "$(dirname "$0")"
export PATH="$HOME/.blood/bin:$PATH" BLOOD_CC="$HOME/.local/wgpu-native/bin/wgpu-cc"
blood build flip.main --release -o flip
font="$PWD/../../blood/assets/RobotoCondensed-Bold.ttf"
case "${1:-live}" in
    frames) mkdir -p "${2:-/tmp/opencode/blood-flip}"; exec ./flip frames "$font" "${2:-/tmp/opencode/blood-flip}" ;;
    *) exec ./flip live "$font" ${2:-} ;;
esac
