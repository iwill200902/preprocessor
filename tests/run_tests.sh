#!/bin/bash
# リポジトリ直下から実行する前提

PP=./build/pp

# 空白をならす処理を、関数としてまとめておく
normalize() {
    tr -s ' \t' ' ' | sed -e 's/^ //' -e 's/ $//' -e '/^$/d'
}

gcc --version | head -n 1

pass=0
fail=0

for f in tests/cases/*.c; do
    expect_file="${f%.c}.expect"
    if [ -f "$expect_file" ]; then
        expected=$(normalize < "$expect_file")
    else
        expected=$(gcc -std=c2x -E -P "$f" | normalize)
    fi
    
    actual=$("$PP" "$f" | normalize)

    if [ "$expected" = "$actual" ]; then
        echo "PASS $f"
        pass=$((pass + 1))
    else 
        echo "FAIL $f"
        fail=$((fail + 1))
    fi
done

echo "$pass pass, $fail fail"
if [ $fail -ne 0 ]; then
    exit 1
else
    exit 0
fi