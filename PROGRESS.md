# PROGRESS — K06 Prioritas Layanan Kesehatan

## Status tahap (12)
| Tahap | File prompt | Status | Ringkasan bukti |
|---:|---|---|---|
| 01 | `01_analisis_spesifikasi.md` | DONE | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat; cek file/konten PASS (lihat log tahap 01) |
| 02 | `02_desain_ipo_flowchart.md` | DONE | `docs/design.md` dibuat (IPO, pseudocode, struktur Candidate/Node/Stack, 6 Mermaid flowchart, kompleksitas); verifikasi grep PASS |
| 03 | `03_generator_30_data_cpp17.md` | DONE | `tools/generate_data.cpp` + `data/dataset_synthetic.csv` (30 VALID, seed=42) + `docs/data_dictionary.md`; compile/run/validasi PASS |
| 04 | `04_pointer_linked_list_crud.md` | DONE | `src/candidate.h`, `src/linked_list.h/.cpp`, `src/csv_loader.h/.cpp`, `tools/test_stage04.cpp`, `docs/linked_list_notes.md`; compile+test PASS (42/42) |
| 05 | `05_sort_search_callstack.md` | DONE | `src/scoring.h/.cpp`, `src/ranking.h/.cpp`, `tools/test_stage05.cpp`, `docs/algorithm_notes.md`; compile+test PASS (14/14) + trace call stack tampil |
| 06 | `06_implementasi_m1.md` | DONE | `src/scoring.h/.cpp` (M1 + konversi indikator terpisah), `tools/test_m1.cpp`, `docs/m1_method.md`; compile+test PASS (19/19), regresi tahap 05 PASS (14/14) |
| 07 | `07_implementasi_m2.md` | DONE | `src/scoring.h/.cpp` (M2 + konversi indikator terpisah), `tools/test_m2.cpp`, `docs/m2_method.md`; compile+test PASS (21/21), regresi M1 PASS (19/19), tahap 05 PASS (14/14) |
| 08 | `08_integrasi_menu_ranking.md` | DONE | `src/main.cpp`,`src/app.*`,`src/stack.*` + integrasi ranking/menu; compile+smoke+test PASS (15/15) |
| 09 | `09_stack_filehandling.md` | DONE | Stack manual LIFO + undo, save/load CSV transactional+escaping, `tools/test_stage09.cpp`, `docs/stack_file_notes.md`; PASS (30/30), regresi 04/08 PASS |
| 10 | `10_pengujian.md` | DONE | `docs/test_plan.md` + `tools/test_stage10.cpp`; clean build PASS, regresi 04/05/M1/M2/08/09+stage10 PASS (34 PASS,0 FAIL,1 NOT RUN web) |
| 11 | `11_validasi_sensitivitas.md` | DONE | `tools/validate_stage11.cpp` + `docs/validation_report.md`; build PASS, validator PASS (30 VALID, unik, rentang/origin/seed OK, sensitivitas WHAT-IF dicatat) |
| 12 | `12_dokumentasi_demo_audit.md` | DONE (lokal, publikasi diblokir) | README/laporan/demo/RPS map/audit/checklist + web statis + TEST_PARITY PASS; build/test final PASS; deploy Pages/commit/push **NOT RUN (DEPLOY_BLOCKED/PUBLISH_BLOCKED: belum ada persetujuan publikasi eksplisit)** |

## Log detail

### Tahap 01 — Analisis kebutuhan dan spesifikasi
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `PROJECT_SPEC.md` (baru)
  - `AGENTS.md` (baru)
  - `PROGRESS.md` (baru)
- Sumber yang dibaca: `00_README.md`, `01_analisis_spesifikasi.md`, struktur workspace (`ls/find`).
- Catatan sumber: dokumen "pembagian kelompok / workbook data dictionary" eksternal tidak ditemukan di workspace; spesifikasi K06 disalin dari paket `00_README.md` + `01_analisis_spesifikasi.md` (bobot/rumus tidak diubah).
- Perintah & hasil (bukti):
  - `ls -la` → PASS (menampilkan file prompt 00-12, README.md).
  - `find / -maxdepth 4 -type f (pembagian/dictionary/kelompok/xlsx/csv)` → PASS dijalankan; tidak ada dokumen pembagian/data dictionary proyek, hanya file sistem (`/usr/share/distro-info/*.csv`, header brotli).
  - Pembuatan file via heredoc (`cat > ...`) → PASS (file terbuat).
  - Verifikasi: `ls -la PROJECT_SPEC.md AGENTS.md PROGRESS.md` dan `grep` cek bagian kunci (indikator/bobot/formula/status/6 materi) → PASS (lihat output verifikasi di laporan tahap).
