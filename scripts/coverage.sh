#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
work="$(mktemp -d)"
trap 'rm -rf -- "$work"' EXIT
cd "$work"

g++-11 -std=c++17 -O0 --coverage -I"$root/src" -c "$root/src/MyString.cpp" -o MyString.o
g++-11 -std=c++17 -O0 --coverage -I"$root/src" "$root/fuzz/harness.cpp" MyString.o -o harness
for seed in "$root"/corpus/*; do
    ./harness "$seed" >/dev/null
done
gcov-11 MyString.gcno
