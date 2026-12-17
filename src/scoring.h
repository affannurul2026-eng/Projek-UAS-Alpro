#ifndef SCORING_H
#define SCORING_H

#include "linked_list.h"
#include <string>

struct ScoreConfig {
    bool trace;
    int traceDepth;
    ScoreConfig() : trace(false), traceDepth(0) {}
};

struct IndicatorScore {
    double score;
    bool valid;
    std::string status;
    std::string reason;
    IndicatorScore() : score(0.0), valid(false), status("DATA_INCOMPLETE"), reason("") {}
};

void traceEnter(const ScoreConfig& cfg, const std::string& fn);
void traceExit(const ScoreConfig& cfg, const std::string& fn);

double skorOrdinalUrgency(int level);
double skorMinMaxBenefit(double x, double minVal, double maxVal);
double skorMinMaxCost(double x, double minVal, double maxVal);

IndicatorScore skorOrdinalLevel(const std::string& namaIndikator, int level, bool isKnown);
IndicatorScore skorUrgensi(int level, bool isKnown);
IndicatorScore skorKeparahan(int level, bool isKnown);
IndicatorScore skorKerentanan(int level, bool isKnown);

IndicatorScore skorLamaAntrean(double waitingMinutes, bool isKnown, double minVal, double maxVal);
IndicatorScore skorKebutuhanLayanan(int level, bool isKnown);
IndicatorScore skorKetersediaanSumberDaya(double units, bool isKnown, double minVal, double maxVal);

double hitungM1(const Candidate& c, const ScoreConfig& cfg);
double hitungM2(const Candidate& c, double minWait, double maxWait, double minRes, double maxRes, const ScoreConfig& cfg);
double hitungS(double m1, double m2, const ScoreConfig& cfg);

void hitungSemuaSkor(LinkedList& list, const ScoreConfig& cfg);

#endif