- Build/test: **NOT RUN** (tahap dokumentasi, belum ada coding fitur).
- Kendala/risiko: sumber data dictionary eksternal tidak ada di repo; perlu konfirmasi jika dosen menyediakan file terpisah. Tidak ada isu limit Big Pickle/kuota/billing.
- Keputusan: tidak lanjut ke tahap 02.

### Tahap 02 — IPO, pseudocode, flowchart, dan kompleksitas
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `docs/design.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `02_desain_ipo_flowchart.md`, `PROJECT_SPEC.md`, `AGENTS.md`, `00_README.md`.
- Isi desain: IPO keseluruhan + IPO M1/M2/S; struktur data `Candidate`, `Node` (linked list manual), `ActionStack` (LIFO manual) + penjelasan pointer; menu aplikasi; validasi + error handling; aturan ranking (VALID saja, S desc tie-break M1/M2/id asc); pseudocode (alur, validasi, hitung skor/call stack, Selection Sort, Linear Search, push/pop/undo); 6 flowchart Mermaid (alur utama, validasi, hitung skor, sorting/ranking, searching, penyimpanan); analisis kompleksitas (Selection Sort O(n²), Linear Search O(n), traversal O(n), push/pop/peek O(1)).
- Perintah & hasil (bukti):
  - `mkdir -p docs` → PASS.
  - Pembuatan `docs/design.md` via heredoc → PASS.
  - `grep -n "Selection Sort|Linear Search|O(n²)|O(1)|Call Stack|DATA_INCOMPLETE|INVALID|max == min" docs/design.md` → PASS (baris kunci ditemukan, termasuk O(n²)/O(1)/max==min).
  - `grep -n '```mermaid' docs/design.md` → PASS (6 blok Mermaid: baris 297,322,342,358,374,399).
- Build/test: **NOT RUN** (tahap desain, belum ada source code aplikasi).
- Kendala/risiko: belum ada implementasi; perlu dipastikan saat coding bahwa sort/search/list/stack benar-benar manual dan call stack ditunjukkan nyata.
- Keputusan: tidak menulis source code; tidak lanjut ke tahap 03.

### Tahap 03 — Generator 30 data sintetis C++17
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `tools/generate_data.cpp` (baru)
  - `data/dataset_synthetic.csv` (baru, dihasilkan)
  - `docs/data_dictionary.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `03_generator_30_data_cpp17.md`, `PROJECT_SPEC.md`, `docs/design.md`, `AGENTS.md`.
- Metode data: C++17 `<random>` mt19937 seed 42; 30 record fiktif; distribusi urgency diskrit berbobot; severity/need berkorelasi dengan urgency+noise; waiting dipengaruhi need/urgency+noise; resource berlawanan dengan beban+noise; clamp rentang (level 0-4, menit>=0, unit>=0). 5 kasus edge/tie disisipkan (tetap VALID) untuk uji ranking/batas/tie-break. Tidak ada data pasien nyata.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o tools/generate_data` → PASS (exit 0, tanpa output error).
  - `./tools/generate_data` → PASS (`OK: generated 30 records to data/dataset_synthetic.csv (seed=42)`).
  - Validasi Python/awk: `rows=30`, `unique_ids=30`, `all_valid=True`, `origin_all_synth=True`, `seed_all_42=True`, `ranges_ok=True`, `data_rows=30 nonvalid=0 bad_origin=0 bad_seed=0` → PASS. Catatan kasus: K06-001 edge_min, K06-002 edge_max, K06-003 edge_mix, K06-011/012 tie_case.
- Build/test: compile+run generator PASS; validasi data PASS. (Tidak mencetak seluruh data ke terminal.)
- Kendala/risiko: dataset utama semua VALID; fixture DATA_INCOMPLETE/INVALID belum dibuat terpisah (akan disiapkan saat tahap pengujian jika diminta prompt terkait).
- Keputusan: tidak lanjut ke tahap 04.

### Tahap 04 — Pointer, Linked List, dan CRUD
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/candidate.h` (baru)
  - `src/linked_list.h` (baru)
  - `src/linked_list.cpp` (baru)
  - `src/csv_loader.h` (baru)
  - `src/csv_loader.cpp` (baru)
  - `tools/test_stage04.cpp` (baru)
  - `docs/linked_list_notes.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `04_pointer_linked_list_crud.md`, `PROJECT_SPEC.md`, `docs/design.md`, `AGENTS.md`, `data/dataset_synthetic.csv`.
- Implementasi: singly linked list manual (`Node{Candidate,next}`, `head`), operasi init/isEmpty/count/find/insertBack/insertFront/update/delete/clear/display; pointer `nullptr` dicek sebelum dereference; delete aman (prev/cur) mencegah dangling; clearList membebaskan semua node (anti leak). CSV loader validasi kolom/tipe/rentang/ID duplikat; bila parse gagal lapor nomor baris dan stop (tanpa memasukkan record parsial).
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage04.cpp src/linked_list.cpp src/csv_loader.cpp -o tools/test_stage04` → PASS (exit 0).
  - `./tools/test_stage04` → PASS (`Passed: 42, Failed: 0`). Cakupan: list kosong, 1 node, banyak node, duplikat ID, ID tidak ditemukan, update, delete awal/tengah/akhir/satu-satunya, delete pada kosong, load CSV 30 row (ok/30/30), parse gagal baris 3 + tidak ada record parsial, duplikat CSV ditolak, clearList.
