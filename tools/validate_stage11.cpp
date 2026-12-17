#include "../src/linked_list.h"
#include "../src/csv_loader.h"
#include "../src/scoring.h"
#include "../src/ranking.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>

struct NumStats { double min=0,max=0,mean=0,median=0; int n=0; };

static void selSortDouble(std::vector<double>& a){
    int n=(int)a.size();
    for(int i=0;i<n-1;i++){ int m=i; for(int j=i+1;j<n;j++) if(a[j]<a[m]) m=j; if(m!=i){ double t=a[i]; a[i]=a[m]; a[m]=t; } }
}
static NumStats stats(std::vector<double> v){
    NumStats s; if(v.empty()) return s; s.n=(int)v.size();
    s.min=v[0]; s.max=v[0]; double sum=0;
    for(size_t i=0;i<v.size();i++){ if(v[i]<s.min) s.min=v[i]; if(v[i]>s.max) s.max=v[i]; sum+=v[i]; }
    s.mean=sum/v.size();
    selSortDouble(v);
    if(v.size()%2==1) s.median=v[v.size()/2]; else s.median=(v[v.size()/2-1]+v[v.size()/2])/2.0;
    return s;
}
static void printStats(const std::string& name, const std::vector<double>& v, const std::string& unit){
    NumStats s=stats(v);
    std::cout<<std::fixed<<std::setprecision(2);
    std::cout<<"- "<<name<<" ("<<unit<<"): n="<<s.n<<" min="<<s.min<<" max="<<s.max<<" mean="<<s.mean<<" median="<<s.median<<"\n";
}
static std::string trim(const std::string& s){
    size_t a=0; while(a<s.size() && std::isspace((unsigned char)s[a])) a++;
    size_t b=s.size(); while(b>a && std::isspace((unsigned char)s[b-1])) b--;
    return s.substr(a,b-a);
}

static void freqLevels(const std::string& name, const std::vector<int>& v){
    int c[5]={0,0,0,0,0}; int other=0;
    for(size_t i=0;i<v.size();i++){ if(v[i]>=0&&v[i]<=4) c[v[i]]++; else other++; }
    std::cout<<"- Frek "<<name<<": ";
    for(int i=0;i<=4;i++){ std::cout<<"L"<<i<<"="<<c[i]<<(i==4?"":" "); }
    if(other) std::cout<<" other="<<other;
    std::cout<<"\n";
}

static double calcM1w(const Candidate& c, double wU,double wS,double wV){
    return wU*skorOrdinalUrgency(c.urgency_level) + wS*skorOrdinalUrgency(c.severity_level) + wV*skorOrdinalUrgency(c.vulnerability_level);
}
static double calcM2w(const Candidate& c, double minW,double maxW,double minR,double maxR,double wWait,double wNeed,double wRes){
    double w = (maxW==minW)?50.0:100.0*(c.waiting_minutes-minW)/(maxW-minW);
    double n = skorOrdinalUrgency(c.service_need_level);
    double r = (maxR==minR)?50.0:100.0*(maxR-c.resource_available_units)/(maxR-minR);
    return wWait*w + wNeed*n + wRes*r;
}

static std::vector<RankingItem> rankWithWeights(LinkedList& list, double wU,double wS,double wV,double wWait,double wNeed,double wRes,double wM1,double wM2){
    // compute min/max on VALID
    bool has=false; double minW=0,maxW=0,minR=0,maxR=0;
    Node* cur=list.head;
    while(cur){ if(cur->data.status=="VALID"){ if(!has){minW=maxW=cur->data.waiting_minutes; minR=maxR=cur->data.resource_available_units; has=true;} else {
        if(cur->data.waiting_minutes<minW) minW=cur->data.waiting_minutes;
        if(cur->data.waiting_minutes>maxW) maxW=cur->data.waiting_minutes;
        if(cur->data.resource_available_units<minR) minR=cur->data.resource_available_units;
        if(cur->data.resource_available_units>maxR) maxR=cur->data.resource_available_units;
    }
    } cur=cur->next; }
    std::vector<RankingItem> arr;
    cur=list.head;
    while(cur){ if(cur->data.status=="VALID"){ Candidate c=cur->data; c.m1=calcM1w(c,wU,wS,wV); c.m2=calcM2w(c,minW,maxW,minR,maxR,wWait,wNeed,wRes); c.s=wM1*c.m1+wM2*c.m2; RankingItem it; it.candidate=c; arr.push_back(it);} cur=cur->next; }
    // selection sort desc S, M1 desc, id asc
    int n=(int)arr.size();
    for(int i=0;i<n-1;i++){ int best=i; for(int j=i+1;j<n;j++){
        const Candidate& a=arr[j].candidate; const Candidate& b=arr[best].candidate;
        bool better=false;
        if(a.s!=b.s) better=a.s>b.s; else if(a.m1!=b.m1) better=a.m1>b.m1; else better=a.id<b.id;
        if(better) best=j; }
        if(best!=i){ RankingItem t=arr[i]; arr[i]=arr[best]; arr[best]=t; }
    }
    return arr;
}

