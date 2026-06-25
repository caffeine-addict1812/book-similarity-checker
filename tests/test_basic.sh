#!/usr/bin/env bash
# builds the project and runs it on the sample books in tests/sample_books
# checks that the two near-duplicate books come out as the top pair, and
# that the matrix is symmetric with a zero diagonal

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

echo "building..."
make clean >/dev/null
make

TEST_OUT="$(mktemp -d)"
echo "running on tests/sample_books -> $TEST_OUT"
./book_similarity tests/sample_books "$TEST_OUT" 10 2

echo
echo "checking top pair..."
TOP_LINE=$(sed -n '2p' "$TEST_OUT/top_pairs.txt")
echo "$TOP_LINE"

if echo "$TOP_LINE" | grep -q "fox_and_dog_v1" && echo "$TOP_LINE" | grep -q "fox_and_dog_v2"; then
    echo "ok - top pair is the two near-duplicate books"
else
    echo "FAIL: expected fox_and_dog_v1 <-> fox_and_dog_v2 as top pair"
    exit 1
fi

echo
echo "checking matrix is symmetric with zero diagonal..."
python3 - "$TEST_OUT/similarity_matrix.csv" << 'PYEOF'
import csv, sys

path = sys.argv[1]
with open(path) as f:
    rows = list(csv.reader(f))

data = [[float(x) for x in row[1:]] for row in rows[1:]]
n = len(data)

ok = True
for i in range(n):
    if abs(data[i][i]) > 1e-9:
        print(f"FAIL: diagonal[{i}] = {data[i][i]}")
        ok = False
    for j in range(n):
        if abs(data[i][j] - data[j][i]) > 1e-9:
            print(f"FAIL: not symmetric at ({i},{j})")
            ok = False

if not ok:
    sys.exit(1)
print("ok")
PYEOF

echo
echo "all tests passed"
