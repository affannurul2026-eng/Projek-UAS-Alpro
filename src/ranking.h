#ifndef RANKING_H
#define RANKING_H

#include "linked_list.h"
#include "scoring.h"
#include <vector>

struct RankingItem {
    Candidate candidate;
};

bool lebihPrioritas(const Candidate& a, const Candidate& b);
void selectionSortRanking(std::vector<RankingItem>& arr);
std::vector<RankingItem> buildRanking(LinkedList& list, const ScoreConfig& cfg);
void displayRanking(const std::vector<RankingItem>& arr);
void showRanking(LinkedList& list, const ScoreConfig& cfg);

Node* linearSearchById(LinkedList& list, const std::string& id);
std::vector<Node*> linearSearchByName(LinkedList& list, const std::string& keyword);

#endif
