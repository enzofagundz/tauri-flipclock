#!/usr/bin/env bash
set -euo pipefail

source_dir="$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)"
export PATH="$HOME/.blood/bin:$PATH"
export BLOOD_CC="${BLOOD_CC:-$HOME/.local/wgpu-native/bin/wgpu-cc}"

version="$(sed -n 's/^ *version: "\(.*\)"$/\1/p' "$source_dir/package.blood")"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

(cd "$source_dir" && blood build flipclock.main --release -o "$work/flipclock")

rpmbuild -bb "$source_dir/packaging/flipclock.spec" \
    --define "_topdir $work/rpmbuild" \
    --define "_rpmdir $source_dir/dist" \
    --define "_build_name_fmt %%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.rpm" \
    --define "flipclock_version $version" \
    --define "flipclock_source $source_dir" \
    --define "flipclock_binary $work/flipclock"