- Build/test: compile PASS, test PASS (42/42).
- Kendala/risiko: modul sorting/searching/stack/menu belum diimplementasi (tahap berikutnya). `std::stoi/stod` dipakai untuk parsing CSV (bukan pengganti algoritma materi).
- Keputusan: tidak lanjut ke tahap 05.

### Tahap 05 — Sorting, Searching, dan Call Stack
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/scoring.h` / `src/scoring.cpp` (baru)
  - `src/ranking.h` / `src/ranking.cpp` (baru)
  - `tools/test_stage05.cpp` (baru)
  - `docs/algorithm_notes.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `05_sort_search_callstack.md`, `PROJECT_SPEC.md`, `docs/design.md`, `AGENTS.md`, source tahap 04.
- Implementasi:
  - Selection Sort manual (`selectionSortRanking`) menukar seluruh `RankingItem` (record utuh); tie-break: S desc, M1 desc, ID asc (sesuai prompt 05). Tanpa `std::sort`.
  - Linear Search manual ID (`linearSearchById`) dan nama substring case-insensitive (`linearSearchByName`) pada linked list. Tanpa `std::find`.
  - Call stack nyata via fungsi bertingkat: `showRanking -> buildRanking -> hitungSemuaSkor -> hitungSkorRecord -> hitungM1/hitungM2/hitungS -> skorOrdinal/skorMinMax*`; trace `[CALL]/[RET]` runtime (bukan struct CallStack palsu).
  - Skor: ordinal urgency 0-4 -> 0/25/50/75/100; min-max benefit/cost; max==min -> 50.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage05.cpp src/linked_list.cpp src/scoring.cpp src/ranking.cpp -o tools/test_stage05` → PASS (exit 0).
  - `./tools/test_stage05` → PASS (`Passed: 14, Failed: 0`). Cakup: sort kosong, 1 elemen, urutan acak/terbalik, tie S->M1 desc, tie S/M1->ID asc, tie S/M1/M2->ID asc; search ID/nama kosong-ditemukan-tidak ditemukan-multi hasil; demo trace call stack `showRanking` tampil.
- Build/test: compile PASS, test PASS (14/14).
- Kendala/risiko: modul menu/CRUD interaktif penuh, stack undo, file handling, M1/M2 terintegrasi ke menu utama masih tahap berikutnya.
- Keputusan: tidak lanjut ke tahap 06.

### Tahap 06 — Implementasi formula M1
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/scoring.h` (diperbarui: IndicatorScore + fungsi konversi M1 terpisah)
  - `src/scoring.cpp` (diperbarui: skorUrgensi/skorKeparahan/skorKerentanan, hitungM1 pakai konversi terpisah)
  - `tools/test_m1.cpp` (baru)
  - `docs/m1_method.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `06_implementasi_m1.md`, `PROJECT_SPEC.md`, `docs/design.md`, `src/scoring.*`.
- Implementasi M1 (sesuai spesifikasi, bobot tidak diubah): urgency 50% (0-4 URGENCY), severity 30% (0-4 URGENCY), vulnerability 20% (0-4 URGENCY); mapping eksplisit 0/25/50/75/100; unknown=`DATA_INCOMPLETE`; out-of-range=`INVALID`; `M1 = 0.50*u + 0.30*sv + 0.20*v`; presisi internal double, tampil 2 desimal di output ranking.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m1.cpp src/scoring.cpp src/linked_list.cpp -o tools/test_m1 && ./tools/test_m1` → PASS (`Passed: 19, Failed: 0`).
  - Regresi: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage05.cpp src/linked_list.cpp src/scoring.cpp src/ranking.cpp -o tools/test_stage05 && ./tools/test_stage05` → PASS (`Passed: 14, Failed: 0`).
- Cakupan test M1: mapping level 0-4, fungsi indikator terpisah, data kosong DATA_INCOMPLETE, nilai -1/5 INVALID, contoh manual (4,2,1)=70.00, min/max/tengah/batas campuran, total bobot 100%, max==min benefit/cost = 50.
- Build/test: PASS. Kendala: belum ada modul M2 terpisah-dokumen (tahap 07) dan menu utama penuh.
- Keputusan: tidak lanjut ke tahap 07.

### Tahap 07 — Implementasi formula M2
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/scoring.h` (diperbarui: fungsi konversi M2 terpisah)
  - `src/scoring.cpp` (diperbarui: skorLamaAntrean/skorKebutuhanLayanan/skorKetersediaanSumberDaya, hitungM2 pakai konversi terpisah)
  - `tools/test_m2.cpp` (baru)
  - `docs/m2_method.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `07_implementasi_m2.md`, `PROJECT_SPEC.md`, `docs/design.md`, `src/scoring.*`.
- Implementasi M2 (bobot tetap): waiting 40% (menit, URGENCY/BENEFIT min-max), service need 40% (level 0-4 URGENCY ordinal), resource 20% (unit, COST min-max; lebih rendah = skor lebih tinggi). `max==min` -> 50. Unknown -> DATA_INCOMPLETE, negatif/out-of-range -> INVALID. `M2 = 0.40*w + 0.40*n + 0.20*r`.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m2.cpp src/scoring.cpp src/linked_list.cpp -o tools/test_m2 && ./tools/test_m2` → PASS (`Passed: 21, Failed: 0`).
  - Regresi M1: `./tools/test_m1` → PASS (`Passed: 19, Failed: 0`).
  - Regresi tahap 05: `./tools/test_stage05` → PASS (`Passed: 14, Failed: 0`).
