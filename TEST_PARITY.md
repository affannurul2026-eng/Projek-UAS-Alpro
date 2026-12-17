# TEST_PARITY — K06 (C++17 vs Web JS)

Tujuan: memastikan logika demo web statis (`web/app.js`) mencerminkan spesifikasi/implementasi C++17 untuk perhitungan dan status.

## Batas Teknis (jujur)
- GitHub Pages hanya meng-host file statis (HTML/CSS/JS). Demo web **bukan** eksekusi binary C++17 dan **bukan** backend C++.
- C++17 console adalah implementasi algoritma utama yang diuji di Codespaces (`g++`).
- Parity diuji pada vektor/status yang sama (bukan bukti formal untuk semua input).

## Metode Uji
- C++17: compile program vektor sementara `/tmp/get_vectors.cpp` dengan modul `src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp` lalu jalankan.
- Web JS: jalankan skrip Node.js (`node --input-type=commonjs`) yang mereplikasi rumus/validasi JS yang sama pada `data/dataset_synthetic.csv`.
- Tanggal uji: 2026-12-15 (env). Seed dataset: 42.

## Vektor Uji (>=5) dan Hasil Aktual
| # | Input/vektor | Yang dicek | C++17 (aktual) | Web JS (aktual) | Status |
|---|---|---|---|---|---|
| 1 | K06-001 (VALID, semua min) | M1,M2,S,rank | 0.00,5.00,2.50,rank=30 | 0.00,5.00,2.50,rank=30 | PASS |
| 2 | K06-002 (VALID, semua max/urgensi tinggi) | M1,M2,S,rank | 100.00,100.00,100.00,rank=1 | 100.00,100.00,100.00,rank=1 | PASS |
| 3 | K06-011 (VALID, nilai tengah) | M1,M2,S,rank | 50.00,48.33,49.17,rank=16 | 50.00,48.33,49.17,rank=16 | PASS |
| 4 | K06-012 (tie case dengan K06-011) | M1,M2,S,rank (tie-break S,M1,ID asc) | 50.00,48.33,49.17,rank=17 | 50.00,48.33,49.17,rank=17 | PASS |
| 5 | K06-021 (VALID, prioritas tinggi) | M1,M2,S,rank | 95.00,76.11,85.56,rank=2 | 95.00,76.11,85.56,rank=2 | PASS |
| 6 | Kasus INVALID (level di luar rentang: urgency=5) | status | INVALID (aturan loader/validasi C++) | INVALID | PASS |
| 7 | Kasus DATA_INCOMPLETE (id kosong) | status | DATA_INCOMPLETE (aturan loader/validasi C++) | DATA_INCOMPLETE | PASS |

## Hasil Ringkas
- Total vektor/status dicek: 7
- PASS: 7
- FAIL: 0
- NOT RUN: 0

## Catatan
- Perhitungan menggunakan presisi internal; tampilan 2 desimal.
- `DATA_INCOMPLETE`/`INVALID` tidak masuk perhitungan/ranking.
- Tie-break ranking: S desc, M1 desc, ID asc (sesuai implementasi C++ `src/ranking.cpp`).
