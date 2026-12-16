#!/usr/bin/env bash
# Checks which patient names are accepted. Run: bash test.sh
cd "$(dirname "$0")" || exit 1
bin=$(mktemp -d)
trap 'rm -rf "$bin"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror hospital.cpp -o "$bin/app" || exit 1
failed=0

# check <name> <expected text in the output>
check() {
    if printf '1\n5\n%s\n20\n0\n' "$1" | "$bin/app" | grep -qF "$2"; then echo "ok   $1"; else echo "FAIL $1: expected '$2'"; failed=1; fi
}

check "Ali" "Patient registered: ID: 5 | Name: Ali | Age: 20"
check "Ayşe" "Patient registered: ID: 5 | Name: Ayşe | Age: 20"
check "Çağrı" "Patient registered: ID: 5 | Name: Çağrı | Age: 20"
check "Ali2" "Error: Invalid name."
check "Ali Can" "Error: Invalid name."

exit $failed
