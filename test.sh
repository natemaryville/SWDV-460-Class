#!/usr/bin/env bash
# Smoke test: the program must run and print every <title> found in books.xml.
set -u
out=$(./titles books.xml) || { echo "FAIL: titles exited with an error"; exit 1; }
echo "$out"
fail=0
while IFS= read -r t; do
  if ! grep -qF "$t" <<<"$out"; then echo "FAIL: missing title: $t"; fail=1; fi
done < <(grep -o '<title>[^<]*' books.xml | sed 's/<title>//')
[ "$fail" -eq 0 ] && echo "PASS: all titles printed"
exit $fail
