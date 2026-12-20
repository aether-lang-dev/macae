#!/bin/sh
# Compile every macae .m with ARC and without: a program importing aether-ui
# compiles them with its -fobjc-arc, one without it compiles them plain.
# See mac/macae_arc.h.
set -u
cd "$(dirname "$0")/.."
out=$(mktemp -d)
fail=0
for m in mac/*/*.m; do
    for mode in -fno-objc-arc -fobjc-arc; do
        if cc -c -Wall -Werror $mode -o "$out/x.o" "$m" 2> "$out/err"; then
            :
        else
            echo "FAIL $m ($mode)"; cat "$out/err"; fail=1
        fi
    done
done
rm -rf "$out"
[ $fail -eq 0 ] && echo "PASS: every .m compiles with and without ARC"
exit $fail
