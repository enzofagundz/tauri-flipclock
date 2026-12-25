#!/usr/bin/env bash
set -euo pipefail

version=v29.0.1.1
asset=wgpu-linux-x86_64-release.zip
sha256=95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a
prefix="$HOME/.local/wgpu-native"
tools="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

curl -fsSL "https://github.com/gfx-rs/wgpu-native/releases/download/$version/$asset" -o "$work/$asset"
echo "$sha256  $work/$asset" | sha256sum -c -
mkdir "$work/unzipped"
unzip -q "$work/$asset" -d "$work/unzipped"

install -Dm644 "$work/unzipped/include/webgpu/webgpu.h" "$prefix/include/webgpu/webgpu.h"
install -Dm644 "$work/unzipped/include/webgpu/wgpu.h" "$prefix/include/webgpu/wgpu.h"
install -Dm644 "$work/unzipped/lib/libwgpu_native.a" "$prefix/lib/libwgpu_native.a"
install -Dm755 "$tools/wgpu-cc" "$prefix/bin/wgpu-cc"
echo "wgpu-native $version instalado em $prefix"
