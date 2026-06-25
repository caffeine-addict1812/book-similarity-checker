# Book Similarity Checker

C++ program for Project I (Similarity Checking from Books). Takes 64 text
books and finds the 10 most similar pairs based on shared frequent words.

## The approach

For each book, count word frequencies after cleaning the text up a bit:

- only letters and digits count, letters get uppercased
- six stop words are removed: A, AND, AN, OF, IN, THE
- divide each word's count by the total word count of the book (normalized frequency)
- keep the top 100 words by frequency

Then for any two books, similarity = sum of (freq in book A + freq in book B)
for every word that shows up in both books' top-100 lists. Build this for
every pair and you get a 64x64 matrix. Sort all the pairs and take the top 10.

Diagonal is 0 since we don't care about a book's similarity to itself.

More detail + reasoning on the ambiguous parts of the spec is in
`docs/ALGORITHM.md`.

## Building

```
make
```

Needs g++ with C++17 support. There's also a CMakeLists.txt if you'd
rather use that:

```
mkdir build && cd build
cmake .. && cmake --build .
```

## Running

```
./book_similarity books output 10
```

Args are: books folder, output folder, how many top pairs to print. All
optional, defaults are `books`, `output`, `10`.

Drop your 64 .txt files into `books/` first - it's empty in the repo
(can't really commit someone else's book text to a public repo). There's
a script in `scripts/` that'll grab some public domain books off Gutenberg
if you don't have a corpus handy and just want to test it.

Output:
- `output/similarity_matrix.csv` - the full matrix
- `output/top_pairs.txt` - ranked list of the top pairs

## Testing

```
./tests/test_basic.sh
```

Runs against a small 5-book sample I made up (two of them are basically
duplicates of each other on purpose) and checks that they come out as the
top pair, plus checks the matrix is symmetric with a zero diagonal.

## Notes

- words can mix letters and digits (e.g. "COVID19" stays as one token)
- if a book has fewer than 100 distinct words after stopword removal, it
  just keeps whatever it has
- matrix computation can be split across threads (4th arg to the program),
  doesn't change the result, just speeds it up for bigger collections
- empty/unreadable files don't crash anything, they just contribute 0
  similarity everywhere
