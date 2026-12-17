#include "app.h"
#include "csv_loader.h"
#include "ranking.h"
#include "scoring.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <vector>

static std::string trimStr(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) a++;
    size_t b = s.size();
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) b--;
    return s.substr(a, b - a);
}

static bool readLineSafe(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        return false;
    }
    out = trimStr(out);
    return true;
}

static bool parseInt(const std::string& s, int& value) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[i] == '-' || s[i] == '+') i++;
    if (i >= s.size()) return false;
    for (; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    std::istringstream iss(s);
    long long v = 0;
    iss >> v;
    value = static_cast<int>(v);
    return true;
}

static bool parseDouble(const std::string& s, double& value) {
    if (s.empty()) return false;
    char* end = nullptr;
    std::string tmp = s;
    value = std::strtod(tmp.c_str(), &end);
    if (end == tmp.c_str() || *end != '\0') return false;
    return true;
}

static bool readIntSafe(const std::string& prompt, int& value) {
    std::string line;
    if (!readLineSafe(prompt, line)) return false;
    while (!parseInt(line, value)) {
        std::cout << "Input tidak valid. Masukkan angka bulat.\n";
        if (!readLineSafe(prompt, line)) return false;
    }
    return true;
}

static bool readDoubleSafe(const std::string& prompt, double& value) {
    std::string line;
    if (!readLineSafe(prompt, line)) return false;
    while (!parseDouble(line, value)) {
        std::cout << "Input tidak valid. Masukkan angka.\n";
        if (!readLineSafe(prompt, line)) return false;
    }
    return true;
}

static bool readNonEmpty(const std::string& prompt, std::string& out) {
    if (!readLineSafe(prompt, out)) return false;
    while (out.empty()) {
        std::cout << "Input tidak boleh kosong.\n";
        if (!readLineSafe(prompt, out)) return false;
    }
    return true;
}

static void printCandidateDetail(const Candidate& c) {
    std::cout << "ID: " << c.id << "\n";
    std::cout << "Nama: " << c.nama_fiktif << "\n";
    std::cout << "Urgency/Severity/Vulnerability: " << c.urgency_level << "/" << c.severity_level << "/" << c.vulnerability_level << "\n";
    std::cout << "Waiting(min): " << c.waiting_minutes << ", Need: " << c.service_need_level << ", Resource(unit): " << c.resource_available_units << "\n";
    std::cout << "Status: " << c.status;
    if (!c.alasan_status.empty()) std::cout << " (" << c.alasan_status << ")";
    std::cout << "\n";
    if (c.status == "VALID") {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "M1: " << c.m1 << " | M2: " << c.m2 << " | S: " << c.s << "\n";
    } else {
        std::cout << "M1/M2/S: - (tidak dihitung karena status " << c.status << ")\n";
    }
}

static void showAll(LinkedList& list) {
    if (isEmpty(list)) {
        std::cout << "Data kosong.\n";
        return;
    }
    std::cout << std::left
              << std::setw(8) << "ID" << std::setw(20) << "Nama"
              << std::setw(4) << "U" << std::setw(4) << "Sv" << std::setw(4) << "Vl"
              << std::setw(8) << "Wait" << std::setw(4) << "Nd" << std::setw(6) << "Res"
              << std::setw(16) << "Status" << "Alasan\n";
    Node* cur = list.head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left
                  << std::setw(8) << c.id
                  << std::setw(20) << c.nama_fiktif.substr(0,19)
                  << std::setw(4) << c.urgency_level
                  << std::setw(4) << c.severity_level
                  << std::setw(4) << c.vulnerability_level
                  << std::setw(8) << static_cast<int>(c.waiting_minutes)
                  << std::setw(4) << c.service_need_level
                  << std::setw(6) << static_cast<int>(c.resource_available_units)
                  << std::setw(16) << c.status
                  << c.alasan_status << "\n";
        cur = cur->next;
    }
    std::cout << "Total node: " << countNodes(list) << "\n";
}

