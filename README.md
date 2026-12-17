# K06 — Prioritas Layanan Kesehatan (Simulasi Fiktif)

Proyek UAS Algoritma & Pemrograman (K06). Aplikasi console **C++17** untuk simulasi prioritas layanan kesehatan berbasis data sintetis (bukan sistem klinis nyata).

> **Peringatan**: Data sepenuhnya fiktif (30 record, seed 42). Bukan triase klinis, diagnosis, rekomendasi medis, atau keputusan layanan kesehatan nyata. Jangan gunakan data pasien/identitas nyata.

## Fitur
- Load dataset CSV sintetis (30 record) ke linked list manual.
- Validasi status: `VALID`, `DATA_INCOMPLETE`, `INVALID` (hanya `VALID` dihitung/diranking).
- CRUD: tambah, ubah, hapus record; stack undo manual (LIFO).
- Hitung skor M1 (urgensi) + M2 (antrean) + skor akhir `S = 0.50*M1 + 0.50*M2`.
- Ranking manual (Selection Sort) dengan tie-break `S desc, M1 desc, ID asc`.
- Pencarian manual (Linear Search) berdasarkan ID / nama.
- Save/load CSV (path ditentukan pengguna; default dataset).
- Demo web statis (`web/` / `docs/`) untuk tampilan/parity rumus (bukan backend C++).

## Kebutuhan
- C++17 compiler: `g++`
- Linux/Codespaces (gratis)
- Node.js (opsional, hanya untuk cek parity skrip lokal) — bukan dependency runtime C++

## Build & Run (Codespaces)
```bash
# build
g++ -std=c++17 -Wall -Wextra -pedantic -I./src \
  src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp \
  src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06

# run
./app_k06
```

Menu utama (angka): 1 Muat CSV, 2 Tampil data, 3 Tambah, 4 Ubah, 5 Hapus, 6 Hitung & Ranking, 7 Cari ID, 8 Cari Nama, 9 Undo, 10 Simpan CSV, 11 Laporan ringkas, 12 Ranking ulang, 0 Keluar.  
Default path CSV: `data/dataset_synthetic.csv`.

## Struktur Folder
```text
.
├── src/                    # Implementasi utama C++17 (modular)
│   ├── main.cpp            # entry point
│   ├── app.*               # menu/flow console
│   ├── candidate.h         # struct Candidate
│   ├── linked_list.*       # linked list manual + linear search
│   ├── csv_loader.*        # load/save/validasi CSV (transactional)
│   ├── scoring.*           # M1/M2/S (manual)
│   ├── ranking.*           # selection sort manual + ranking
│   └── stack.*             # stack LIFO manual (undo)
├── data/
│   └── dataset_synthetic.csv   # 30 record fiktif, seed 42
├── tools/                  # generator & test/validator C++ (bukan implementasi utama produk)
├── docs/                   # desain, data dictionary, catatan, laporan, web (untuk Pages)
├── web/                    # sumber demo web statis
├── tests/                  # (placeholder; test ada di tools/)
├── TEST_PARITY.md          # bukti parity C++ vs JS (7 vektor/status, PASS)
├── WEB_DEMO_URL.txt        # status/URL demo web (harus diverifikasi)
├── PROJECT_SPEC.md
├── PROGRESS.md
└── 00_README.md..12_*.md    # instruksi tahap
```

## Dataset
- File: `data/dataset_synthetic.csv` (30 baris data + header).
- Generator (reproducible): `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o tools/generate_data && ./tools/generate_data`
- Default seed: 42. Kolom/aturan: lihat `docs/data_dictionary.md`.
- Nilai kosong/tidak diketahui => `DATA_INCOMPLETE` (bukan 0). Di luar rentang => `INVALID`. Keduanya tidak masuk ranking.

## Demo Web (GitHub Pages, statis)
- URL: lihat `WEB_DEMO_URL.txt` (**belum diverifikasi / DEPLOY_BLOCKED** pada tahap ini karena belum ada persetujuan publikasi & aktivasi Pages).
- Cara akses dosen (jika URL sudah aktif): buka URL di browser (mode tanpa login) — cukup URL, tanpa install.
- Fitur yang bisa dicoba: muat 30 data, hitung skor & ranking, filter status, cari ID/nama, tambah/validasi record (menampilkan DATA_INCOMPLETE/INVALID), lihat ranking VALID.
- Batasan: demo statis HTML/CSS/JS; **bukan** eksekusi binary C++17 dan bukan backend C++. C++17 adalah sumber kebenaran algoritma.

## Cara Audit C++17 (dosen/reviewer)
```bash
# build utama
g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/app.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o app_k06
# test
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage04.cpp src/linked_list.cpp src/csv_loader.cpp -o tools/test_stage04 && ./tools/test_stage04
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage05.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp -o tools/test_stage05 && ./tools/test_stage05
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m1.cpp src/scoring.cpp -o tools/test_m1 && ./tools/test_m1
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m2.cpp src/scoring.cpp -o tools/test_m2 && ./tools/test_m2
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage08.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o tools/test_stage08 && ./tools/test_stage08
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage09.cpp src/linked_list.cpp src/csv_loader.cpp src/stack.cpp -o tools/test_stage09 && ./tools/test_stage09
g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage10.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp src/stack.cpp -o tools/test_stage10 && ./tools/test_stage10
```

## Troubleshooting
- `g++: command not found`: pastikan di Codespaces/Linux dengan g++ terpasang.
- CSV gagal dimuat: cek path (`data/dataset_synthetic.csv`) dan header/format; lihat pesan error loader.
- Baris ditandai `DATA_INCOMPLETE/INVALID`: perbaiki nilai kosong/rentang; record tersebut tidak masuk ranking (sesuai aturan).
- Skor tidak muncul: jalankan menu "Hitung Skor & Ranking" setelah load data valid.
- GitHub Pages tidak aktif: butuh persetujuan publikasi eksplisit + pengaturan Pages oleh pemilik repo; jangan aktifkan billing.

## Batasan
- Simulasi edukasi; bobot/rubrik bukan standar klinis/kebijakan nyata.
- Tidak ada klaim fairness/keamanan/akurasi medis.
- Jangan commit/push/publish tanpa persetujuan eksplisit dan audit secret/data pribadi.
