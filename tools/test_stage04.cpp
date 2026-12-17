#include "../src/linked_list.h"
#include "../src/csv_loader.h"
#include <iostream>
#include <fstream>
#include <cassert>

static void printResult(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
}

int main() {
    int passed = 0;
    int failed = 0;

    auto check = [&](const std::string& name, bool ok) {
        printResult(name, ok);
        if (ok) passed++; else failed++;
    };

    // 1. empty list
    LinkedList list;
    initList(list);
    check("list kosong: isEmpty true", isEmpty(list) == true);
    check("list kosong: count 0", countNodes(list) == 0);
    check("list kosong: find null", findById(list, "K06-001") == nullptr);
    check("list kosong: delete false", deleteById(list, "K06-001") == false);

    // 2. one node
    Candidate a;
    a.id = "K06-001"; a.nama_fiktif = "PasienFiktif_A"; a.urgency_level=1; a.severity_level=1;
    a.vulnerability_level=1; a.waiting_minutes=10; a.service_need_level=1; a.resource_available_units=5;
    a.status="VALID"; a.data_origin="SYNTHETIC"; a.seed=42;
    bool insA = insertBack(list, a);
    check("satu node: insert ok", insA == true);
    check("satu node: count 1", countNodes(list) == 1);
    check("satu node: find ada", findById(list, "K06-001") != nullptr);

    // 3. many nodes
    Candidate b = a; b.id = "K06-002"; b.nama_fiktif = "PasienFiktif_B";
    Candidate c = a; c.id = "K06-003"; c.nama_fiktif = "PasienFiktif_C";
    Candidate d = a; d.id = "K06-004"; d.nama_fiktif = "PasienFiktif_D";
    check("banyak node: insert B", insertBack(list, b) == true);
    check("banyak node: insert C", insertBack(list, c) == true);
    check("banyak node: insert D", insertBack(list, d) == true);
    check("banyak node: count 4", countNodes(list) == 4);

    // duplicate ID
    Candidate dup = a; dup.nama_fiktif = "Duplikat";
    check("ID duplikat: insert ditolak", insertBack(list, dup) == false);
    check("ID duplikat: count tetap 4", countNodes(list) == 4);

    // ID not found
    check("ID tidak ditemukan: find null", findById(list, "K06-999") == nullptr);
    check("ID tidak ditemukan: update false", updateById(list, "K06-999", dup) == false);
    check("ID tidak ditemukan: delete false", deleteById(list, "K06-999") == false);

    // update
    Candidate b2 = b; b2.nama_fiktif = "PasienFiktif_B_Updated"; b2.waiting_minutes = 99;
    check("update: ok", updateById(list, "K06-002", b2) == true);
    Node* bNode = findById(list, "K06-002");
    check("update: nilai berubah", bNode != nullptr && bNode->data.nama_fiktif == "PasienFiktif_B_Updated" && bNode->data.waiting_minutes == 99);

    // delete positions: middle, head, tail/end (on fresh structure)
    // current list: 001,002,003,004
    check("delete tengah (003): ok", deleteById(list, "K06-003") == true);
    check("delete tengah: count 3", countNodes(list) == 3);
    check("delete tengah: 003 hilang", findById(list, "K06-003") == nullptr);

    check("delete awal/head (001): ok", deleteById(list, "K06-001") == true);
    check("delete awal: head sekarang 002", list.head != nullptr && list.head->data.id == "K06-002");

    check("delete akhir/tail (004): ok", deleteById(list, "K06-004") == true);
    check("delete akhir: count 1", countNodes(list) == 1);
    check("delete akhir: 004 hilang", findById(list, "K06-004") == nullptr);

    // delete last remaining (single node)
    check("delete satu-satunya (002): ok", deleteById(list, "K06-002") == true);
    check("setelah delete semua: kosong", isEmpty(list) == true && countNodes(list) == 0);

    // delete on empty
    check("delete pada list kosong: false", deleteById(list, "K06-002") == false);

    clearList(list);
    check("clearList pada kosong: aman", isEmpty(list) == true);

    // load 30 records from CSV
    LinkedList csvList;
    initList(csvList);
    LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", csvList);
    std::cout << "Load CSV: ok=" << lr.ok << " total_rows=" << lr.total_rows << " loaded=" << lr.loaded << " msg=" << lr.message << "\n";
    check("load CSV: ok", lr.ok == true);
    check("load CSV: total_rows 30", lr.total_rows == 30);
    check("load CSV: loaded 30", lr.loaded == 30);
    check("load CSV: count 30", countNodes(csvList) == 30);
    check("load CSV: find K06-001", findById(csvList, "K06-001") != nullptr);
    check("load CSV: find K06-030", findById(csvList, "K06-030") != nullptr);
    check("load CSV: find tidak ada", findById(csvList, "K06-999") == nullptr);

    // test parse failure reporting line number and no partial record inserted
    const std::string badPath = "/tmp/opencode/bad_stage04.csv";
    {
        std::ofstream bad(badPath);
        bad << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
        bad << "X01,KasusA,1,1,1,10,1,5,VALID,,SYNTHETIC,42\n";
        bad << "X02,KasusB,1,1,1,sepuluh,1,5,VALID,,SYNTHETIC,42\n"; // bad number at line 3
        bad << "X03,KasusC,1,1,1,10,1,5,VALID,,SYNTHETIC,42\n";
    }
    LinkedList badList;
    initList(badList);
    LoadResult lrBad = loadCsvToList(badPath, badList);
    std::cout << "Load bad CSV: ok=" << lrBad.ok << " loaded=" << lrBad.loaded << " msg=" << lrBad.message << "\n";
    check("parse gagal: ok false", lrBad.ok == false);
    check("parse gagal: pesan sebut baris 3", lrBad.message.find("Baris 3") != std::string::npos);
    check("parse gagal: transactional, tidak ada record parsial masuk", countNodes(badList) == 0 && findById(badList, "X01") == nullptr && findById(badList, "X02") == nullptr && findById(badList, "X03") == nullptr);
    clearList(badList);

    // test duplicate in CSV
    const std::string dupPath = "/tmp/opencode/dup_stage04.csv";
    {
        std::ofstream dupf(dupPath);
        dupf << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
        dupf << "D01,KasusA,1,1,1,10,1,5,VALID,,SYNTHETIC,42\n";
        dupf << "D01,KasusA2,2,2,2,20,2,4,VALID,,SYNTHETIC,42\n";
    }
    LinkedList dupList;
    initList(dupList);
    LoadResult lrDup = loadCsvToList(dupPath, dupList);
    std::cout << "Load dup CSV: ok=" << lrDup.ok << " msg=" << lrDup.message << "\n";
    check("duplikat CSV: ditolak", lrDup.ok == false && lrDup.message.find("duplikat") != std::string::npos);
    clearList(dupList);

    // clean up
    clearList(csvList);
    check("clearList setelah load 30: kosong", isEmpty(csvList) == true);

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
