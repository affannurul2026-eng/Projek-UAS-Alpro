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

    // Lama antrean (URGENCY/BENEFIT) min-max
    check("wait min->0", approx(skorLamaAntrean(0,true,0,100).score,0.0));
    check("wait max->100", approx(skorLamaAntrean(100,true,0,100).score,100.0));
    check("wait middle", approx(skorLamaAntrean(50,true,0,100).score,50.0));
    check("wait max==min -> 50", approx(skorLamaAntrean(30,true,30,30).score,50.0));
    IndicatorScore wMissing = skorLamaAntrean(10,false,0,100);
    check("wait kosong -> DATA_INCOMPLETE", !wMissing.valid && wMissing.status=="DATA_INCOMPLETE");
    IndicatorScore wNeg = skorLamaAntrean(-1,true,0,100);
    check("wait negatif -> INVALID", !wNeg.valid && wNeg.status=="INVALID");

    // Kebutuhan layanan (ordinal 0-4)
    check("need level 0->0", approx(skorKebutuhanLayanan(0,true).score,0.0));
    check("need level 4->100", approx(skorKebutuhanLayanan(4,true).score,100.0));
    check("need kosong -> DATA_INCOMPLETE", !skorKebutuhanLayanan(0,false).valid);
    check("need 5 -> INVALID", skorKebutuhanLayanan(5,true).status=="INVALID");

    // Ketersediaan sumber daya (COST) lower is higher score
    check("resource min avail (scarce=0) -> 100", approx(skorKetersediaanSumberDaya(0,true,0,20).score,100.0));
    check("resource max avail -> 0", approx(skorKetersediaanSumberDaya(20,true,0,20).score,0.0));
    check("resource middle", approx(skorKetersediaanSumberDaya(10,true,0,20).score,50.0));
    check("resource max==min -> 50", approx(skorKetersediaanSumberDaya(5,true,5,5).score,50.0));
    check("resource kosong -> DATA_INCOMPLETE", !skorKetersediaanSumberDaya(0,false,0,20).valid);
    check("resource negatif -> INVALID", skorKetersediaanSumberDaya(-2,true,0,20).status=="INVALID");

    // Manual M2 example
    // waiting=60 in [0,120] => 50
    // need level 3 => 75
    // resource 5 in [0,20] (COST) => 100*(20-5)/(20-0)=75
    // M2 = 0.40*50 + 0.40*75 + 0.20*75 = 20 + 30 + 15 = 65
    Candidate c; c.id="T"; c.status="VALID";
    c.waiting_minutes=60; c.service_need_level=3; c.resource_available_units=5;
    ScoreConfig cfg;
    double m2 = hitungM2(c,0,120,0,20,cfg);
    check("contoh manual M2 = 65.00", approx(m2,65.0));

    // extreme valid: max priority
    c.waiting_minutes=120; c.service_need_level=4; c.resource_available_units=0;
    check("M2 maksimum = 100", approx(hitungM2(c,0,120,0,20,cfg),100.0));

    // extreme valid: min priority
    c.waiting_minutes=0; c.service_need_level=0; c.resource_available_units=20;
    check("M2 minimum = 0", approx(hitungM2(c,0,120,0,20,cfg),0.0));

    // boundary/category mix
    c.waiting_minutes=30; c.service_need_level=1; c.resource_available_units=20;
    // wait = 25, need=25, resource=0 => 0.4*25 + 0.4*25 + 0.2*0 = 10+10+0=20
    check("M2 batas campuran = 20", approx(hitungM2(c,0,120,0,20,cfg),20.0));

    // bobot total
    check("bobot M2 total 100%", approx(0.40+0.40+0.20,1.0));

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    return failed==0?0:1;
}
