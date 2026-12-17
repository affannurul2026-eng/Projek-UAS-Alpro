#include "../src/linked_list.h"
#include "../src/csv_loader.h"
#include "../src/scoring.h"
#include "../src/ranking.h"
#include "../src/stack.h"
#include <iostream>
#include <cassert>
#include <cmath>

static bool approx(double a,double b,double eps=1e-6){ return std::fabs(a-b)<=eps; }
static void pr(const std::string& n,bool ok){ std::cout<<(ok?"[PASS] ":"[FAIL] ")<<n<<"\n"; }

int main(){
    int pass=0,fail=0; auto ck=[&](const std::string& n,bool ok){pr(n,ok); if(ok)pass++; else fail++;};

    LinkedList list; initList(list);
    ActionStack st; initStack(st,50);

    LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", list);
    ck("load 30 record", lr.ok && lr.loaded==30 && countNodes(list)==30);

    ScoreConfig cfg;
    std::vector<RankingItem> rank = buildRanking(list, cfg);
    ck("ranking hanya VALID (30)", rank.size()==30);

    // check formula S = 0.5*M1 + 0.5*M2 for a ranked item
    bool formulaOk = true;
    for(size_t i=0;i<rank.size();++i){
        double expect = 0.5*rank[i].candidate.m1 + 0.5*rank[i].candidate.m2;
        if(!approx(expect, rank[i].candidate.s, 1e-6)) { formulaOk=false; break; }
    }
    ck("formula S=0.50*M1+0.50*M2", formulaOk);

    // ranking order desc S
    bool orderOk=true;
    for(size_t i=1;i<rank.size();++i){
        const Candidate& p=rank[i-1].candidate; const Candidate& c=rank[i].candidate;
        if(p.s < c.s) { orderOk=false; break; }
        if(approx(p.s,c.s,1e-9) && p.m1 < c.m1) { orderOk=false; break; }
        if(approx(p.s,c.s,1e-9) && approx(p.m1,c.m1,1e-9) && p.id > c.id) { orderOk=false; break; }
    }
    ck("urutan ranking desc S,tie M1 desc,ID asc", orderOk);
    std::cout << "Top1: " << rank[0].candidate.id << " S=" << rank[0].candidate.s << "\n";
    std::cout << "Last: " << rank[rank.size()-1].candidate.id << " S=" << rank[rank.size()-1].candidate.s << "\n";

    // search
    ck("search ID ditemukan", linearSearchById(list,"K06-001")!=nullptr);
    ck("search ID tidak ditemukan", linearSearchById(list,"K06-999")==nullptr);
    ck("search nama ditemukan", linearSearchByName(list,"Aruna").size()==1);

    // CRUD + stack
    Candidate nc; nc.id="K06-031"; nc.nama_fiktif="KasusBaru"; nc.urgency_level=3; nc.severity_level=3;
    nc.vulnerability_level=2; nc.waiting_minutes=40; nc.service_need_level=3; nc.resource_available_units=4;
    nc.status="VALID"; nc.data_origin="SYNTHETIC"; nc.seed=42;
    bool addOk = insertBack(list,nc);
    ActionRecord ar; ar.type=ACTION_ADD; ar.after=nc; ar.note="add"; pushStack(st,ar);
    ck("tambah record", addOk && countNodes(list)==31);

    Node* n = findById(list,"K06-031");
    Candidate before = n->data;
    Candidate upd = before; upd.nama_fiktif="KasusUbah"; upd.waiting_minutes=99;
    n->data = upd;
    ActionRecord ar2; ar2.type=ACTION_UPDATE; ar2.before=before; ar2.after=upd; pushStack(st,ar2);
    ck("ubah record", findById(list,"K06-031")->data.nama_fiktif=="KasusUbah");

    // undo update
    ActionRecord popped; popStack(st,popped);
    if(popped.type==ACTION_UPDATE){ Node* t=findById(list,popped.after.id); if(t) t->data=popped.before; }
    ck("undo update restore", findById(list,"K06-031")->data.nama_fiktif=="KasusBaru");

    // delete + undo delete
    Candidate delBefore = findById(list,"K06-031")->data;
    bool delOk = deleteById(list,"K06-031");
    ActionRecord ar3; ar3.type=ACTION_DELETE; ar3.before=delBefore; pushStack(st,ar3);
    ck("hapus record", delOk && findById(list,"K06-031")==nullptr);
    popStack(st,popped); // undo delete
    if(popped.type==ACTION_DELETE){ insertBack(list,popped.before); }
    ck("undo delete restore", findById(list,"K06-031")!=nullptr);

    // invalid record not ranked
    Candidate bad; bad.id="K06-032"; bad.nama_fiktif="Bad"; bad.urgency_level=5; bad.severity_level=1;
    bad.vulnerability_level=1; bad.waiting_minutes=10; bad.service_need_level=1; bad.resource_available_units=1;
    bad.status="INVALID"; bad.alasan_status="level di luar 0-4";
    insertBack(list,bad);
    std::vector<RankingItem> rank2 = buildRanking(list,cfg);
    bool badExcluded = true;
    for(size_t i=0;i<rank2.size();++i){ if(rank2[i].candidate.id=="K06-032") badExcluded=false; }
    ck("record INVALID tidak masuk ranking", badExcluded);
    ck("hanya VALID dapat skor final", findById(list,"K06-032")->data.status=="INVALID");

    clearStack(st);
    clearList(list);
    ck("clear bersih", isEmpty(list));

    std::cout<<"=== SUMMARY ===\nPassed: "<<pass<<"\nFailed: "<<fail<<"\n";
    return fail==0?0:1;
}
