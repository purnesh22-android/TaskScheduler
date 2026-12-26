#!/usr/bin/env bash
# Smoke tests: build the app and drive it through stdin.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror "$root"/src/*.cpp -o "$dir/app"
cd "$dir"
run() { printf "$1" | timeout 5 ./app; }

run '1\nmilk; eggs\n2027-01-10\n1\nreport\n2027-01-05\n6\n' >/dev/null
run '3\n6\n' | grep '2. report' >/dev/null
run '2\n6\n' | grep '1. milk; eggs | Due: 2027-01-10' >/dev/null
run '1\nbad\n2027-02-30\n6\n' | grep 'Invalid date' >/dev/null
run 'abc\n6\n' | grep 'Invalid input\|Invalid choice' >/dev/null
run '4\nx\n6\n' | grep 'Invalid task number' >/dev/null
run '' >/dev/null   # closed input must exit, not loop
echo "All tests passed"