static Candidate inputCandidateInteractive(const std::string& defaultId, bool isUpdate) {
    Candidate c;
    std::string line;
    if (isUpdate) {
        c.id = defaultId;
        std::cout << "ID (tetap): " << c.id << "\n";
    } else {
        if (!readNonEmpty("ID: ", c.id)) { c.status = "__EOF__"; return c; }
    }
    if (!readNonEmpty("Nama fiktif: ", c.nama_fiktif)) { c.status = "__EOF__"; return c; }

    int v;
    if (!readIntSafe("Tingkat urgensi (0-4): ", v)) { c.status = "__EOF__"; return c; }
    c.urgency_level = v;
    if (!readIntSafe("Tingkat keparahan (0-4): ", v)) { c.status = "__EOF__"; return c; }
    c.severity_level = v;
    if (!readIntSafe("Faktor kerentanan (0-4): ", v)) { c.status = "__EOF__"; return c; }
    c.vulnerability_level = v;

    double d;
    if (!readDoubleSafe("Lama antrean (menit, >=0): ", d)) { c.status = "__EOF__"; return c; }
    c.waiting_minutes = d;
    if (!readIntSafe("Kebutuhan layanan (0-4): ", v)) { c.status = "__EOF__"; return c; }
    c.service_need_level = v;
    if (!readDoubleSafe("Ketersediaan sumber daya (unit, >=0): ", d)) { c.status = "__EOF__"; return c; }
    c.resource_available_units = d;

    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    c.m1 = 0; c.m2 = 0; c.s = 0;

    // validate
    bool levelOk = (c.urgency_level>=0 && c.urgency_level<=4 && c.severity_level>=0 && c.severity_level<=4 &&
                    c.vulnerability_level>=0 && c.vulnerability_level<=4 && c.service_need_level>=0 && c.service_need_level<=4);
    if (c.id.empty() || c.nama_fiktif.empty()) {
        c.status = "DATA_INCOMPLETE"; c.alasan_status = "id/nama kosong";
    } else if (!levelOk) {
        c.status = "INVALID"; c.alasan_status = "level di luar 0-4";
    } else if (c.waiting_minutes < 0 || c.resource_available_units < 0) {
        c.status = "INVALID"; c.alasan_status = "nilai numerik negatif";
    } else {
        c.status = "VALID"; c.alasan_status = "";
    }
    return c;
}

static void pushAction(ActionStack& st, ActionType type, const Candidate& before, const Candidate& after, const std::string& note) {
    ActionRecord rec;
    rec.type = type;
    rec.before = before;
    rec.after = after;
    rec.note = note;
    if (!pushStack(st, rec)) {
        std::cout << "[Riwayat] Stack penuh, aksi tidak disimpan untuk undo.\n";
    }
}

static void doTambah(LinkedList& list, ActionStack& st) {
    Candidate c = inputCandidateInteractive("", false);
    if (c.status == "__EOF__") { std::cout << "Input dibatalkan (EOF).\n"; return; }
    if (findById(list, c.id) != nullptr) {
        std::cout << "Gagal: ID sudah ada.\n";
        return;
    }
    if (insertBack(list, c)) {
        pushAction(st, ACTION_ADD, Candidate(), c, "tambah " + c.id);
        std::cout << "Data ditambahkan. Status: " << c.status;
        if (!c.alasan_status.empty()) std::cout << " (" << c.alasan_status << ")";
        std::cout << "\n";
    } else {
        std::cout << "Gagal menambah data.\n";
    }
}

static void doUbah(LinkedList& list, ActionStack& st) {
    std::string id;
    if (!readNonEmpty("Masukkan ID yang akan diubah: ", id)) { std::cout << "Input dibatalkan.\n"; return; }
    Node* node = findById(list, id);
    if (node == nullptr) {
        std::cout << "ID tidak ditemukan.\n";
        return;
    }
    std::cout << "Data lama:\n";
    printCandidateDetail(node->data);
    Candidate before = node->data;
    Candidate updated = inputCandidateInteractive(id, true);
    if (updated.status == "__EOF__") { std::cout << "Input dibatalkan (EOF).\n"; return; }
    // preserve id
    updated.id = id;
    node->data = updated;
    pushAction(st, ACTION_UPDATE, before, updated, "ubah " + id);
    std::cout << "Data diubah. Status: " << updated.status;
    if (!updated.alasan_status.empty()) std::cout << " (" << updated.alasan_status << ")";
    std::cout << "\n";
}

static void doHapus(LinkedList& list, ActionStack& st) {
    std::string id;
    if (!readNonEmpty("Masukkan ID yang akan dihapus: ", id)) { std::cout << "Input dibatalkan.\n"; return; }
    Node* node = findById(list, id);
    if (node == nullptr) {
        std::cout << "ID tidak ditemukan.\n";
        return;
    }
    Candidate before = node->data;
    if (deleteById(list, id)) {
        pushAction(st, ACTION_DELETE, before, Candidate(), "hapus " + id);
        std::cout << "Data " << id << " dihapus.\n";
    } else {
        std::cout << "Gagal menghapus.\n";
    }
}

