#include "ranking.h"
#include <iostream>
#include <iomanip>

static bool containsText(const std::string& text, const std::string& keyword) {
    if (keyword.empty()) return true;
    if (keyword.size() > text.size()) return false;
    for (size_t i = 0; i + keyword.size() <= text.size(); ++i) {
        bool match = true;
        for (size_t j = 0; j < keyword.size(); ++j) {
            char a = text[i + j];
            char b = keyword[j];
            if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
            if (a != b) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

bool lebihPrioritas(const Candidate& a, const Candidate& b) {
    if (a.s != b.s) return a.s > b.s;
    if (a.m1 != b.m1) return a.m1 > b.m1;
    return a.id < b.id;
}

void selectionSortRanking(std::vector<RankingItem>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            if (lebihPrioritas(arr[static_cast<size_t>(j)].candidate, arr[static_cast<size_t>(best)].candidate)) {
                best = j;
            }
        }
        if (best != i) {
            RankingItem temp = arr[static_cast<size_t>(i)];
            arr[static_cast<size_t>(i)] = arr[static_cast<size_t>(best)];
            arr[static_cast<size_t>(best)] = temp;
        }
    }
}

std::vector<RankingItem> buildRanking(LinkedList& list, const ScoreConfig& cfg) {
    traceEnter(cfg, "buildRanking");
    ScoreConfig inner = cfg;
    inner.traceDepth = cfg.traceDepth + 1;

    hitungSemuaSkor(list, inner);

    std::vector<RankingItem> arr;
    const Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.status == "VALID") {
            RankingItem item;
            item.candidate = cur->data;
            arr.push_back(item);
        }
        cur = cur->next;
    }

    traceEnter(inner, "selectionSortRanking");
    selectionSortRanking(arr);
    traceExit(inner, "selectionSortRanking");

    traceExit(cfg, "buildRanking");
    return arr;
}

void displayRanking(const std::vector<RankingItem>& arr) {
    std::cout << std::left
              << std::setw(5) << "Rank"
              << std::setw(8) << "ID"
              << std::setw(20) << "Nama"
              << std::setw(10) << "M1"
              << std::setw(10) << "M2"
              << std::setw(10) << "S" << "\n";
    for (size_t i = 0; i < arr.size(); ++i) {
        const Candidate& c = arr[i].candidate;
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(8) << c.id
                  << std::setw(20) << c.nama_fiktif
                  << std::fixed << std::setprecision(2)
                  << std::setw(10) << c.m1
                  << std::setw(10) << c.m2
                  << std::setw(10) << c.s << "\n";
    }
}

void showRanking(LinkedList& list, const ScoreConfig& cfg) {
    traceEnter(cfg, "showRanking");
    ScoreConfig inner = cfg;
    inner.traceDepth = cfg.traceDepth + 1;

    std::vector<RankingItem> arr = buildRanking(list, inner);

    traceEnter(inner, "displayRanking");
    displayRanking(arr);
    traceExit(inner, "displayRanking");

    traceExit(cfg, "showRanking");
}

Node* linearSearchById(LinkedList& list, const std::string& id) {
    Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

std::vector<Node*> linearSearchByName(LinkedList& list, const std::string& keyword) {
    std::vector<Node*> results;
    Node* cur = list.head;
    while (cur != nullptr) {
        if (containsText(cur->data.nama_fiktif, keyword)) {
            results.push_back(cur);
        }
        cur = cur->next;
    }
    return results;
}
