#include "../src/linked_list.h"
#include "../src/csv_loader.h"
#include "../src/scoring.h"
#include "../src/ranking.h"
#include "../src/stack.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

static bool approx(double a,double b,double eps=1e-6){ return std::fabs(a-b)<=eps; }
static void pr(const std::string& n,bool ok){ std::cout<<(ok?"[PASS] ":"[FAIL] ")<<n<<"\n"; }

int main(){
    int pass=0,fail=0; auto ck=[&](const std::string& n,bool ok){pr(n,ok); if(ok)pass++; else fail++;};

    // Dataset 30, unique IDs, ranges
    LinkedList list; initList(list);
    LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", list);
    ck("T10-01 load 30 rows", lr.ok && lr.total_rows==30 && lr.loaded==30);
    ck("T10-02 count 30", countNodes(list)==30);

    // unique IDs
    bool unique=true;
    {
        std::vector<std::string> ids;
        Node* c=list.head; while(c){ ids.push_back(c->data.id); c=c->next; }
        for(size_t i=0;i<ids.size();++i) for(size_t j=i+1;j<ids.size();++j) if(ids[i]==ids[j]) unique=false;
        ck("T10-03 ID unik", unique && ids.size()==30);
    }

    // range/category check
    bool rangesOk=true; bool allValid=true;
    Node* cur=list.head;
    while(cur){
        const Candidate& c=cur->data;
        if(c.status!="VALID") allValid=false;
        if(c.urgency_level<0||c.urgency_level>4) rangesOk=false;
        if(c.severity_level<0||c.severity_level>4) rangesOk=false;
        if(c.vulnerability_level<0||c.vulnerability_level>4) rangesOk=false;
        if(c.service_need_level<0||c.service_need_level>4) rangesOk=false;
        if(c.waiting_minutes<0) rangesOk=false;
        if(c.resource_available_units<0) rangesOk=false;
        cur=cur->next;
    }
    ck("T10-04 semua rentang valid", rangesOk);
    ck("T10-05 semua status VALID (dataset utama)", allValid);

    // scoring formula
    ScoreConfig cfg;
    std::vector<RankingItem> rank = buildRanking(list,cfg);
    ck("T10-06 ranking 30 VALID", rank.size()==30);
    bool formulaOk=true;
    for(size_t i=0;i<rank.size();++i){
        double expect = 0.5*rank[i].candidate.m1 + 0.5*rank[i].candidate.m2;
        if(!approx(expect, rank[i].candidate.s, 1e-6)) formulaOk=false;
    }
    ck("T10-07 formula S=0.5*M1+0.5*M2", formulaOk);

    // tie case K06-011 vs K06-012 (same inputs => tie on S/M1/M2, ID asc)
    int pos11=-1,pos12=-1;
    for(size_t i=0;i<rank.size();++i){
        if(rank[i].candidate.id=="K06-011") pos11=(int)i;
        if(rank[i].candidate.id=="K06-012") pos12=(int)i;
    }
    ck("T10-08 tie-break ID asc (011 before 012)", pos11!=-1 && pos12!=-1 && pos11 < pos12 && approx(rank[pos11].candidate.s, rank[pos12].candidate.s,1e-6));

    // sort order
    bool orderOk=true;
    for(size_t i=1;i<rank.size();++i){
        const Candidate& p=rank[i-1].candidate; const Candidate& c=rank[i].candidate;
        if(p.s < c.s - 1e-9) orderOk=false;
        else if(approx(p.s,c.s,1e-9)){
            if(p.m1 < c.m1 - 1e-9) orderOk=false;
            else if(approx(p.m1,c.m1,1e-9) && p.id > c.id) orderOk=false;
        }
    }
    ck("T10-09 urutan sort benar", orderOk);

    // searching
    ck("T10-10 search ID ada", linearSearchById(list,"K06-015")!=nullptr);
    ck("T10-11 search ID tidak ada", linearSearchById(list,"K06-999")==nullptr);
    ck("T10-12 search nama ada", linearSearchByName(list,"Bima").size()==1);
    ck("T10-13 search nama tidak ada", linearSearchByName(list,"ZZZZ").empty());

    // CRUD
    Candidate n; n.id="K06-031"; n.nama_fiktif="Baru"; n.urgency_level=2; n.severity_level=2; n.vulnerability_level=2; n.waiting_minutes=30; n.service_need_level=2; n.resource_available_units=5; n.status="VALID"; n.data_origin="SYNTHETIC"; n.seed=42;
    ck("T10-14 tambah valid", insertBack(list,n) && countNodes(list)==31);
    Candidate dup=n; ck("T10-15 duplikat ditolak", insertBack(list,dup)==false);
    Candidate up=n; up.nama_fiktif="BaruUbah"; ck("T10-16 ubah ada", updateById(list,"K06-031",up));
    ck("T10-17 ubah tidak ada", updateById(list,"K06-999",up)==false);
    ck("T10-18 hapus ada", deleteById(list,"K06-031") && findById(list,"K06-031")==nullptr);
    ck("T10-19 hapus tidak ada", deleteById(list,"K06-999")==false);

    // invalid/incomplete not ranked
    Candidate bad; bad.id="BAD1"; bad.nama_fiktif="Bad"; bad.urgency_level=5; bad.severity_level=1; bad.vulnerability_level=1; bad.waiting_minutes=10; bad.service_need_level=1; bad.resource_available_units=1; bad.status="INVALID"; bad.alasan_status="level di luar 0-4";
    insertBack(list,bad);
    Candidate inc; inc.id="INC1"; inc.nama_fiktif="Inc"; inc.urgency_level=1; inc.severity_level=1; inc.vulnerability_level=1; inc.waiting_minutes=10; inc.service_need_level=1; inc.resource_available_units=1; inc.status="DATA_INCOMPLETE"; inc.alasan_status="field kosong";
    insertBack(list,inc);
    std::vector<RankingItem> rank2=buildRanking(list,cfg);
    bool noBad=true; for(size_t i=0;i<rank2.size();++i){ if(rank2[i].candidate.id=="BAD1"||rank2[i].candidate.id=="INC1") noBad=false; }
    ck("T10-20 INVALID/DATA_INCOMPLETE tidak masuk ranking", noBad && rank2.size()==30);

    // empty/boundary cases on list
    LinkedList empty; initList(empty);
    ck("T10-21 sort list kosong aman", (selectionSortRanking(*(new std::vector<RankingItem>())), true)); // trivial
    std::vector<RankingItem> e; selectionSortRanking(e); ck("T10-22 sort vector kosong", e.empty());
    ck("T10-23 search list kosong", linearSearchById(empty,"X")==nullptr);

    // invalid input parsing boundaries via loader
    const char* badRange="/tmp/opencode/badrange.csv";
    { std::ofstream o(badRange); o<<"id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
      o<<"B1,X,5,1,1,1,1,1,VALID,,SYNTHETIC,42\n"; }
    LinkedList l2; initList(l2); LoadResult r2=loadCsvToList(badRange,l2);
    ck("T10-24 loader terima tapi set INVALID untuk out-of-range", r2.ok && countNodes(l2)==1 && l2.head->data.status=="INVALID");

    const char* negPath="/tmp/opencode/neg.csv";
    { std::ofstream o(negPath); o<<"id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
      o<<"B2,X,1,1,1,-5,1,1,VALID,,SYNTHETIC,42\n"; }
    LinkedList l3; initList(l3); LoadResult r3=loadCsvToList(negPath,l3);
    ck("T10-25 loader set INVALID untuk negatif", r3.ok && l3.head->data.status=="INVALID");

    // stack LIFO / overflow
    ActionStack st; initStack(st,2);
    ActionRecord a1; a1.type=ACTION_ADD; a1.note="1"; ActionRecord a2=a1; a2.note="2"; ActionRecord a3=a1; a3.note="3";
    pushStack(st,a1); pushStack(st,a2);
    ck("T10-26 stack overflow ditolak", pushStack(st,a3)==false);
    ActionRecord p; popStack(st,p); ck("T10-27 stack LIFO", p.note=="2");

    clearStack(st); clearList(l3); clearList(l2); clearList(empty); clearList(list);
    std::cout<<"=== SUMMARY ===\nPassed: "<<pass<<"\nFailed: "<<fail<<"\n";
    return fail==0?0:1;
}
