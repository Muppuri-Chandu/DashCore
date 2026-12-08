#!/usr/bin/env bash
set -eu
root=$(realpath "$1")
here=$(cd "$(dirname "$0")" && pwd)
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
for node in NODE1 NODE2 NODE3; do
  for f in "$root/$node/"*.c; do
    [[ $(basename "$f") == main1.c ]] && continue
    clang --target=arm-none-eabi -mcpu=arm7tdmi -std=c99 -ffreestanding -Wall -Wextra -Werror -I"$here" -c "$f" -o "$build/${node}_$(basename "$f").o"
  done
  echo "$node production C compilation PASS"
done
gcc -DTEMP -I"$root/NODE1" "$here/testsensor.c" "$root/NODE1/lm35.c" "$root/NODE1/node1.c" -o "$build/t1"
"$build/t1"
gcc -I"$root/NODE2" "$here/testsensor.c" "$root/NODE2/fuel.c" "$root/NODE2/node2.c" -o "$build/t2"
"$build/t2"
gcc -std=c99 -Wall -Wextra -I"$root/NODE3" -I"$here" "$here/test3.c" "$root/NODE3/node3.c" "$root/NODE3/alert.c" -o "$build/t3"
"$build/t3"
gcc -std=c99 -Wall -Wextra -Werror -I"$root/NODE3" "$here/test_freshness.c" "$root/NODE3/node3.c" -o "$build/freshness"
"$build/freshness"
for node in NODE1 NODE2 NODE3; do
  gcc -std=c99 -Wall -Wextra -Werror -I"$root/$node" -I"$here" "$here/test_recovery.c" "$root/$node/can.c" -o "$build/recovery_$node"
  echo "$node recovery tests"
  "$build/recovery_$node"
done
