#include "SimilarityEngine.h"

#include <algorithm>
#include <thread>

SimilarityEngine::SimilarityEngine(const std::vector<BookProcessor>& books)
    : books_(books) {
    const size_t n = books_.size();
    matrix_.assign(n, std::vector<double>(n, 0.0));
}

double SimilarityEngine::similarity(size_t i, size_t j) const {
    if (i == j) return 0.0;

    const auto& wordsA = books_[i].topWordFrequencies();
    const auto& wordsB = books_[j].topWordFrequencies();

    // iterate the smaller map, look up in the bigger one
    const auto* smaller = &wordsA;
    const auto* larger = &wordsB;
    if (wordsB.size() < wordsA.size()) {
        smaller = &wordsB;
        larger = &wordsA;
    }

    double score = 0.0;
    for (const auto& kv : *smaller) {
        auto it = larger->find(kv.first);
        if (it != larger->end()) {
            score += kv.second + it->second;
        }
    }
    return score;
}

void SimilarityEngine::computeMatrix(unsigned int threadCount) {
    const size_t n = books_.size();
    if (n == 0) return;

    std::vector<std::pair<size_t, size_t>> pairs;
    pairs.reserve(n * (n - 1) / 2);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            pairs.emplace_back(i, j);
        }
    }

    threadCount = std::max(1u, threadCount);
    threadCount = std::min<unsigned int>(threadCount, std::max<size_t>(1, pairs.size()));

    auto worker = [&](size_t begin, size_t end) {
        for (size_t idx = begin; idx < end; ++idx) {
            const auto [i, j] = pairs[idx];
            const double s = similarity(i, j);
            matrix_[i][j] = s;
            matrix_[j][i] = s;
        }
    };

    if (threadCount <= 1) {
        worker(0, pairs.size());
        return;
    }

    std::vector<std::thread> threads;
    const size_t chunk = (pairs.size() + threadCount - 1) / threadCount;
    for (unsigned int t = 0; t < threadCount; ++t) {
        const size_t begin = t * chunk;
        const size_t end = std::min(pairs.size(), begin + chunk);
        if (begin >= end) break;
        threads.emplace_back(worker, begin, end);
    }
    for (auto& th : threads) th.join();
}

const std::vector<std::vector<double>>& SimilarityEngine::matrix() const {
    return matrix_;
}

std::vector<std::tuple<size_t, size_t, double>> SimilarityEngine::topPairs(size_t k) const {
    const size_t n = books_.size();
    std::vector<std::tuple<size_t, size_t, double>> all;
    all.reserve(n * (n - 1) / 2);

    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            all.emplace_back(i, j, matrix_[i][j]);
        }
    }

    std::sort(all.begin(), all.end(), [](const auto& a, const auto& b) {
        return std::get<2>(a) > std::get<2>(b);
    });

    if (all.size() > k) {
        all.resize(k);
    }
    return all;
}