- Cakupan test M2: min/max/middle, max==min 50, kosong DATA_INCOMPLETE, negatif/5 INVALID, contoh manual (60,[0,120],need3,res5,[0,20])=65.00, min/max ekstrem, batas campuran, total bobot 100%.
- Build/test: PASS. Kendala: integrasi menu/ranking akhir dan stack undo file handling masih tahap berikutnya.
- Keputusan: tidak lanjut ke tahap 08.

### Tahap 08 — Integrasi M1/M2, skor akhir, dan menu
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/main.cpp` (baru)
  - `src/app.h` / `src/app.cpp` (baru)
  - `src/stack.h` / `src/stack.cpp` (baru, dipakai menu riwayat/undo)
  - `tools/test_stage08.cpp` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `08_integrasi_menu_ranking.md`, source tahap 04-07, dataset CSV.
- Implementasi: menu console (tampil/tambah/ubah/hapus/hitung skor/ranking/cari/riwayat-undo/simpan/muat/keluar); integrasi linked list + scoring M1/M2/S + selection sort ranking + linear search. Hanya record `VALID` dihitung dan diranking; record non-VALID ditampilkan dengan alasan. Validasi input nonangka/string kosong/EOF/pilihan luar menu/list kosong. Formula final: `S = 0.50*M1 + 0.50*M2`.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06` → PASS.
  - Smoke e2e: `printf '10\n\n5\n6\n7\n1\nK06-001\n7\n2\nAruna\n0\n' | ./app_k06` → PASS (load 30, hitung/ranking tampil, search ID/nama ditemukan).
  - Smoke invalid/edge: input nonangka/luar menu (`abc`,`99`) ditolak tanpa crash; tambah record invalid (level 5) => status INVALID dan tidak dihitung.
  - `g++ ... tools/test_stage08.cpp ... -o tools/test_stage08 && ./tools/test_stage08` → PASS (`Passed: 15, Failed: 0`) (load 30, formula S, urutan ranking, search, CRUD+undo, invalid tidak diranking).
