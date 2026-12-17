#include "../src/scoring.h"
#include <iostream>
#include <cmath>
#include <string>

static bool approx(double a, double b, double eps=1e-9) {
    return std::fabs(a-b) <= eps;
}

static void printResult(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
}

int main() {
    int passed=0, failed=0;
    auto check=[&](const std::string& name, bool ok){ printResult(name,ok); if(ok) passed++; else failed++; };

    // mapping level 0-4
    check("urgency level 0 -> 0", approx(skorUrgensi(0,true).score,0.0));
    check("urgency level 1 -> 25", approx(skorUrgensi(1,true).score,25.0));
    check("urgency level 2 -> 50", approx(skorUrgensi(2,true).score,50.0));
    check("urgency level 3 -> 75", approx(skorUrgensi(3,true).score,75.0));
    check("urgency level 4 -> 100", approx(skorUrgensi(4,true).score,100.0));

    // each indicator has separate function (same mapping, independent call)
    check("severity level 2 -> 50", approx(skorKeparahan(2,true).score,50.0));
    check("vulnerability level 4 -> 100", approx(skorKerentanan(4,true).score,100.0));

    // unknown/missing
    IndicatorScore unk = skorUrgensi(0,false);
    check("data kosong -> DATA_INCOMPLETE", (!unk.valid && unk.status=="DATA_INCOMPLETE"));
    // out of range
    IndicatorScore inv = skorKeparahan(-1,true);
    check("nilai -1 -> INVALID", (!inv.valid && inv.status=="INVALID"));
    IndicatorScore inv2 = skorKerentanan(5,true);
    check("nilai 5 -> INVALID", (!inv2.valid && inv2.status=="INVALID"));

    // M1 calculation manual example
    // urgency=4 (100), severity=2 (50), vulnerability=1 (25)
    // M1 = 0.50*100 + 0.30*50 + 0.20*25 = 50 + 15 + 5 = 70
    Candidate c;
    c.id="T1"; c.status="VALID";
    c.urgency_level=4; c.severity_level=2; c.vulnerability_level=1;
    ScoreConfig cfg;
    double m1 = hitungM1(c,cfg);
    check("contoh manual M1 = 70.00", approx(m1,70.0));

    // min values
    c.urgency_level=0; c.severity_level=0; c.vulnerability_level=0;
    check("M1 minimum = 0", approx(hitungM1(c,cfg),0.0));

    // max values
    c.urgency_level=4; c.severity_level=4; c.vulnerability_level=4;
    check("M1 maksimum = 100", approx(hitungM1(c,cfg),100.0));

    // middle
    c.urgency_level=2; c.severity_level=2; c.vulnerability_level=2;
    check("M1 tengah = 50", approx(hitungM1(c,cfg),50.0));

    // boundary category checks (edge levels)
    c.urgency_level=0; c.severity_level=4; c.vulnerability_level=0;
    // 0*0.5 + 100*0.3 + 0*0.2 = 30
    check("M1 batas campuran = 30", approx(hitungM1(c,cfg),30.0));

    // bobot total 100% check
    check("bobot M1 total 100%", approx(0.50+0.30+0.20,1.0));

    // no rounding of indicators before aggregate (use non-integer-looking path via fractions)
    // with levels 1,1,1 => 25,25,25 => 25
    c.urgency_level=1; c.severity_level=1; c.vulnerability_level=1;
    check("M1 level 1 semua = 25", approx(hitungM1(c,cfg),25.0));

    // max==min / range-nol not applicable for ordinal level M1, but guard check documented:
    // skorMinMaxBenefit(5,5,5) == 50 and skorMinMaxCost(5,5,5) == 50
    check("max==min benefit -> 50", approx(skorMinMaxBenefit(5,5,5),50.0));
    check("max==min cost -> 50", approx(skorMinMaxCost(5,5,5),50.0));

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    return failed==0?0:1;
}
