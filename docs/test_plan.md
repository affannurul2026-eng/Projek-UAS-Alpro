# Test Plan — K06 Prioritas Layanan Kesehatan

## Lingkup
Pengujian tahap 10 untuk aplikasi C++17 console K06: CRUD linked list, validasi, M1/M2/S, sorting, searching, stack undo, save/load, dan dataset 30 record.

## Lingkungan
- OS: Linux (Codespaces)
- Compiler: `g++` (C++17), flag `-Wall -Wextra -pedantic`
- Tanggal uji: 2026-12-15

## Kasus Uji

| ID | Tujuan | Prasyarat | Input/Langkah | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|---|
| T10-BUILD | Clean build app | source ada | `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06` | compile sukses tanpa error | compile sukses (exit 0) | PASS |
| T10-REG-04 | Regresi linked list/CRUD/loader | test ada | build+run `tools/test_stage04.cpp` | semua PASS | Passed 42 Failed 0 | PASS |
| T10-REG-05 | Regresi sort/search/callstack | test ada | build+run `tools/test_stage05.cpp` | semua PASS | Passed 14 Failed 0 | PASS |
| T10-REG-M1 | Regresi M1 | test ada | build+run `tools/test_m1.cpp` | semua PASS | Passed 19 Failed 0 | PASS |
| T10-REG-M2 | Regresi M2 | test ada | build+run `tools/test_m2.cpp` | semua PASS | Passed 21 Failed 0 | PASS |
| T10-REG-08 | Regresi integrasi/menu logic | test ada | build+run `tools/test_stage08.cpp` | semua PASS | Passed 15 Failed 0 | PASS |
| T10-REG-09 | Regresi stack/file handling | test ada | build+run `tools/test_stage09.cpp` | semua PASS | Passed 30 Failed 0 | PASS |
| T10-01 | Load dataset 30 row | CSV ada | load `data/dataset_synthetic.csv` | ok, total_rows=30, loaded=30 | ok, total_rows=30, loaded=30 | PASS |
| T10-02 | Count node 30 | loaded | countNodes | 30 | 30 | PASS |
| T10-03 | ID unik 30 | loaded | cek duplikat ID | semua unik | unik (30) | PASS |
| T10-04 | Rentang/kategori valid | loaded | cek level 0-4, menit>=0, unit>=0 | semua dalam rentang | semua dalam rentang | PASS |
| T10-05 | Dataset utama VALID | loaded | cek status | semua VALID | semua VALID | PASS |
| T10-06 | Ranking hanya VALID | skor dihitung | buildRanking | 30 item | 30 item | PASS |
| T10-07 | Formula akhir K06 | skor dihitung | cek `S=0.50*M1+0.50*M2` | cocok untuk semua | cocok | PASS |
| T10-08 | Tie-break ID asc | K06-011/012 tie input | ranking | 011 sebelum 012, S sama | 011 sebelum 012, S sama | PASS |
| T10-09 | Urutan sort desc | ranking | cek S desc, M1 desc, ID asc | urutan benar | urutan benar | PASS |
| T10-10 | Search ID ada | loaded | cari K06-015 | ditemukan | ditemukan | PASS |
| T10-11 | Search ID tidak ada | loaded | cari K06-999 | null/tidak ditemukan | null | PASS |
| T10-12 | Search nama ada | loaded | cari "Bima" | 1 hasil | 1 hasil | PASS |
| T10-13 | Search nama tidak ada | loaded | cari "ZZZZ" | kosong | kosong | PASS |
| T10-14 | Tambah valid | loaded | insert K06-031 | count +1 | count 31 | PASS |
| T10-15 | Duplikat ditolak | K06-031 ada | insert ulang | ditolak | ditolak | PASS |
| T10-16 | Ubah ada | K06-031 ada | updateById | berhasil | berhasil | PASS |
| T10-17 | Ubah tidak ada | - | update K06-999 | gagal | gagal | PASS |
| T10-18 | Hapus ada | K06-031 ada | deleteById | berhasil | berhasil | PASS |
| T10-19 | Hapus tidak ada | - | delete K06-999 | gagal | gagal | PASS |
| T10-20 | Invalid/incomplete tidak diranking | tambahkan BAD1/INC1 | buildRanking | BAD1/INC1 tidak masuk | tidak masuk (ranking tetap 30) | PASS |
| T10-21 | Sort list kosong aman | list kosong | selection sort empty vector | aman | aman | PASS |
| T10-22 | Sort vector kosong | empty | selectionSortRanking | kosong | kosong | PASS |
| T10-23 | Search list kosong | empty | linearSearchById | null | null | PASS |
| T10-24 | Nilai batas/out-of-range | CSV level=5 | load temp parser | status INVALID | status INVALID | PASS |
| T10-25 | Nilai negatif | waiting=-5 | load temp parser | status INVALID | status INVALID | PASS |
| T10-26 | Stack overflow | cap 2 | push ke-3 | ditolak | ditolak | PASS |
| T10-27 | Stack LIFO | 2 item | pop | item terakhir keluar | note "2" | PASS |
| T10-SMOKE-IO | Input nonangka/luar menu/EOF | app jalan | `printf 'abc\n99\n\n0\n' | ./app_k06` | pesan error input, tidak crash | pesan "Input tidak valid..." & "Pilihan di luar menu", keluar normal | PASS |
| T10-SMOKE-E2E | E2E muat/hitung/ranking/cari | app jalan | `printf '10\n\n5\n6\n7\n1\nK06-001\n7\n2\nAruna\n0\n' | ./app_k06` | load 30, skor/ranking tampil, search ditemukan | sesuai (K06-001 ditemukan, ranking tampil) | PASS |
| T10-SMOKE-CRUD | CRUD+undo+save/load via menu | app jalan | scripted menu add/riwayat/ubah/undo/hapus/simpan/muat | aksi berhasil, file tersimpan/muat | "Data ditambahkan/diubah/Undo/ dihapus/Tersimpan 30/Berhasil muat 30" | PASS |
| T10-WEB | Demo web parity | web belum ada | cek folder `web/` | jika ada uji; jika tidak NOT RUN | folder `web/` tidak ada | NOT RUN |

## Ringkasan
- Total dieksekusi: 34 PASS, 0 FAIL, 1 NOT RUN (web belum ada).
- Defect formula: tidak ada.
- Catatan: loader menerima baris numerik out-of-range lalu menandai `INVALID` (tidak crash, tidak masuk ranking); perilaku ini konsisten dengan aturan validasi.
