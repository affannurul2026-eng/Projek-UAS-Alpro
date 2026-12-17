#include "scoring.h"
#include <iostream>

static void printIndent(int depth) {
    for (int i = 0; i < depth; ++i) {
        std::cout << "  ";
    }
}

void traceEnter(const ScoreConfig& cfg, const std::string& fn) {
    if (cfg.trace) {
        printIndent(cfg.traceDepth);
        std::cout << "[CALL] -> " << fn << std::endl;
    }
}

void traceExit(const ScoreConfig& cfg, const std::string& fn) {
    if (cfg.trace) {
        printIndent(cfg.traceDepth);
        std::cout << "[RET ] <- " << fn << std::endl;
    }
}

double skorOrdinalUrgency(int level) {
    return static_cast<double>(level) * 25.0;
}

double skorMinMaxBenefit(double x, double minVal, double maxVal) {
    if (maxVal == minVal) {
        return 50.0;
    }
    return 100.0 * (x - minVal) / (maxVal - minVal);
}

double skorMinMaxCost(double x, double minVal, double maxVal) {
    if (maxVal == minVal) {
        return 50.0;
    }
    return 100.0 * (maxVal - x) / (maxVal - minVal);
}

IndicatorScore skorOrdinalLevel(const std::string& namaIndikator, int level, bool isKnown) {
    IndicatorScore out;
    if (!isKnown) {
        out.valid = false;
        out.status = "DATA_INCOMPLETE";
        out.reason = namaIndikator + " tidak diketahui/kosong";
        out.score = 0.0;
        return out;
    }
    if (level < 0 || level > 4) {
        out.valid = false;
        out.status = "INVALID";
        out.reason = namaIndikator + " di luar rentang 0-4";
        out.score = 0.0;
        return out;
    }
    out.valid = true;
    out.status = "VALID";
    out.reason = "";
    out.score = skorOrdinalUrgency(level);
    return out;
}

IndicatorScore skorUrgensi(int level, bool isKnown) {
    return skorOrdinalLevel("urgency_level", level, isKnown);
}

IndicatorScore skorKeparahan(int level, bool isKnown) {
    return skorOrdinalLevel("severity_level", level, isKnown);
}

IndicatorScore skorKerentanan(int level, bool isKnown) {
    return skorOrdinalLevel("vulnerability_level", level, isKnown);
}

IndicatorScore skorLamaAntrean(double waitingMinutes, bool isKnown, double minVal, double maxVal) {
    IndicatorScore out;
    if (!isKnown) {
        out.valid = false;
        out.status = "DATA_INCOMPLETE";
        out.reason = "waiting_minutes tidak diketahui/kosong";
        out.score = 0.0;
        return out;
    }
    if (waitingMinutes < 0.0) {
        out.valid = false;
        out.status = "INVALID";
        out.reason = "waiting_minutes bernilai negatif";
        out.score = 0.0;
        return out;
    }
    out.valid = true;
    out.status = "VALID";
    out.reason = "";
    out.score = skorMinMaxBenefit(waitingMinutes, minVal, maxVal);
    return out;
}

IndicatorScore skorKebutuhanLayanan(int level, bool isKnown) {
    return skorOrdinalLevel("service_need_level", level, isKnown);
}

IndicatorScore skorKetersediaanSumberDaya(double units, bool isKnown, double minVal, double maxVal) {
    IndicatorScore out;
    if (!isKnown) {
        out.valid = false;
        out.status = "DATA_INCOMPLETE";
        out.reason = "resource_available_units tidak diketahui/kosong";
        out.score = 0.0;
        return out;
    }
    if (units < 0.0) {
        out.valid = false;
        out.status = "INVALID";
        out.reason = "resource_available_units bernilai negatif";
        out.score = 0.0;
        return out;
    }
    out.valid = true;
    out.status = "VALID";
    out.reason = "";
    out.score = skorMinMaxCost(units, minVal, maxVal);
    return out;
}