- Build/test: PASS.
- Kendala/risiko: save/load awal masih sederhana sebelum hardening tahap 09.
- Keputusan: tidak lanjut ke tahap 09.

### Tahap 09 — Stack, riwayat, dan file handling
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `src/stack.h` / `src/stack.cpp` (finalisasi stack manual LIFO)
  - `src/csv_loader.h` / `src/csv_loader.cpp` (diperbarui: save+load transactional, escaping CSV)
  - `src/app.cpp` (pakai saveListToCsv/load transactional, pesan error jelas)
  - `tools/test_stage09.cpp` (baru)
  - `docs/stack_file_notes.md` (baru)
  - `tools/test_stage04.cpp` (disesuaikan ekspektasi ke transactional: tidak ada record parsial masuk saat gagal parse)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `09_stack_filehandling.md`, `src/stack.*`, `src/csv_loader.*`, `src/app.cpp`.
- Implementasi: Stack manual fixed-capacity array (push/pop/peek/isEmpty/isFull, overflow ditolak) untuk undo LIFO. Save/load CSV dengan escaping; load transactional (validasi ke temp, commit hanya jika semua valid) sehingga file hilang/kosong/rusak/field kurang/ID duplikat tidak merusak data aktif. Round-trip diuji.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06` → PASS.
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage09.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o tools/test_stage09 && ./tools/test_stage09` → PASS (`Passed: 30, Failed: 0`).
  - Regresi: `tools/test_stage04` → PASS (`Passed: 42, Failed: 0`) setelah penyesuaian ekspektasi transactional; `tools/test_stage08` → PASS (`Passed: 15, Failed: 0`).
- Build/test: PASS.
- Kendala/risiko: belum ada paket pengujian formal tahap 10/validasi sensitivitas tahap 11.
- Keputusan: tidak lanjut ke tahap 10.

### Tahap 10 — Pengujian fungsional dan algoritma
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `docs/test_plan.md` (baru)
  - `tools/test_stage10.cpp` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `10_pengujian.md`, source `src/*`, dataset `data/dataset_synthetic.csv`.
- Cakupan uji: clean build C++17 (`-Wall -Wextra -pedantic`), regresi tahap 04/05/M1/M2/08/09, dataset 30/unik/rentang, formula `S=0.50*M1+0.50*M2`, tie-break, sorting/searching, CRUD normal/duplikat/tidak ada, invalid/incomplete tidak diranking, stack overflow/LIFO, loader boundary (out-of-range/negatif), smoke e2e menu (nonangka/menu luar/EOF, muat-hitung-ranking-cari, CRUD+undo+save/load).
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06` → PASS.
  - Regresi: `test_stage04` PASS 42/0; `test_stage05` PASS 14/0; `test_m1` PASS 19/0; `test_m2` PASS 21/0; `test_stage08` PASS 15/0; `test_stage09` PASS 30/0.
  - `g++ ... tools/test_stage10.cpp ... -o tools/test_stage10 && ./tools/test_stage10` → PASS 27/0.
  - Smoke app: `printf 'abc\n99\n\n0\n' | ./app_k06` → PASS (input invalid ditangani, keluar normal). E2E load/rank/search → PASS. CRUD+undo+save/load menu → PASS (`Tersimpan 30`, `Berhasil muat 30`).
- Build/test: PASS (34 PASS, 0 FAIL, 1 NOT RUN).
- NOT RUN: pengujian demo web/parity browser (`web/` belum ada; `TEST_PARITY.md` belum dibuat pada tahap 10).
- Kendala/risiko: web demo belum dibuat (tahap 12); belum ada validasi sensitivitas formal (tahap 11).
- Keputusan: tidak lanjut ke tahap 11.

### Tahap 11 — Validasi data, statistik, dan sensitivitas
- Status: **DONE**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `tools/validate_stage11.cpp` (baru)
  - `docs/validation_report.md` (baru)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `11_validasi_sensitivitas.md`, `data/dataset_synthetic.csv`, `docs/data_dictionary.md`, `src/scoring.*`, `src/csv_loader.*`.
- Cakupan: validasi header/30 baris/ID unik/rentang/status/origin/seed; statistik deskriptif (min/max/mean/median, frekuensi level); ringkasan skor M1/M2/S baseline; cek normalisasi max==min/pembagian nol/outlier/unit; cek hubungan variabel sebagai karakteristik sintetis (bukan kausal/empiris); sensitivitas bobot WHAT-IF (4 skenario) tanpa mengubah baseline.
- Perintah & hasil (bukti):
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/validate_stage11.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp -o tools/validate_stage11` → PASS (build ulang setelah perbaikan warning gaya; exit 0).
  - `./tools/validate_stage11` → PASS (`VALIDATION: PASS`; header YES; 30 rows; loader OK 30/30; VALID=30 INCOMPLETE=0 INVALID=0 DuplicateID=0; Range/Origin/Seed errors 0; waiting/resource max!=min; outlier deskriptif 1 waiting, 1 resource).
