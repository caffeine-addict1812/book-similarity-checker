#!/usr/bin/env bash
# grabs a handful of public domain books from Project Gutenberg into books/
# so there's something real to test against. needs internet + curl.
# add more ids to the array below to get closer to 64.

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BOOKS_DIR="$PROJECT_ROOT/books"
mkdir -p "$BOOKS_DIR"

GUTENBERG_IDS=(
    "1342:pride_and_prejudice"
    "11:alice_in_wonderland"
    "84:frankenstein"
    "1661:sherlock_holmes_adventures"
    "2701:moby_dick"
    "98:tale_of_two_cities"
    "1080:modest_proposal"
    "76:huckleberry_finn"
    "345:dracula"
    "2554:crime_and_punishment"
)

echo "downloading ${#GUTENBERG_IDS[@]} books into $BOOKS_DIR"

for entry in "${GUTENBERG_IDS[@]}"; do
    id="${entry%%:*}"
    slug="${entry#*:}"
    out="$BOOKS_DIR/${slug}.txt"
    url="https://www.gutenberg.org/files/${id}/${id}-0.txt"

    if [ -f "$out" ]; then
        echo "  already have $slug"
        continue
    fi

    echo "  $slug"
    if ! curl -fsSL "$url" -o "$out"; then
        alt_url="https://www.gutenberg.org/cache/epub/${id}/pg${id}.txt"
        curl -fsSL "$alt_url" -o "$out" || {
            echo "    failed to get $slug, skipping"
            rm -f "$out"
        }
    fi
done

echo "done - check $BOOKS_DIR"
