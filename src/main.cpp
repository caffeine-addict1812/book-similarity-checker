// Project I: Similarity Checking from Books
//
// Reads .txt files from a directory (expects 64 of them), builds a
// top-100-word fingerprint for each, computes the full similarity
// matrix, and prints/writes the top 10 most similar pairs.
//
// usage: book_similarity [books_dir] [output_dir] [top_k] [threads]

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "BookProcessor.h"
#include "SimilarityEngine.h"

namespace fs = std::filesystem;

namespace {

std::vector<fs::path> collectTextFiles(const fs::path& dir) {
    std::vector<fs::path> files;
    if (!fs::exists(dir) || !fs::is_directory(dir)) {
        return files;
    }
    for (const auto& entry : fs::directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            files.push_back(entry.path());
        }
    }
    std::sort(files.begin(), files.end());
    return files;
}

bool writeMatrixCsv(const fs::path& outPath,
                     const std::vector<BookProcessor>& books,
                     const SimilarityEngine& engine) {
    std::ofstream out(outPath);
    if (!out.is_open()) return false;

    out << std::fixed << std::setprecision(6);

    out << "book";
    for (const auto& b : books) out << "," << b.title();
    out << "\n";

    const auto& m = engine.matrix();
    for (size_t i = 0; i < books.size(); ++i) {
        out << books[i].title();
        for (size_t j = 0; j < books.size(); ++j) {
            out << "," << m[i][j];
        }
        out << "\n";
    }
    return true;
}

bool writeTopPairsReport(const fs::path& outPath,
                          const std::vector<BookProcessor>& books,
                          const std::vector<std::tuple<size_t, size_t, double>>& pairs) {
    std::ofstream out(outPath);
    if (!out.is_open()) return false;

    out << std::fixed << std::setprecision(6);
    out << "Rank\tSimilarity\tBook A\tBook B\n";
    int rank = 1;
    for (const auto& [i, j, score] : pairs) {
        out << rank++ << "\t" << score << "\t" << books[i].title() << "\t" << books[j].title() << "\n";
    }
    return true;
}

} // namespace

int main(int argc, char** argv) {
    const fs::path booksDir   = (argc > 1) ? fs::path(argv[1]) : fs::path("books");
    const fs::path outputDir  = (argc > 2) ? fs::path(argv[2]) : fs::path("output");
    const size_t topK         = (argc > 3) ? static_cast<size_t>(std::stoul(argv[3])) : 10;
    unsigned int threadCount  = (argc > 4) ? static_cast<unsigned int>(std::stoul(argv[4]))
                                            : std::max(1u, std::thread::hardware_concurrency());

    std::cout << "Books directory : " << booksDir << "\n";
    std::cout << "Output directory: " << outputDir << "\n";

    std::vector<fs::path> files = collectTextFiles(booksDir);
    if (files.empty()) {
        std::cerr << "No .txt files found in '" << booksDir.string() << "'. "
                  << "Put your book files there first (see README).\n";
        return 1;
    }
    if (files.size() != 64) {
        std::cout << "found " << files.size() << " .txt files (expected 64), continuing anyway\n";
    }

    std::vector<BookProcessor> books;
    books.reserve(files.size());
    for (const auto& f : files) {
        books.emplace_back(f.string(), f.stem().string());
    }

    std::cout << "loading " << books.size() << " book(s)...\n";
    for (auto& book : books) {
        if (!book.load()) {
            std::cerr << "  couldn't open '" << book.filepath() << "', skipping\n";
        }
    }

    std::cout << "computing similarity matrix (" << threadCount << " thread(s))...\n";
    SimilarityEngine engine(books);
    engine.computeMatrix(threadCount);

    fs::create_directories(outputDir);
    const fs::path matrixPath = outputDir / "similarity_matrix.csv";
    const fs::path reportPath = outputDir / "top_pairs.txt";

    if (!writeMatrixCsv(matrixPath, books, engine)) {
        std::cerr << "failed to write " << matrixPath << "\n";
    } else {
        std::cout << "wrote " << matrixPath << "\n";
    }

    auto top = engine.topPairs(topK);

    if (!writeTopPairsReport(reportPath, books, top)) {
        std::cerr << "failed to write " << reportPath << "\n";
    } else {
        std::cout << "wrote " << reportPath << "\n";
    }

    std::cout << "\ntop " << top.size() << " most similar pairs:\n";
    std::cout << std::fixed << std::setprecision(6);
    int rank = 1;
    for (const auto& [i, j, score] : top) {
        std::cout << "  " << rank++ << ". " << books[i].title()
                  << "  <->  " << books[j].title()
                  << "   similarity = " << score << "\n";
    }

    return 0;
}
