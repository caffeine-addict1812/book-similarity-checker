#include "BookProcessor.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <vector>

const std::unordered_set<std::string> BookProcessor::kStopWords = {
    "A", "AND", "AN", "OF", "IN", "THE"
};

BookProcessor::BookProcessor(std::string filepath, std::string title)
    : filepath_(std::move(filepath)), title_(std::move(title)) {}

const std::string& BookProcessor::title() const { return title_; }
const std::string& BookProcessor::filepath() const { return filepath_; }
long BookProcessor::totalWordCount() const { return totalWords_; }
size_t BookProcessor::distinctWordCount() const { return topWords_.size(); }

const std::unordered_map<std::string, double>& BookProcessor::topWordFrequencies() const {
    return topWords_;
}

std::unordered_map<std::string, long> BookProcessor::buildRawWordCounts() const {
    std::unordered_map<std::string, long> counts;

    std::ifstream file(filepath_, std::ios::binary);
    if (!file.is_open()) {
        return counts;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    const std::string content = ss.str();

    std::string token;
    token.reserve(32);

    auto flushToken = [&]() {
        if (!token.empty()) {
            if (kStopWords.find(token) == kStopWords.end()) {
                counts[token]++;
            }
            token.clear();
        }
    };

    // only letters (uppercased) and digits make it into a token,
    // everything else just ends whatever token we're building
    for (unsigned char ch : content) {
        if (std::isalpha(ch)) {
            token.push_back(static_cast<char>(std::toupper(ch)));
        } else if (std::isdigit(ch)) {
            token.push_back(static_cast<char>(ch));
        } else {
            flushToken();
        }
    }
    flushToken(); // last token might run right up to EOF

    return counts;
}

bool BookProcessor::load() {
    std::ifstream probe(filepath_);
    if (!probe.is_open()) {
        return false;
    }
    probe.close();

    std::unordered_map<std::string, long> rawCounts = buildRawWordCounts();

    totalWords_ = 0;
    for (const auto& kv : rawCounts) {
        totalWords_ += kv.second;
    }

    // sort by count desc, alphabetical for ties so results are repeatable
    std::vector<std::pair<std::string, long>> entries(rawCounts.begin(), rawCounts.end());
    std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    topWords_.clear();
    const size_t limit = std::min(entries.size(), static_cast<size_t>(kTopWordLimit));
    for (size_t i = 0; i < limit; ++i) {
        const double normalized = totalWords_ > 0
            ? static_cast<double>(entries[i].second) / static_cast<double>(totalWords_)
            : 0.0;
        topWords_[entries[i].first] = normalized;
    }

    return true;
}