double hitungM1(const Candidate& c, const ScoreConfig& cfg) {
    traceEnter(cfg, "hitungM1");
    ScoreConfig inner = cfg;
    inner.traceDepth = cfg.traceDepth + 1;

    traceEnter(inner, "skorUrgensi");
    IndicatorScore u = skorUrgensi(c.urgency_level, true);
    traceExit(inner, "skorUrgensi");

    traceEnter(inner, "skorKeparahan");
    IndicatorScore sv = skorKeparahan(c.severity_level, true);
    traceExit(inner, "skorKeparahan");

    traceEnter(inner, "skorKerentanan");
    IndicatorScore v = skorKerentanan(c.vulnerability_level, true);
    traceExit(inner, "skorKerentanan");

    double m1 = 0.50 * u.score + 0.30 * sv.score + 0.20 * v.score;
    traceExit(cfg, "hitungM1");
    return m1;
}

double hitungM2(const Candidate& c, double minWait, double maxWait, double minRes, double maxRes, const ScoreConfig& cfg) {
    traceEnter(cfg, "hitungM2");
    ScoreConfig inner = cfg;
    inner.traceDepth = cfg.traceDepth + 1;

    traceEnter(inner, "skorLamaAntrean");
    IndicatorScore w = skorLamaAntrean(c.waiting_minutes, true, minWait, maxWait);
    traceExit(inner, "skorLamaAntrean");

    traceEnter(inner, "skorKebutuhanLayanan");
    IndicatorScore n = skorKebutuhanLayanan(c.service_need_level, true);
    traceExit(inner, "skorKebutuhanLayanan");

    traceEnter(inner, "skorKetersediaanSumberDaya");
    IndicatorScore r = skorKetersediaanSumberDaya(c.resource_available_units, true, minRes, maxRes);
    traceExit(inner, "skorKetersediaanSumberDaya");

    double m2 = 0.40 * w.score + 0.40 * n.score + 0.20 * r.score;
    traceExit(cfg, "hitungM2");
    return m2;
}

double hitungS(double m1, double m2, const ScoreConfig& cfg) {
    traceEnter(cfg, "hitungS");
    double s = 0.50 * m1 + 0.50 * m2;
    traceExit(cfg, "hitungS");
    return s;
}

void hitungSemuaSkor(LinkedList& list, const ScoreConfig& cfg) {
    traceEnter(cfg, "hitungSemuaSkor");

    bool hasValid = false;
    double minWait = 0.0;
    double maxWait = 0.0;
    double minRes = 0.0;
    double maxRes = 0.0;

    Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.status == "VALID") {
            if (!hasValid) {
                minWait = cur->data.waiting_minutes;
                maxWait = cur->data.waiting_minutes;
                minRes = cur->data.resource_available_units;
                maxRes = cur->data.resource_available_units;
                hasValid = true;
            } else {
                if (cur->data.waiting_minutes < minWait) minWait = cur->data.waiting_minutes;
                if (cur->data.waiting_minutes > maxWait) maxWait = cur->data.waiting_minutes;
                if (cur->data.resource_available_units < minRes) minRes = cur->data.resource_available_units;
                if (cur->data.resource_available_units > maxRes) maxRes = cur->data.resource_available_units;
            }
        }
        cur = cur->next;
    }

    ScoreConfig inner = cfg;
    inner.traceDepth = cfg.traceDepth + 1;
    cur = list.head;
    while (cur != nullptr) {
        if (cur->data.status == "VALID") {
            traceEnter(inner, "hitungSkorRecord(" + cur->data.id + ")");
            ScoreConfig deeper = inner;
            deeper.traceDepth = inner.traceDepth + 1;
            cur->data.m1 = hitungM1(cur->data, deeper);
            cur->data.m2 = hitungM2(cur->data, minWait, maxWait, minRes, maxRes, deeper);
            cur->data.s = hitungS(cur->data.m1, cur->data.m2, deeper);
            traceExit(inner, "hitungSkorRecord(" + cur->data.id + ")");
        }
        cur = cur->next;
    }

    traceExit(cfg, "hitungSemuaSkor");
}