static void doHitungSkor(LinkedList& list) {
    if (isEmpty(list)) { std::cout << "Data kosong.\n"; return; }
    ScoreConfig cfg;
    hitungSemuaSkor(list, cfg);
    std::cout << std::left << std::setw(8) << "ID" << std::setw(10) << "M1" << std::setw(10) << "M2" << std::setw(10) << "S" << std::setw(16) << "Status" << "Ket\n";
    Node* cur = list.head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left << std::setw(8) << c.id;
        if (c.status == "VALID") {
            std::cout << std::fixed << std::setprecision(2)
                      << std::setw(10) << c.m1 << std::setw(10) << c.m2 << std::setw(10) << c.s;
            std::cout << std::setw(16) << c.status << "-";
        } else {
            std::cout << std::setw(10) << "-" << std::setw(10) << "-" << std::setw(10) << "-";
            std::cout << std::setw(16) << c.status << "tidak dihitung/diranking: " << c.alasan_status;
        }
        std::cout << "\n";
        cur = cur->next;
    }
    std::cout << "Catatan: hanya record VALID yang mendapat skor dan masuk ranking.\n";
}

static void doRanking(LinkedList& list) {
    if (isEmpty(list)) { std::cout << "Data kosong.\n"; return; }
    ScoreConfig cfg;
    std::vector<RankingItem> ranking = buildRanking(list, cfg);
    if (ranking.empty()) {
        std::cout << "Tidak ada record VALID untuk diranking.\n";
    } else {
        std::cout << "=== RANKING (VALID saja) ===\n";
        displayRanking(ranking);
    }
    std::cout << "=== Record tidak masuk ranking ===\n";
    bool any = false;
    Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.status != "VALID") {
            any = true;
            std::cout << "- " << cur->data.id << " [" << cur->data.status << "] " << cur->data.alasan_status << "\n";
        }
        cur = cur->next;
    }
    if (!any) std::cout << "(tidak ada)\n";
}

static void doCari(LinkedList& list) {
    if (isEmpty(list)) { std::cout << "Data kosong.\n"; return; }
    std::cout << "Cari berdasarkan: 1. ID  2. Nama\n";
    int mode = 0;
    if (!readIntSafe("Pilih mode: ", mode)) { std::cout << "Input dibatalkan.\n"; return; }
    if (mode == 1) {
        std::string id;
        if (!readNonEmpty("Masukkan ID: ", id)) { std::cout << "Input dibatalkan.\n"; return; }
        Node* found = linearSearchById(list, id);
        if (found == nullptr) {
            std::cout << "Data tidak ditemukan.\n";
        } else {
            std::cout << "Data ditemukan:\n";
            printCandidateDetail(found->data);
        }
    } else if (mode == 2) {
        std::string key;
        if (!readNonEmpty("Masukkan kata kunci nama: ", key)) { std::cout << "Input dibatalkan.\n"; return; }
        std::vector<Node*> results = linearSearchByName(list, key);
        if (results.empty()) {
            std::cout << "Data tidak ditemukan.\n";
        } else {
            std::cout << "Ditemukan " << results.size() << " record:\n";
            for (size_t i = 0; i < results.size(); ++i) {
                printCandidateDetail(results[i]->data);
                std::cout << "----\n";
            }
        }
    } else {
        std::cout << "Mode tidak valid.\n";
    }
}

static void doRiwayat(ActionStack& st, LinkedList& list) {
    std::cout << "=== Riwayat Aksi (LIFO) ===\n";
    if (isStackEmpty(st)) {
        std::cout << "(kosong)\n";
    } else {
        // show from top to bottom
        for (int i = st.top; i >= 0; --i) {
            const ActionRecord& r = st.items[i];
            std::cout << (st.top - i + 1) << ". " << actionTypeName(r.type) << " - " << r.note << "\n";
        }
    }
    std::cout << "Jumlah aksi: " << stackSize(st) << "\n";
    std::cout << "Lakukan undo aksi terakhir? (y/n): ";
    std::string ans;
    if (!std::getline(std::cin, ans)) { std::cout << "\nInput dibatalkan.\n"; return; }
    ans = trimStr(ans);
    if (!ans.empty() && (ans[0] == 'y' || ans[0] == 'Y')) {
        ActionRecord rec;
        if (!popStack(st, rec)) {
            std::cout << "Tidak ada aksi untuk di-undo.\n";
            return;
        }
        if (rec.type == ACTION_ADD) {
            // undo add = delete the added record
            if (deleteById(list, rec.after.id)) {
                std::cout << "Undo ADD: " << rec.after.id << " dihapus kembali.\n";
            } else {
                std::cout << "Undo ADD gagal: ID tidak ditemukan.\n";
            }
        } else if (rec.type == ACTION_DELETE) {
            // undo delete = reinsert
            if (findById(list, rec.before.id) == nullptr) {
                insertBack(list, rec.before);
                std::cout << "Undo DELETE: " << rec.before.id << " dikembalikan.\n";
            } else {
                std::cout << "Undo DELETE gagal: ID sudah ada.\n";
            }
        } else if (rec.type == ACTION_UPDATE) {
            Node* node = findById(list, rec.after.id);
            if (node != nullptr) {
                node->data = rec.before;
                std::cout << "Undo UPDATE: " << rec.before.id << " dikembalikan ke nilai lama.\n";
            } else {
                // maybe id changed? try before.id
                Node* node2 = findById(list, rec.before.id);
                if (node2 != nullptr) { node2->data = rec.before; std::cout << "Undo UPDATE: dikembalikan.\n"; }
                else std::cout << "Undo UPDATE gagal: ID tidak ditemukan.\n";
            }
        } else {
            std::cout << "Aksi tidak dikenal.\n";
        }
    }
}

