#ifndef BOOK_PROCESSOR_H
#define BOOK_PROCESSOR_H

#include <string>
#include <unordered_map>
#include <unordered_set>

// Loads one book, tokenizes it, and builds a top-100 word frequency table.
class BookProcessor {
public:
    BookProcessor(std::string filepath, std::string title);

    // returns false if file couldn't be opened
    bool load();

    const std::unordered_map<std::string, double>& topWordFrequencies() const;
    long totalWordCount() const;
    size_t distinctWordCount() const;

    const std::string& title() const;
    const std::string& filepath() const;

    static constexpr int kTopWordLimit = 100;

private:
    std::string filepath_;
    std::string title_;

    long totalWords_ = 0;
    std::unordered_map<std::string, double> topWords_;

    static const std::unordered_set<std::string> kStopWords;

    std::unordered_map<std::string, long> buildRawWordCounts() const;
};

#endif // BOOK_PROCESSOR_H
