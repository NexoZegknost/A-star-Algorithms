#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
cd "$root"

status=0
for k in 1 2 3 4 5; do
    answer="$(ls submission/coderunner/task${k}_*.cpp)"
    cat > "$work/answer$k.cpp" <<CPP
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include "$root/$answer"
CPP
    g++ -std=c++11 -I . -o "$work/task$k" tests/test_main.cpp tests/test_task${k}_*.cpp \
        src/PathNode.cpp "$work/answer$k.cpp"
    if "$work/task$k" --test-suite="TASK_$k" > "$work/out$k.txt"; then
        echo "TASK_$k: $(grep 'test cases' "$work/out$k.txt" | sed 's/\[doctest\] test cases: *//')"
    else
        status=1
        cat "$work/out$k.txt"
    fi
done
exit $status