static void doSimpan(LinkedList& list) {
    std::string path;
    if (!readLineSafe("Path simpan [default: data/dataset_synthetic.csv]: ", path)) { std::cout << "Input dibatalkan.\n"; return; }
    if (path.empty()) path = "data/dataset_synthetic.csv";
    SaveResult sr = saveListToCsv(path, list);
    if (!sr.ok) {
        std::cout << "Gagal simpan: " << sr.message << "\n";
        return;
    }
    std::cout << "Tersimpan " << sr.saved << " record ke " << path << "\n";
}

static void doMuat(LinkedList& list, ActionStack& st) {
    std::string path;
    if (!readLineSafe("Path muat [default: data/dataset_synthetic.csv]: ", path)) { std::cout << "Input dibatalkan.\n"; return; }
    if (path.empty()) path = "data/dataset_synthetic.csv";

    // transactional load: loadCsvToList validates into temp and only replaces on success
    // We load into a temp list first by calling loader on an empty list, then swap.
    LinkedList temp;
    initList(temp);
    LoadResult lr = loadCsvToList(path, temp);
    if (!lr.ok) {
        std::cout << "Gagal muat: " << lr.message << "\n";
        std::cout << "Data aktif tidak diubah.\n";
        // temp already cleaned by loader on failure, but be safe
        clearList(temp);
        return;
    }
    clearList(list);
    list.head = temp.head;
    temp.head = nullptr;
    while (!isStackEmpty(st)) { ActionRecord tmp; popStack(st, tmp); }
    std::cout << "Berhasil muat " << lr.loaded << " record dari " << path << "\n";
}

static void showMenu() {
    std::cout << "\n=== K06 - Prioritas Layanan Kesehatan (Simulasi) ===\n";
    std::cout << "1. Tampil data\n";
    std::cout << "2. Tambah data\n";
    std::cout << "3. Ubah data\n";
    std::cout << "4. Hapus data\n";
    std::cout << "5. Hitung skor (M1,M2,S)\n";
    std::cout << "6. Ranking\n";
    std::cout << "7. Cari data\n";
    std::cout << "8. Riwayat / Undo\n";
    std::cout << "9. Simpan ke file\n";
    std::cout << "10. Muat dari file\n";
    std::cout << "0. Keluar\n";
}

void runApp() {
    LinkedList list;
    initList(list);
    ActionStack st;
    initStack(st, 200);

    std::cout << "Aplikasi K06 - Prioritas Layanan Kesehatan (Simulasi Fiktif)\n";
    std::cout << "Catatan: bukan triase klinis/keputusan medis nyata.\n";

    bool running = true;
    while (running) {
        showMenu();
        int choice = -1;
        if (!readIntSafe("Pilih menu: ", choice)) {
            std::cout << "\nEOF terdeteksi. Keluar.\n";
            break;
        }
        switch (choice) {
            case 1: showAll(list); break;
            case 2: doTambah(list, st); break;
            case 3: doUbah(list, st); break;
            case 4: doHapus(list, st); break;
            case 5: doHitungSkor(list); break;
            case 6: doRanking(list); break;
            case 7: doCari(list); break;
            case 8: doRiwayat(st, list); break;
            case 9: doSimpan(list); break;
            case 10: doMuat(list, st); break;
            case 0:
                running = false;
                std::cout << "Keluar.\n";
                break;
            default:
                std::cout << "Pilihan di luar menu.\n";
                break;
        }
    }

    clearList(list);
    clearStack(st);
}
