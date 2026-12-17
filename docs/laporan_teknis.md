# Laporan Teknis — K06 Prioritas Layanan Kesehatan (Simulasi Fiktif)

## 1. Masalah
Layanan kesehatan simulasi memiliki antrean dengan urgensi/keparahan/kerentanan dan keterbatasan sumber daya yang berbeda. Diperlukan alat bantu edukasi untuk memprioritaskan kasus secara transparan berbasis data sintetis, tanpa membuat keputusan klinis nyata.

## 2. Kebutuhan
- Input: dataset CSV 30 record fiktif (seed 42), status validasi per record.
- Proses: validasi, hitung M1 (urgensi), M2 (antrean), skor akhir S, sorting ranking, searching, CRUD+undo.
- Output: tabel data, ranking VALID, laporan ringkas, file CSV tersimpan.
- Kendala: C++17/g++, stdlib saja, algoritma manual (tanpa `std::sort/find/list/stack`), data fiktif, no secret, full gratis.

## 3. Desain IPO (ringkas)
- Input: `data/dataset_synthetic.csv` / input menu.
- Process: parse+validasi -> linked list -> hitung skor (min-max dari VALID) -> selection sort ranking -> linear search / CRUD / stack undo.
- Output: layar console (tabel/ranking/pesan), CSV simpanan.
Detail: lihat `docs/design.md`.

## 4. Struktur Data
- `struct Candidate` (`src/candidate.h`): field identitas, 6 indikator, status/alasan, origin/seed, M1/M2/S.
- `Node { Candidate data; Node* next; }` + `LinkedList { head, tail, count }` (manual).
- `ActionStack` array tetap (`MAX_STACK=100`) berisi `Action{type, before, after}` untuk undo LIFO.
- `std::vector<RankingItem>` hanya untuk wadah hasil ranking (selection sort manual atas vector; bukan pengganti linked list).

## 5. Formula
- Ordinal level 0-4 (URGENCY): `0,25,50,75,100`.
- M1 = 0.50*Urgency + 0.30*Severity + 0.20*Vulnerability.
- M2 = 0.40*WaitingNorm(URGENCY,min-max) + 0.40*ServiceNeed + 0.20*ResourceNorm(COST,min-max).
- S = 0.50*M1 + 0.50*M2.
- Min-max: BENEFIT/URGENCY `100*(x-min)/(max-min)`, COST `100*(max-x)/(max-min)`. Jika `max==min` => 50 (dicatat). Normalisasi dihitung antar record VALID dalam dataset/skenario yang sama. Tampilkan 2 desimal, presisi internal dipertahankan.

## 6. Generator Data
- `tools/generate_data.cpp` (C++17) menghasilkan `data/dataset_synthetic.csv` deterministik.
- 30 record, seed default 42, `data_origin=SYNTHETIC`, nama fiktif, distribusi level 0-4, waiting/resource non-negatif dengan pola terkontrol. Bukti: `OK: generated 30 records... (seed=42)`.

## 7. Enam Materi RPS (terintegrasi)
| Materi | Implementasi | Bukti |
|---|---|---|
| Sorting manual | Selection Sort ranking (`selectionSortRanking`) | `src/ranking.cpp`, menu ranking, `tools/test_stage05.cpp` |
| Searching manual | Linear search by ID/nama | `src/linked_list.cpp` (`linearSearchById/Name`), menu cari, test 04/10 |
| Pointer | Node linked list (`Node* next`), traversal pointer | `src/linked_list.h/.cpp` |
| Linked list manual | insert/delete/update/traverse/clear | `src/linked_list.*`, `docs/linked_list_notes.md` |
| Stack LIFO manual | push/pop/undo ADD/UPDATE/DELETE | `src/stack.*`, menu undo, test 08/09 |
| Call stack (fungsi bertingkat) | `showRanking -> buildRanking -> hitungSemuaSkor -> hitungM1/hitungM2 -> ...` dengan trace | `src/ranking.cpp/scoring.cpp`, `tools/test_stage05.cpp` output [CALL]/[RET] |

## 8. Implementasi
- Modular C++17: loader CSV transactional+escaping, validator status, scoring, ranking, stack undo, app menu.
- Cegah memory leak: `clearList` membebaskan semua node; dipanggil saat reload/exit.
- Web demo statis (`web/` & `docs/`) memakai JS yang mencerminkan rumus/status C++; bukan eksekusi C++.

## 9. Pengujian (bukti aktual)
- Build utama: PASS (`g++ -std=c++17 -Wall -Wextra -pedantic -I./src ... -o app_k06`).
- Test: `test_stage04` 42/0 PASS; `test_stage05` 14/0 PASS; `test_m1` 19/0 PASS; `test_m2` 21/0 PASS; `test_stage08` 15/0 PASS; `test_stage09` 30/0 PASS; `test_stage10` 27/0 PASS.
- Validasi data/sensitivitas: `tools/validate_stage11.cpp` PASS (`VALIDATION: PASS`, 30 VALID, 0 duplikat, range/seed/origin OK).
- Parity web vs C++: `TEST_PARITY.md` 7/7 PASS (vektor sama).
- Web deploy/uji URL tanpa login: **NOT RUN / DEPLOY_BLOCKED** (belum ada persetujuan publikasi).

## 10. Validasi & Sensitivitas
- Dataset lolos validasi teknis (unik, lengkap, rentang benar, seed/origin konsisten).
- Statistik deskriptif & outlier deskriptif dicatat (waiting 1, resource 1; masih dalam rentang).
- Sensitivitas bobot WHAT-IF (S1-S4) menunjukkan beberapa peringkat tengah berubah (mis. K06-003), ekstrem stabil; baseline tidak diubah. Bukan bukti klinis/empiris/kausal.

## 11. Keterbatasan
- Data sintetis kecil (30), bukan data nyata; tidak untuk keputusan klinis.
- Bobot/rubrik adalah asumsi simulasi edukasi.
- Demo web statis tidak mengeksekusi C++ binary.
- Belum ada deploy GitHub Pages terverifikasi (butuh persetujuan pemilik repo).

## 12. Audit
- Secret scan pola token/key/private key/password/secret: **tidak ditemukan** oleh grep pola (hasil kosong).
- Tidak ada data pribadi/PII nyata.
- Tidak ada dependency/layanan berbayar ditambahkan.
- Git commit/push/publish: **BELUM DILAKUKAN** (menunggu persetujuan eksplisit pengguna).
