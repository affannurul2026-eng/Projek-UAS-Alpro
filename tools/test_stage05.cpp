#include "../src/linked_list.h"
#include "../src/ranking.h"
#include "../src/scoring.h"
#include <iostream>
#include <vector>
#include <cassert>

static void printResult(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
}

static Candidate makeC(const std::string& id, const std::string& name, double s, double m1, double m2) {
    Candidate c;
    c.id = id; c.nama_fiktif = name; c.status = "VALID";
    c.urgency_level=2; c.severity_level=2; c.vulnerability_level=2;
    c.waiting_minutes=30; c.service_need_level=2; c.resource_available_units=5;
    c.data_origin="SYNTHETIC"; c.seed=42;
    c.s=s; c.m1=m1; c.m2=m2;
    return c;
}

int main() {
    int passed=0, failed=0;
    auto check=[&](const std::string& name, bool ok){ printResult(name,ok); if(ok) passed++; else failed++; };

    // Selection sort: empty
    std::vector<RankingItem> empty;
    selectionSortRanking(empty);
    check("sort kosong: size 0", empty.size()==0);

    // single element
    std::vector<RankingItem> one;
    RankingItem r1; r1.candidate = makeC("A01","Satu",50,50,50); one.push_back(r1);
    selectionSortRanking(one);
    check("sort 1 elemen: tetap", one.size()==1 && one[0].candidate.id=="A01");

    // reverse order
    std::vector<RankingItem> rev;
    RankingItem a; a.candidate=makeC("A01","A",10,10,10);
    RankingItem b; b.candidate=makeC("A02","B",30,30,30);
    RankingItem c; c.candidate=makeC("A03","C",20,20,20);
    rev.push_back(a); rev.push_back(b); rev.push_back(c);
    // currently 10,30,20 -> should become 30,20,10
    selectionSortRanking(rev);
    check("sort reverse/acak: urut desc S", rev[0].candidate.id=="A02" && rev[1].candidate.id=="A03" && rev[2].candidate.id=="A01");

    // tie-break: S same -> M1 desc
    std::vector<RankingItem> tie1;
    RankingItem t1; t1.candidate=makeC("T01","T1",80,60,100);
    RankingItem t2; t2.candidate=makeC("T02","T2",80,70,90);
    tie1.push_back(t1); tie1.push_back(t2);
    selectionSortRanking(tie1);
    check("tie S -> M1 desc", tie1[0].candidate.id=="T02" && tie1[1].candidate.id=="T01");

    // tie-break: S,M1 same -> ID asc (sesuai spesifikasi tahap 05)
    std::vector<RankingItem> tie2;
    RankingItem t3; t3.candidate=makeC("T04","T3",80,70,50);
    RankingItem t4; t4.candidate=makeC("T03","T4",80,70,90);
    tie2.push_back(t3); tie2.push_back(t4);
    selectionSortRanking(tie2);
    check("tie S,M1 -> ID asc", tie2[0].candidate.id=="T03" && tie2[1].candidate.id=="T04");

    // tie-break: S,M1,M2 same -> ID asc
    std::vector<RankingItem> tie3;
    RankingItem t5; t5.candidate=makeC("K06-012","T5",70,70,70);
    RankingItem t6; t6.candidate=makeC("K06-011","T6",70,70,70);
    tie3.push_back(t5); tie3.push_back(t6);
    selectionSortRanking(tie3);
    check("tie S,M1,M2 -> ID asc", tie3[0].candidate.id=="K06-011" && tie3[1].candidate.id=="K06-012");

    // Linear search on linked list
    LinkedList list; initList(list);
    // empty
    check("search kosong: ID null", linearSearchById(list,"K06-001")==nullptr);
    check("search kosong: nama kosong", linearSearchByName(list,"Aruna").empty());

    Candidate c1 = makeC("K06-001","PasienFiktif_Aruna",0,0,0);
    Candidate c2 = makeC("K06-002","PasienFiktif_Bima",0,0,0);
    Candidate c3 = makeC("K06-003","PasienFiktif_Citra",0,0,0);
    insertBack(list,c1); insertBack(list,c2); insertBack(list,c3);

    check("search ID ditemukan", linearSearchById(list,"K06-002")!=nullptr && linearSearchById(list,"K06-002")->data.nama_fiktif=="PasienFiktif_Bima");
    check("search ID tidak ditemukan", linearSearchById(list,"K06-999")==nullptr);
    std::vector<Node*> found = linearSearchByName(list,"bima");
    check("search nama ditemukan (case-insensitive substring)", found.size()==1 && found[0]->data.id=="K06-002");
    check("search nama tidak ditemukan", linearSearchByName(list,"Zzz").empty());
    std::vector<Node*> found2 = linearSearchByName(list,"PasienFiktif");
    check("search nama sebagian: multi hasil", found2.size()==3);

    // call stack trace smoke test (capture behavior by running showRanking on small list)
    std::cout << "=== TRACE DEMO (showRanking) ===\n";
    ScoreConfig cfg; cfg.trace = true; cfg.traceDepth = 0;
    showRanking(list, cfg);
    std::cout << "=== END TRACE ===\n";
    check("showRanking jalan (smoke)", true);

    clearList(list);

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    return failed==0?0:1;
}