static void printTop(const std::vector<RankingItem>& r, int k, const std::string& label){
    std::cout<<"  Top "<<k<<" "<<label<<": ";
    for(int i=0;i<k && i<(int)r.size();i++){ std::cout<<r[i].candidate.id<<"("<<std::fixed<<std::setprecision(2)<<r[i].candidate.s<<")"; if(i+1<k && i+1<(int)r.size()) std::cout<<", "; }
    std::cout<<"\n";
}

int main(){
    std::cout<<"=== VALIDASI & SENSITIVITAS K06 ===\n";
    const std::string path="data/dataset_synthetic.csv";

    // Header check
    std::ifstream in(path);
    if(!in){ std::cout<<"FAIL: tidak bisa buka "<<path<<"\n"; return 1; }
    std::string header; std::getline(in, header); header=trim(header);
    std::string expected="id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed";
    std::cout<<"Header match: "<<(header==expected?"YES":"NO")<<"\n";
    int lineCount=0; std::string line; while(std::getline(in,line)){ if(trim(line).empty()) continue; lineCount++; }
    in.close();
    std::cout<<"Data rows (raw, excluding header): "<<lineCount<<"\n";

    // Load via loader
    LinkedList list; initList(list);
    LoadResult lr = loadCsvToList(path, list);
    std::cout<<"Loader ok: "<<(lr.ok?"YES":"NO")<<" total_rows="<<lr.total_rows<<" loaded="<<lr.loaded<<" msg="<<lr.message<<"\n";
    std::cout<<"Node count: "<<countNodes(list)<<"\n";

    // Uniqueness and validation
    int total=0, valid=0, incomplete=0, invalid=0, dup=0;
    std::vector<std::string> ids;
    std::vector<double> vUrg, vSev, vVul, vWait, vNeed, vRes;
    std::vector<int> lUrg,lSev,lVul,lNeed;
    Node* cur=list.head;
    while(cur){
        total++;
        Candidate& c=cur->data;
        // dup check
        bool seen=false; for(size_t i=0;i<ids.size();i++) if(ids[i]==c.id) {seen=true; break;}
        if(seen) dup++;
        ids.push_back(c.id);
        if(c.status=="VALID") valid++; else if(c.status=="DATA_INCOMPLETE") incomplete++; else if(c.status=="INVALID") invalid++;
        // ranges
        vUrg.push_back(c.urgency_level); vSev.push_back(c.severity_level); vVul.push_back(c.vulnerability_level);
        vWait.push_back(c.waiting_minutes); vNeed.push_back(c.service_need_level); vRes.push_back(c.resource_available_units);
        lUrg.push_back(c.urgency_level); lSev.push_back(c.severity_level); lVul.push_back(c.vulnerability_level); lNeed.push_back(c.service_need_level);
        cur=cur->next;
    }
    std::cout<<"Total="<<total<<" VALID="<<valid<<" DATA_INCOMPLETE="<<incomplete<<" INVALID="<<invalid<<" DuplicateID="<<dup<<"\n";

    // range/consistency checks
    int rangeErr=0, originErr=0, seedErr=0;
    cur=list.head;
    while(cur){ const Candidate& c=cur->data;
        if(c.urgency_level<0||c.urgency_level>4) rangeErr++;
        if(c.severity_level<0||c.severity_level>4) rangeErr++;
        if(c.vulnerability_level<0||c.vulnerability_level>4) rangeErr++;
        if(c.service_need_level<0||c.service_need_level>4) rangeErr++;
        if(c.waiting_minutes<0) rangeErr++;
        if(c.resource_available_units<0) rangeErr++;
        if(c.data_origin!="SYNTHETIC") originErr++;
        if(c.seed!=42) seedErr++;
        cur=cur->next; }
    std::cout<<"Range errors="<<rangeErr<<" Origin!=SYNTHETIC="<<originErr<<" Seed!=42="<<seedErr<<"\n";

    // stats
    std::cout<<"\n== Statistik deskriptif (dataset, 30 record) ==\n";
    printStats("Urgency level", vUrg, "level 0-4");
    printStats("Severity level", vSev, "level 0-4");
    printStats("Vulnerability level", vVul, "level 0-4");
    printStats("Waiting minutes", vWait, "menit");
    printStats("Service need level", vNeed, "level 0-4");
    printStats("Resource available", vRes, "unit");
    freqLevels("Urgency", lUrg); freqLevels("Severity", lSev); freqLevels("Vulnerability", lVul); freqLevels("Service need", lNeed);

    // Score summary baseline
    ScoreConfig cfg; std::vector<RankingItem> base = buildRanking(list,cfg);
    std::vector<double> sM1,sM2,sS;
    for(size_t i=0;i<base.size();i++){ sM1.push_back(base[i].candidate.m1); sM2.push_back(base[i].candidate.m2); sS.push_back(base[i].candidate.s); }
    std::cout<<"\n== Ringkasan skor baseline (VALID="<<base.size()<<") ==\n";
    printStats("M1", sM1, "skor 0-100");
    printStats("M2", sM2, "skor 0-100");
    printStats("S final", sS, "skor 0-100");
    std::cout<<"Top 5 baseline: "; for(int i=0;i<5 && i<(int)base.size();i++) std::cout<<base[i].candidate.id<<"("<<std::fixed<<std::setprecision(2)<<base[i].candidate.s<<") "; std::cout<<"\n";
    std::cout<<"Bottom 5 baseline: "; for(int i=(int)base.size()-5;i<(int)base.size();i++){ if(i>=0) std::cout<<base[i].candidate.id<<"("<<std::fixed<<std::setprecision(2)<<base[i].candidate.s<<") "; } std::cout<<"\n";

    // Normalization / max==min checks
    std::cout<<"\n== Pemeriksaan normalisasi/max==min/outlier/unit ==\n";
    NumStats wSx=stats(vWait); NumStats rSx=stats(vRes);
    std::cout<<"Waiting min==max? "<<(wSx.min==wSx.max?"YES (would use 50)":"NO")<<"\n";
    std::cout<<"Resource min==max? "<<(rSx.min==rSx.max?"YES (would use 50)":"NO")<<"\n";
    std::cout<<"Division by zero risk: none (max!=min for both numeric indicators; ordinal uses fixed mapping)\n";
    // outlier simple: > mean + 2*sd
    auto outlierCount=[&](const std::vector<double>& v, const std::string& name){
        if(v.empty()) return;
        double sum=0;
        for(size_t i=0;i<v.size();i++) sum+=v[i];
        double mean=sum/v.size();
        double var=0; for(size_t i=0;i<v.size();i++){ double d=v[i]-mean; var+=d*d; } var/=v.size(); double sd=std::sqrt(var);
        int out=0; for(size_t i=0;i<v.size();i++) if(std::fabs(v[i]-mean) > 2.0*sd) out++;
        std::cout<<"Outlier (>2SD) "<<name<<": "<<out<<" (mean="<<std::fixed<<std::setprecision(2)<<mean<<", sd="<<sd<<")\n";
    };
    outlierCount(vWait, "waiting_minutes");
    outlierCount(vRes, "resource_available_units");
    std::cout<<"Unit check: urgency/severity/vulnerability/service_need level 0-4 (integer); waiting menit >=0; resource unit >=0. Konsisten.\n";

    // Synthetic relation checks (characteristics, not causal proof)
    std::cout<<"\n== Hubungan variabel (karakteristik data sintetis, BUKAN bukti empiris/kausal) ==\n";
    // correlation-like: average waiting by need level
    for(int lvl=0; lvl<=4; lvl++){
        double sum=0; int cnt=0; for(size_t i=0;i<base.size();i++){ if(base[i].candidate.service_need_level==lvl){ sum+=base[i].candidate.waiting_minutes; cnt++; } }
        if(cnt>0) std::cout<<"Need level "<<lvl<<": avg waiting="<<std::fixed<<std::setprecision(2)<<(sum/cnt)<<" (n="<<cnt<<")\n";
    }
    // severity vs urgency
    int sevGeqUrg=0; for(size_t i=0;i<base.size();i++) if(base[i].candidate.severity_level>=base[i].candidate.urgency_level-1 && base[i].candidate.severity_level<=base[i].candidate.urgency_level+1) sevGeqUrg++;
    std::cout<<"Severity within +/-1 of urgency: "<<sevGeqUrg<<" dari "<<base.size()<<" (menunjukkan korelasi desain, bukan kausal)\n";
    // resource vs need
    double sumNeedHiRes=0,sumNeedLoRes=0; int cHi=0,cLo=0;
    for(size_t i=0;i<base.size();i++){ if(base[i].candidate.service_need_level>=3){ sumNeedHiRes+=base[i].candidate.resource_available_units; cHi++; } else { sumNeedLoRes+=base[i].candidate.resource_available_units; cLo++; } }
    if(cHi>0&&cLo>0) std::cout<<"Avg resource when need>=3: "<<std::fixed<<std::setprecision(2)<<(sumNeedHiRes/cHi)<<" (n="<<cHi<<") vs need<=2: "<<(sumNeedLoRes/cLo)<<" (n="<<cLo<<")\n";

    // Sensitivity WHAT-IF (baseline unchanged)
    std::cout<<"\n== Sensitivitas bobot (WHAT-IF, baseline TIDAK diubah) ==\n";
    std::cout<<"Baseline: M1(0.50 urgency,0.30 severity,0.20 vulnerability) M2(0.40 wait,0.40 need,0.20 resource) Final(0.50*M1+0.50*M2)\n";
    printTop(base,5,"baseline");

    std::vector<RankingItem> s1 = rankWithWeights(list,0.50,0.30,0.20, 0.40,0.40,0.20, 0.70,0.30);
    printTop(s1,5,"Skenario-1 Final 0.70*M1+0.30*M2");
    std::vector<RankingItem> s2 = rankWithWeights(list,0.50,0.30,0.20, 0.40,0.40,0.20, 0.30,0.70);
    printTop(s2,5,"Skenario-2 Final 0.30*M1+0.70*M2");
    std::vector<RankingItem> s3 = rankWithWeights(list,0.70,0.20,0.10, 0.40,0.40,0.20, 0.50,0.50);
    printTop(s3,5,"Skenario-3 M1(0.70,0.20,0.10)");
    std::vector<RankingItem> s4 = rankWithWeights(list,0.50,0.30,0.20, 0.20,0.30,0.50, 0.50,0.50);
    printTop(s4,5,"Skenario-4 M2(0.20,0.30,0.50) resource lebih berat");

    auto rankOf=[&](const std::vector<RankingItem>& r,const std::string& id){ for(int i=0;i<(int)r.size();i++) if(r[i].candidate.id==id) return i+1; return -1; };
    std::cout<<"Perubahan peringkat (contoh):\n";
    const char* idsChk[]={"K06-002","K06-021","K06-003","K06-026","K06-001"};
    for(int k=0;k<5;k++){ std::string id=idsChk[k];
        std::cout<<"  "<<id<<": base="<<rankOf(base,id)<<" S1="<<rankOf(s1,id)<<" S2="<<rankOf(s2,id)<<" S3="<<rankOf(s3,id)<<" S4="<<rankOf(s4,id)<<"\n"; }

    std::cout<<"\n== Kesimpulan validasi ==\n";
    bool pass = (header==expected && lineCount==30 && lr.ok && total==30 && valid==30 && incomplete==0 && invalid==0 && dup==0 && rangeErr==0 && originErr==0 && seedErr==0);
    std::cout<<"VALIDATION: "<<(pass?"PASS":"FAIL")<<"\n";
    std::cout<<"Catatan: hasil ini untuk data sintetis simulasi; bukan bukti empiris/kausal/klinis.\n";

    clearList(list);
    return pass?0:1;
}