- Build/test: PASS.
- Kendala/risiko: web demo/parity belum ada (tahap 12). Tidak ada klaim empiris/klinis.
- Keputusan: tidak lanjut ke tahap 12.

### Tahap 12 — Dokumentasi, demo web, audit final (lokal)
- Status: **DONE (artefak lokal lengkap) / DEPLOY_BLOCKED & PUBLISH_BLOCKED (publikasi)**
- Waktu pencatatan: 2026-12-15 (sesuai env)
- File dibuat/diubah:
  - `README.md` (baru)
  - `WEB_DEMO_URL.txt` (baru, status DEPLOY_BLOCKED - tidak ada URL palsu)
  - `TEST_PARITY.md` (baru)
  - `docs/laporan_teknis.md` (baru)
  - `docs/demo_guide.md` (baru)
  - `docs/rps_mapping.md` (baru)
  - `docs/audit_final.md` (baru)
  - `docs/acceptance_checklist.md` (baru)
  - `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset_synthetic.csv` (baru, demo statis)
  - `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/dataset_synthetic.csv` (salinan untuk GitHub Pages)
  - `PROGRESS.md` (diperbarui)
- Sumber yang dibaca: `12_dokumentasi_demo_audit.md`, `00_README.md`, `AGENTS.md`, source `src/*`, `data/dataset_synthetic.csv`, dokumen tahap sebelumnya.
- Perintah & hasil (bukti aktual):
  - `git remote -v` / `git status` → remote terkonfigurasi ke repo K06; working tree berisi artefak proyek belum di-commit.
  - `gh auth status` → **terautentikasi** (akun pemilik repo; detail token tidak dicatat). Auth OK.
  - Build final: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06` → PASS.
  - Regresi final: `test_stage04` 42/0 PASS; `test_stage05` 14/0 PASS; `test_m1` 19/0 PASS; `test_m2` 21/0 PASS; `test_stage08` 15/0 PASS; `test_stage09` 30/0 PASS; `test_stage10` 27/0 PASS.
  - Parity C++ vs JS: compile+run vektor C++ (`/tmp/get_vectors`) dan Node.js script pada data sama → hasil identik; `TEST_PARITY.md` mencatat 7/7 PASS (5 vektor ranking + 1 INVALID + 1 DATA_INCOMPLETE).
  - Audit secret: grep pola token/key/private-key/password/secret → **tidak ditemukan** (output kosong).
- Web demo:
  - Dibuat demo statis (`web/` dan salinan `docs/`) dengan fitur: muat 30 data, hitung/ranking VALID, filter status, cari ID/nama (linear), tambah/validasi record (DATA_INCOMPLETE/INVALID ditampilkan), statistik.
  - Batas jujur: Pages statis = bukan eksekusi binary C++17/bukan backend C++; C++17 implementasi utama.
  - `WEB_DEMO_URL.txt` = `DEPLOY_BLOCKED` (tidak ada URL palsu).
- Publikasi/deploy (GERBANG):
  - Persetujuan eksplisit pengguna untuk publikasi public + GitHub Pages: **BELUM DIBERIKAN**.
  - `git add/commit/push`: **NOT RUN** (menunggu persetujuan eksplisit).
  - Ubah visibility repo: **NOT RUN** (tidak ada kewenangan/izin).
  - Aktivasi GitHub Pages / verifikasi URL tanpa login: **NOT RUN / DEPLOY_BLOCKED**.
- Kendala/risiko: URL demo belum terverifikasi; butuh keputusan/persetujuan pengguna. Tidak ada indikasi biaya/billing; tidak ada FULL STOP model/kuota.
- Keputusan: berhenti di tahap 12. Tidak commit/push/publish tanpa persetujuan eksplisit.
