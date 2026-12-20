#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for profile in firmware/*; do
  [ -d "$profile" ] || continue
  name=$(basename "$profile")
  grep -Fxq "[env:$name]" platformio.ini
  grep -Fxq "build_flags = -I$profile" platformio.ini
  echo "Checking $name"
  "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -Iinclude -I"$profile" tests/test.cpp -o "$tmp/test"
  "$tmp/test"
done
