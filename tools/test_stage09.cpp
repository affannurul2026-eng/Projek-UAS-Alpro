#include "../src/linked_list.h"
#include "../src/csv_loader.h"
#include "../src/stack.h"
#include "../src/scoring.h"
#include "../src/ranking.h"
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cmath>

static bool approx(double a,double b,double eps=1e-6){ return std::fabs(a-b)<=eps; }
static void pr(const std::string& n,bool ok){ std::cout<<(ok?"[PASS] ":"[FAIL] ")<<n<<"\n"; }

static bool sameCandidate(const Candidate& a, const Candidate& b){
    return a.id==b.id && a.nama_fiktif==b.nama_fiktif && a.urgency_level==b.urgency_level &&
           a.severity_level==b.severity_level && a.vulnerability_level==b.vulnerability_level &&
           approx(a.waiting_minutes,b.waiting_minutes) && a.service_need_level==b.service_need_level &&
           approx(a.resource_available_units,b.resource_available_units) && a.status==b.status &&
           a.note==b.note && a.data_origin==b.data_origin && a.seed==b.seed;
}

int main(){
    int pass=0,fail=0; auto ck=[&](const std::string& n,bool ok){pr(n,ok); if(ok)pass++; else fail++;};

    // Stack LIFO tests
    ActionStack st; initStack(st,3);
    ck("stack init kosong", isStackEmpty(st) && !isStackFull(st) && stackSize(st)==0);
    ActionRecord a1; a1.type=ACTION_ADD; a1.note="A1"; a1.after.id="1";
    ActionRecord a2; a2.type=ACTION_UPDATE; a2.note="A2"; a2.after.id="2";
    ActionRecord a3; a3.type=ACTION_DELETE; a3.note="A3"; a3.after.id="3";
    ActionRecord a4; a4.type=ACTION_ADD; a4.note="A4"; a4.after.id="4";
    ck("push 1", pushStack(st,a1));
    ck("push 2", pushStack(st,a2));
    ck("push 3", pushStack(st,a3));
    ck("stack full", isStackFull(st));
    ck("overflow ditolak", pushStack(st,a4)==false);
    ActionRecord top;
    ck("peek top=A3", peekStack(st,top) && top.note=="A3" && stackSize(st)==3);
    ActionRecord p;
    ck("pop LIFO A3", popStack(st,p) && p.note=="A3");
    ck("pop LIFO A2", popStack(st,p) && p.note=="A2");
    ck("pop LIFO A1", popStack(st,p) && p.note=="A1");
    ck("stack kosong setelah pop all", isStackEmpty(st));
    ck("pop kosong gagal", popStack(st,p)==false);
    ck("peek kosong gagal", peekStack(st,p)==false);
    clearStack(st);

    // Round-trip save/load
    LinkedList list; initList(list);
    LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", list);
    ck("load awal 30", lr.ok && lr.loaded==30);

    const char* outPath = "/tmp/opencode/stage09_roundtrip.csv";
    SaveResult sr = saveListToCsv(outPath, list);
    ck("save ok 30", sr.ok && sr.saved==30);

    LinkedList list2; initList(list2);
    LoadResult lr2 = loadCsvToList(outPath, list2);
    ck("load roundtrip 30", lr2.ok && lr2.loaded==30 && countNodes(list2)==30);

    // compare records in order
    bool same=true;
    Node* c1=list.head; Node* c2=list2.head;
    while(c1!=nullptr && c2!=nullptr){
        if(!sameCandidate(c1->data, c2->data)){ same=false; std::cout<<"Mismatch at "<<c1->data.id<<"\n"; break; }
        c1=c1->next; c2=c2->next;
    }
    if(c1!=nullptr || c2!=nullptr) same=false;
    ck("round-trip identik", same);

    // load failure cases
    LinkedList active; initList(active);
    Candidate base; base.id="KEEP"; base.nama_fiktif="Tetap"; base.urgency_level=1; base.severity_level=1; base.vulnerability_level=1; base.waiting_minutes=1; base.service_need_level=1; base.resource_available_units=1; base.status="VALID"; base.data_origin="SYNTHETIC"; base.seed=42;
    insertBack(active, base);

    LoadResult lf = loadCsvToList("/tmp/opencode/nope_missing.csv", active);
    ck("file tidak ditemukan ditolak", lf.ok==false);
    ck("data aktif tidak berubah saat file hilang", countNodes(active)==1 && active.head->data.id=="KEEP");

    const char* emptyPath = "/tmp/opencode/empty.csv";
    { std::ofstream o(emptyPath); o << ""; }
    LoadResult le = loadCsvToList(emptyPath, active);
    ck("file kosong ditolak", le.ok==false);
    ck("data aktif tidak berubah saat file kosong", countNodes(active)==1 && active.head->data.id=="KEEP");

    const char* badPath = "/tmp/opencode/bad.csv";
    { std::ofstream o(badPath);
      o << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
      o << "X1,A,1,1,1,10,1,1,VALID,,SYNTHETIC,42\n";
      o << "X2,B,1,1,1,xx,1,1,VALID,,SYNTHETIC,42\n";
    }
    LoadResult lb = loadCsvToList(badPath, active);
    ck("file rusak ditolak", lb.ok==false && lb.message.find("Baris 3")!=std::string::npos);
    ck("data aktif tidak berubah saat file rusak", countNodes(active)==1 && active.head->data.id=="KEEP");

    const char* shortPath = "/tmp/opencode/short.csv";
    { std::ofstream o(shortPath);
      o << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
      o << "X1,A,1,1,1\n";
    }
    LoadResult ls = loadCsvToList(shortPath, active);
    ck("field kurang ditolak", ls.ok==false && ls.message.find("kolom")!=std::string::npos);
    ck("data aktif tidak berubah saat field kurang", countNodes(active)==1 && active.head->data.id=="KEEP");

    const char* dupPath = "/tmp/opencode/dup.csv";
    { std::ofstream o(dupPath);
      o << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
      o << "D1,A,1,1,1,10,1,1,VALID,,SYNTHETIC,42\n";
      o << "D1,B,1,1,1,10,1,1,VALID,,SYNTHETIC,42\n";
    }
    LoadResult ld = loadCsvToList(dupPath, active);
    ck("ID duplikat ditolak", ld.ok==false && ld.message.find("duplikat")!=std::string::npos);
    ck("data aktif tidak berubah saat duplikat", countNodes(active)==1 && active.head->data.id=="KEEP");

    // escaping/format consistency
    LinkedList esc; initList(esc);
    Candidate e; e.id="E1"; e.nama_fiktif="Nama, \"Spesial\""; e.urgency_level=2; e.severity_level=2; e.vulnerability_level=2; e.waiting_minutes=10; e.service_need_level=2; e.resource_available_units=3; e.status="VALID"; e.note="catatan,ada,koma"; e.data_origin="SYNTHETIC"; e.seed=42;
    insertBack(esc,e);
    const char* escPath="/tmp/opencode/esc.csv";
    SaveResult se = saveListToCsv(escPath, esc);
    ck("save escaped ok", se.ok);
    LinkedList esc2; initList(esc2);
    LoadResult le2 = loadCsvToList(escPath, esc2);
    ck("load escaped ok", le2.ok && countNodes(esc2)==1);
    ck("escaped field round-trip", le2.ok && esc2.head!=nullptr && esc2.head->data.nama_fiktif=="Nama, \"Spesial\"" && esc2.head->data.note=="catatan,ada,koma");

    clearList(esc2); clearList(esc); clearList(active); clearList(list2); clearList(list);

    std::cout<<"=== SUMMARY ===\nPassed: "<<pass<<"\nFailed: "<<fail<<"\n";
    return fail==0?0:1;
}
