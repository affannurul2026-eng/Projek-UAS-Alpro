# Panduan Demo (8–12 Menit) — K06

## Persiapan (sebelum demo)
- Buka Codespaces/repo di folder proyek.
- Pastikan file `data/dataset_synthetic.csv` ada.
- (Opsional web) buka `web/index.html` lokal atau URL GitHub Pages jika sudah terverifikasi.

## Menit 0-2: Build & Jalankan C++17
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I./src \
  src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp \
  src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06
./app_k06
```
Tunjukkan build berhasil lalu menu tampil.

## Menit 2-3: Load 30 Data + Tampil
- Pilih `1` (muat CSV), tekan Enter untuk path default `data/dataset_synthetic.csv`.
- Pilih `2` untuk menampilkan data (30 record, status VALID).

## Menit 3-5: CRUD + Validasi
- Pilih `3` tambah record VALID contoh (tunjukkan masuk).
- Pilih `3` lagi dengan nilai kosong/out-of-range untuk menunjukkan `DATA_INCOMPLETE/INVALID` ditolak/ditandai sesuai validasi.
- Pilih `4` ubah record, `5` hapus record (tunjukkan pesan).

## Menit 5-7: Hitung Skor, Ranking, Search
- Pilih `6` Hitung Skor & Ranking: tampil M1/M2/S (2 desimal), ranking hanya VALID.
- Pilih `12` Ranking ulang (konfirmasi selection sort manual).
- Pilih `7` cari ID (contoh `K06-015`) dan ID tidak ada (`K06-999`).
- Pilih `8` cari nama (substring, contoh `Aruna`).

## Menit 7-9: Sorting, Pointer/Linked List, Stack, Call Stack
- Jelaskan sorting manual: `selectionSortRanking` di `src/ranking.cpp` (tanpa `std::sort`).
- Pointer/linked list: `Node* next`, traversal `linearSearchById/Name`, insert/delete di `src/linked_list.cpp`.
- Stack LIFO undo: lakukan CRUD lalu pilih `9` Undo (tunjukkan aksi dibalik).
- Call stack: jalankan test trace `./tools/test_stage05` (lihat `[CALL]/[RET]` `buildRanking -> hitungSemuaSkor -> hitungM1/...`) atau jelaskan dari kode.

## Menit 9-10: Save/Load
- Pilih `10` simpan ke path sementara mis. `/tmp/k06_demo.csv`.
- Pilih `1` muat kembali file tersebut untuk membuktikan save/load.

## Menit 10-12: Demo Web + Audit
- Buka demo web (URL GitHub Pages jika aktif, atau `web/index.html` lokal): muat data, hitung ranking, cari, tambah record invalid/incomplete.
- Tunjukkan batasan: web statis JS, bukan eksekusi C++.
- Tunjukkan bukti: `TEST_PARITY.md`, `docs/validation_report.md`, hasil test PASS, audit secret (grep kosong), `WEB_DEMO_URL.txt` status jujur.

## Catatan Saat Demo
- Jika ada error path CSV, gunakan path absolut.
- Jangan klaim deploy web aktif bila `WEB_DEMO_URL.txt` belum terverifikasi.
