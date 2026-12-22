#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
g++ -std=c++20 -O2 main.cpp -o "$work/builder"
cat > "$work/in" <<'DATA'
Программирование
Массив <T>
Проверить экранирование
Значения A & B
if (x < 2) ++x;
chart.svg
Завершено
A|0
B|2
C|4
DATA
"$work/builder" "$work/in" "$work/page.html"
for pattern in '&lt;T&gt;' 'A &amp; B' 'x &lt; 2' '<table' 'chart.svg' '<code>';do
  grep -Fq "$pattern" "$work/page.html"
done
test "$(grep -o '<meter' "$work/page.html" | wc -l)" = 3
for n in 2 7 8;do
  head -n "$n" "$work/in" > "$work/bad"
  if [[ $n == 8 ]];then echo "D|-1" >> "$work/bad";fi
  if "$work/builder" "$work/bad" "$work/bad.html" 2>/dev/null;then exit 1;fi
  test ! -e "$work/bad.html"
done
echo "OK: HTML escaping, chart, table, invalid header, empty table, negative number"
