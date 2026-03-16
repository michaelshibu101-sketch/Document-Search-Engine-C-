#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;


std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::regex wordRegex("[A-Za-z0-9]+");
    auto begin = std::sregex_iterator(text.begin(), text.end(), wordRegex);
    auto end = std::sregex_iterator();
    for (auto it = begin; it != end; ++it) {
        std::string token = it->str();
        std::transform(token.begin(), token.end(), token.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        tokens.push_back(token);
    }
    return tokens;
}

std::string readFile(const fs::path& path) {
    std::ifstream in(path);
    std::ostringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

struct DocStats {
    std::string path;
    std::unordered_map<std::string, int> termFreq;
    int totalTerms{};
};

int main(int argc, char* argv[]) {
    fs::path docsDir = argc >= 2 ? argv[1] : "docs";
    if (!fs::exists(docsDir) || !fs::is_directory(docsDir)) {
        std::cerr << "Documents folder not found: " << docsDir << '\n';
        return 1;
    }

    std::vector<DocStats> docs;
    std::unordered_map<std::string, int> docFreq;

    for (const auto& entry : fs::directory_iterator(docsDir)) {
        if (!entry.is_regular_file()) continue;
        auto text = readFile(entry.path());
        auto tokens = tokenize(text);
        if (tokens.empty()) continue;

        DocStats stat;
        stat.path = entry.path().filename().string();
        stat.totalTerms = static_cast<int>(tokens.size());
        std::set<std::string> seen;
        for (const auto& token : tokens) {
            stat.termFreq[token]++;
            seen.insert(token);
        }
        for (const auto& term : seen) docFreq[term]++;
        docs.push_back(std::move(stat));
    }

    if (docs.empty()) {
        std::cerr << "No documents found.\n";
        return 1;
    }

    std::cout << "Indexed " << docs.size() << " documents from '" << docsDir.string() << "'.\n";
    std::cout << "Type a search query, or type exit.\n\n";

    std::string query;
    while (true) {
        std::cout << "search> ";
        if (!std::getline(std::cin, query)) break;
        if (query == "exit") break;

        auto terms = tokenize(query);
        if (terms.empty()) {
            std::cout << "Enter at least one search term.\n\n";
            continue;
        }

        struct Result {
            std::string path;
            double score;
        };
        std::vector<Result> results;
        for (const auto& doc : docs) {
            double score = 0.0;
            for (const auto& term : terms) {
                auto it = doc.termFreq.find(term);
                if (it == doc.termFreq.end()) continue;
                double tf = static_cast<double>(it->second) / std::max(1, doc.totalTerms);
                double idf = std::log((1.0 + docs.size()) / (1.0 + docFreq[term])) + 1.0;
                score += tf * idf;
            }
            if (score > 0.0) results.push_back({doc.path, score});
        }

        std::sort(results.begin(), results.end(), [](const Result& a, const Result& b) {
            return a.score > b.score;
        });

        if (results.empty()) {
            std::cout << "No matches found.\n\n";
            continue;
        }

        std::cout << std::left << std::setw(24) << "Document" << std::setw(12) << "Score" << '\n';
        std::cout << std::string(36, '-') << '\n';
        for (std::size_t i = 0; i < std::min<std::size_t>(5, results.size()); ++i) {
            std::cout << std::setw(24) << results[i].path
                      << std::setw(12) << std::fixed << std::setprecision(5) << results[i].score << '\n';
        }
        std::cout << '\n';
    }

    return 0;
}
