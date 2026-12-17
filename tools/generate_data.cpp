#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Record {
    std::string id;
    std::string name;
    int urgency;
    int severity;
    int vulnerability;
    int waiting_minutes;
    int service_need;
    int resource_units;
    std::string status;
    std::string note;
    std::string origin;
    int seed;
};

static int clampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

int main() {
    const int kSeed = 42;
    const int kCount = 30;
    std::mt19937 rng(kSeed);

    std::vector<std::string> names = {
        "Aruna", "Bima", "Citra", "Damar", "Eka", "Fajar", "Galih", "Hana", "Indra", "Jati",
        "Kirana", "Laras", "Mika", "Nadia", "Oka", "Prama", "Qori", "Raka", "Sinta", "Tara",
        "Utami", "Vino", "Wulan", "Yuda", "Zara", "Bagas", "Dinda", "Gita", "Hadi", "Intan"
    };

    std::discrete_distribution<int> urgencyDist({10, 20, 30, 25, 15}); // levels 0-4
    std::discrete_distribution<int> vulnDist({20, 25, 25, 20, 10});
    std::uniform_int_distribution<int> noiseSmall(-1, 1);
    std::uniform_int_distribution<int> waitNoise(-10, 15);
    std::uniform_int_distribution<int> resNoise(-2, 2);
    std::uniform_int_distribution<int> extraWait(0, 20);

    std::vector<Record> records;
    records.reserve(kCount);

    for (int i = 0; i < kCount; ++i) {
        Record r;
        char idbuf[16];
        std::snprintf(idbuf, sizeof(idbuf), "K06-%03d", i + 1);
        r.id = idbuf;
        r.name = "PasienFiktif_" + names[static_cast<size_t>(i)] ;

        r.urgency = urgencyDist(rng);

        // severity correlated with urgency plus small noise
        r.severity = clampInt(r.urgency + noiseSmall(rng), 0, 4);

        // vulnerability partly independent but nudged by severity
        int vulnBase = vulnDist(rng);
        if (r.severity >= 3 && vulnBase < 2) {
            vulnBase = vulnBase + 1;
        }
        r.vulnerability = clampInt(vulnBase, 0, 4);

        // service need related to urgency/severity average plus noise
        int needBase = static_cast<int>((r.urgency + r.severity + 1) / 2); // rounded
        r.service_need = clampInt(needBase + noiseSmall(rng), 0, 4);

        // waiting minutes influenced by service need and urgency (scenario load), with noise
        int waitBase = 10 + r.service_need * 12 + r.urgency * 5;
        r.waiting_minutes = waitBase + waitNoise(rng) + extraWait(rng);
        if (r.waiting_minutes < 0) r.waiting_minutes = 0;

        // resource units inversely related to service need / load, with noise
        int resBase = 12 - r.service_need * 2 - (r.urgency / 2);
        r.resource_units = resBase + resNoise(rng);
        if (r.resource_units < 0) r.resource_units = 0;

        r.status = "VALID";
        r.note = "";
        r.origin = "SYNTHETIC";
        r.seed = kSeed;
        records.push_back(r);
    }

    // Controlled edge/tie cases for testing (kept VALID, fiktif, reproducible)
    // Case A: boundary minimums
    records[0].urgency = 0;
    records[0].severity = 0;
    records[0].vulnerability = 0;
    records[0].service_need = 0;
    records[0].waiting_minutes = 0;
    records[0].resource_units = 15;
    records[0].note = "edge_min";

    // Case B: boundary maximums
    records[1].urgency = 4;
    records[1].severity = 4;
    records[1].vulnerability = 4;
    records[1].service_need = 4;
    records[1].waiting_minutes = 180;
    records[1].resource_units = 0;
    records[1].note = "edge_max";

    // Case C & D: tie on scoring inputs (same values) to test tie-break by id
    records[10].urgency = 2;
    records[10].severity = 2;
    records[10].vulnerability = 2;
    records[10].service_need = 2;
    records[10].waiting_minutes = 60;
    records[10].resource_units = 5;
    records[10].note = "tie_case";

    records[11].urgency = 2;
    records[11].severity = 2;
    records[11].vulnerability = 2;
    records[11].service_need = 2;
    records[11].waiting_minutes = 60;
    records[11].resource_units = 5;
    records[11].note = "tie_case";

    // Case E: another boundary (high urgency but high resources)
    records[2].urgency = 4;
    records[2].severity = 3;
    records[2].vulnerability = 1;
    records[2].service_need = 3;
    records[2].waiting_minutes = 5;
    records[2].resource_units = 20;
    records[2].note = "edge_mix";

    std::ofstream out("data/dataset_synthetic.csv");
    if (!out) {
        std::cerr << "Gagal membuka data/dataset_synthetic.csv untuk tulis\n";
        return 1;
    }

    out << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
    for (size_t i = 0; i < records.size(); ++i) {
        const Record& r = records[i];
        out << r.id << ','
            << r.name << ','
            << r.urgency << ','
            << r.severity << ','
            << r.vulnerability << ','
            << r.waiting_minutes << ','
            << r.service_need << ','
            << r.resource_units << ','
            << r.status << ','
            << r.note << ','
            << r.origin << ','
            << r.seed << '\n';
    }
    out.close();

    std::cout << "OK: generated " << records.size() << " records to data/dataset_synthetic.csv (seed=" << kSeed << ")\n";
    return 0;
}
