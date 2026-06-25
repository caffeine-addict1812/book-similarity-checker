#ifndef SIMILARITY_ENGINE_H
#define SIMILARITY_ENGINE_H

#include <cstddef>
#include <tuple>
#include <vector>

#include "BookProcessor.h"

// Builds the pairwise similarity matrix for a set of loaded books and
// reports the top-K most similar pairs.
class SimilarityEngine {
public:
    explicit SimilarityEngine(const std::vector<BookProcessor>& books);

    // threadCount > 1 splits the pair list across threads, same result either way
    void computeMatrix(unsigned int threadCount = 1);

    // sum of normalized freq from both books, over words shared by their top-100 lists
    double similarity(size_t i, size_t j) const;

    const std::vector<std::vector<double>>& matrix() const;

    // top k (i, j, score) triples, i < j, sorted by score descending
    std::vector<std::tuple<size_t, size_t, double>> topPairs(size_t k) const;

private:
    const std::vector<BookProcessor>& books_;
    std::vector<std::vector<double>> matrix_;
};

#endif // SIMILARITY_ENGINE_H
