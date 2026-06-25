# Algorithm notes

The spec is a little vague in a couple of places, so here's exactly what
this code does.

## Tokenizing

Going character by character through the file:
- letter -> uppercase it, add to current token
- digit -> add to current token as-is
- anything else -> end the current token

So "COVID19" or "Room101" stay as single tokens. Punctuation, spaces,
newlines etc. all just split words apart.

## Stop words

A, AND, AN, OF, IN, THE get thrown out before anything else happens -
they don't get counted, they don't count toward total word count, none
of it.

## Normalizing + top 100

count(word) / total_words_in_book(after removing stopwords) = normalized
frequency. Sort words by count (alphabetical for ties so it's
reproducible), take the top 100.

## Similarity index

This is the part that's worded ambiguously in the assignment:
"sum of normalize value of all the frequent words occurred in both the
files"

What I went with: take the words that show up in BOTH books' top-100
lists, and for each of those words add up both books' normalized
frequencies for it.

```
similarity(A, B) = sum over shared words w of [ freqA(w) + freqB(w) ]
```

The other reasonable reading would be to only count one side's frequency,
or just count how many words overlap, but those throw away information
about how strongly each word is actually used in each book. This way two
books that both lean heavily on the same words score higher than two that
just barely share words at low frequency.

Self-similarity is just defined as 0 and never shows up in the results,
per the assignment (exclude self pairs).

Matrix ends up symmetric, since similarity(A,B) == similarity(B,A).

## Performance

Nothing about this is slow for 64 books - it's at most 100x100 lookups
per pair times ~2000 pairs, basically instant. The matrix build can be
split across threads if you want (see the threads arg), but honestly for
64 books you won't notice the difference.
