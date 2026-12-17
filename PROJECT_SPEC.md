# PROJECT_SPEC — K06 Prioritas Layanan Kesehatan

## 1. Identitas
- Kelompok: **K06**
- Studi kasus: **Prioritas Layanan Kesehatan (simulasi, fiktif)**
- Modul: **M1-Urgensi** dan **M2-Antrean**
- Formula skor akhir: **`S = 0.50*M1 + 0.50*M2`**
- Implementasi utama: **C++17 console (`g++`, standard library)**; demo web statis (HTML/CSS/JS) hanya antarmuka uji parity.
- Sumber spesifikasi: `00_README.md` dan `01_analisis_spesifikasi.md` (paket tugas). Dokumen "pembagian kelompok/workbook data dictionary" eksternal **tidak ditemukan** di workspace saat tahap 01; spesifikasi K06 diambil dari paket ini sebagai sumber kerja.

## 2. Masalah
Fasilitas layanan simulasi perlu mengurutkan 30 kasus fiktif berdasarkan urgensi kondisi dan kondisi antrean agar penanganan prioritas dapat diuji secara transparan dan reproducible. Tanpa sistem, penentuan prioritas rawan tidak konsisten dan sulit diaudit.

## 3. Tujuan
1. Menghasilkan dataset sintetis tepat 30 record fiktif (seed default 42, reproducible).
2. Menghitung skor M1, M2, dan S secara deterministik sesuai bobot/arah/rubrik.
3. Menyediakan ranking prioritas yang dapat dijelaskan (audit trail per indikator).
4. Mendemonstrasikan 6 materi RPS (sorting manual, searching manual, pointer, linked list manual, stack LIFO manual, call stack) dalam satu aplikasi console terintegrasi.

## 4. Aktor
- **Operator/Analis (pengguna console):** memuat/generate data, melihat data, menghitung skor, melihat ranking, mencari record, mengelola data (CRUD), menjalankan undo, ekspor/laporan.
- **Dosen/Penguji:** menjalankan build/test/demo, memeriksa kesesuaian rumus dan bukti.

## 5. Ruang lingkup
**Termasuk:** simulasi prioritas layanan kesehatan berbasis 30 record fiktif; perhitungan M1/M2/S; ranking; pencarian; CRUD in-memory; undo; file handling untuk dataset/laporan; demo web statis parity.
**Tidak termasuk (non-fitur):** triase klinis nyata, diagnosis, rekomendasi medis, keputusan layanan kesehatan nyata, integrasi database/server/API berbayar, data pasien nyata, autentikasi pengguna nyata, GUI native/mobile.

## 6. Fitur inti
- Generate/load 30 data sintetis fiktif (seed 42).
- Tampilkan daftar record dan status validasi (`VALID`/`DATA_INCOMPLETE`/`INVALID`).
- Hitung skor indikator (0–100), M1, M2, S untuk record VALID.
- Ranking descending berdasarkan S (tie-breaker deterministik: S desc, M1 desc, M2 desc, id asc).
- Pencarian manual berdasarkan ID/nama (linear search).
- CRUD record pada linked list manual (tambah/ubah/hapus/tampil) dengan validasi.
- Undo aksi mutasi via stack LIFO manual.
- Simpan/muat data dan ekspor laporan (file handling).
- Tampilkan jejak call stack (pemanggilan fungsi bertingkat) pada operasi inti.

## 7. Kebutuhan fungsional (ringkas)
- KF1: Sistem dapat menghasilkan tepat 30 record sintetis fiktif dengan seed 42.
- KF2: Sistem memvalidasi setiap record; hanya `VALID` yang masuk perhitungan/ranking.
- KF3: Sistem menghitung skor indikator sesuai arah (URGENCY/BENEFIT/COST) dan rubrik/normalisasi.
- KF4: Sistem menghitung `M1 = Σ(bobot/100 * skor_indikator)`, `M2` sama, `S = 0.50*M1 + 0.50*M2`.
- KF5: Sistem mengurutkan ranking dengan sorting manual (Selection Sort) descending S.
- KF6: Sistem mencari record dengan searching manual (Linear Search).
- KF7: Sistem menyimpan data pada linked list manual dan mendukung CRUD via pointer.
- KF8: Sistem menyediakan undo berbasis stack LIFO manual untuk operasi mutasi.
- KF9: Sistem mencatat/menampilkan call stack melalui fungsi bertingkat.
- KF10: Sistem menyimpan/memuat file data dan menulis laporan hasil.
- KF11: Sistem menolak record invalid/incomplete masuk ranking dan menampilkan alasan/status.

## 8. Kebutuhan nonfungsional
- KNF1: C++17, kompilasi `g++` (standard library saja).
- KNF2: Deterministik untuk seed sama.
- KNF3: Tanpa ketergantungan berbayar; berjalan di Codespaces.
- KNF4: Kode modular, mudah diuji; tidak ada secret/credential.
- KNF5: Presisi internal disimpan; tampilan skor 2 desimal.
- KNF6: Pesan error/validasi jelas; tidak crash pada input umum yang salah.

## 9. Input — Proses — Output
| Input | Proses | Output |
|---|---|---|
| Perintah menu; seed (default 42); data record (generate/load/manual) | Validasi record → konversi skor indikator → agregasi M1/M2 → hitung S → sort/search/CRUD/undo | Tabel data, status validasi, skor M1/M2/S (2 desimal), ranking, hasil pencarian, file data/laporan, log aksi/undo |
| Field record K06 (lihat struktur data) | Cek range/kosong/tipe; normalisasi min-maks atau rubrik level | Status `VALID`/`DATA_INCOMPLETE`/`INVALID` + alasan |

## 10. Struktur data (rencana)
- `CaseRecord`: `id` (string/int unik), `nama_fiktif`, `urgency_level` (0-4), `severity_level` (0-4), `vulnerability_level` (0-4), `waiting_minutes` (>=0), `service_need_level` (0-4), `resource_available_units` (>=0), `status` (VALID/DATA_INCOMPLETE/INVALID), `m1`, `m2`, `s`.
- Linked list manual: `Node { CaseRecord data; Node* next; }`.
- Stack LIFO manual: array/linked-node stack berisi snapshot aksi (tipe aksi + data sebelum/sesudah) untuk undo.

## 11. Definisi indikator, bobot, arah, rubrik (WAJIB — tidak diubah)

### M1 — Urgensi (bobot modul 50%)
| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Tingkat urgensi simulasi | 50% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |
| Tingkat keparahan simulasi | 30% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |
| Faktor kerentanan | 20% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |

### M2 — Antrean (bobot modul 50%)
| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Lama antrean | 40% | menit | URGENCY | Waktu tunggu lebih lama mendapat skor prioritas lebih tinggi |
| Kebutuhan layanan | 40% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |
| Ketersediaan sumber daya | 20% | unit tersedia | COST | Ketersediaan lebih rendah mendapat skor keterbatasan lebih tinggi |

**Agregasi:** `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot per modul = 100%. `S = 0.50*M1 + 0.50*M2`.

## 12. Aturan konversi skor
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: diperlakukan seperti BENEFIT (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, skor = 50 untuk seluruh record indikator tersebut (dicatat).
- Ordinal urgency level 0–4: 0,25,50,75,100. Ordinal cost level 0–4: 100,75,50,25,0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama.
- Presisi internal disimpan; tampilan 2 desimal. Jangan bulatkan indikator sebelum agregasi.

## 13. Status data / validasi
| Status | Makna | Perlakuan |
|---|---|---|
| `VALID` | Semua field wajib ada, tipe/rentang benar | Dihitung dan dapat diranking |
| `DATA_INCOMPLETE` | Ada field wajib kosong/tidak diketahui | **Tidak** dihitung, **tidak** masuk ranking; tampilkan alasan |
| `INVALID` | Nilai di luar rentang/tipe salah/inkonsisten | **Tidak** dihitung, **tidak** masuk ranking; tampilkan alasan |

Aturan rentang K06:
- `urgency_level`, `severity_level`, `vulnerability_level`, `service_need_level`: integer 0–4 (kosong = DATA_INCOMPLETE; di luar rentang = INVALID).
- `waiting_minutes`: numerik >= 0 (kosong = DATA_INCOMPLETE; <0 = INVALID).
- `resource_available_units`: numerik >= 0 (kosong = DATA_INCOMPLETE; <0 = INVALID).
- `id`/`nama_fiktif` kosong = DATA_INCOMPLETE.

## 14. Pemetaan 6 materi RPS ke fungsi aplikasi

| Materi RPS | Wujud di aplikasi K06 | Lokasi fungsi (rencana) |
|---|---|---|
| Sorting manual (Selection Sort) | Urutkan ranking berdasarkan S desc (tie: M1 desc, M2 desc, id asc) | `sortRanking()` / `selectionSort()` pada modul ranking |
| Searching manual (Linear Search) | Cari kasus berdasarkan ID atau nama fiktif | `linearSearchById()` / `linearSearchByName()` |
| Pointer | Operasi node linked list (next pointer), pass-by-pointer/reference untuk update/hitung, swap pointer/data saat sort | parameter fungsi `Node*`, akses `->next`, update via pointer |
| Linked List manual | Penyimpanan utama record sebagai singly linked list manual | `struct Node`, `append/insert/delete/update/traverse` |
| Stack LIFO manual | Undo aksi CRUD/load (push state sebelum mutasi; pop saat undo) | `struct ActionStack`, `push()`, `pop()`, `isEmpty()` |
| Call Stack (fungsi bertingkat) | Rantai pemanggilan: `main/menu -> prosesRanking -> hitungS -> hitungM1/hitungM2 -> skorIndikator/normalisasi`; jejak dapat ditampilkan | fungsi bertingkat + output jejak call stack |

## 15. Risiko dan mitigasi
| Risiko | Dampak | Mitigasi |
|---|---|---|
| Rumus/bobot salah ketik | Hasil ranking salah | Salin bobot dari spec; uji dengan test vector manual |
| Data tidak lengkap/invalid masuk ranking | Hasil tidak valid | Gate status VALID sebelum hitung/ranking |
| Normalisasi max==min | Division by zero | Aturan skor = 50 + catatan |
| Undo merusak state | Data hilang/tidak konsisten | Simpan snapshot aksi; uji push/pop |
| Big Pickle/Codespaces limit | Pekerjaan terhenti | FULL STOP, simpan progres di `PROGRESS.md` |
| Kebocoran data/secret | Risiko privasi/keamanan | Data fiktif saja; cek sebelum commit/push |

## 16. Batasan
- Simulasi edukasi UAS; **bukan** triase klinis/diagnosis/rekomendasi medis/keputusan layanan nyata.
- Tidak menggunakan data pasien nyata.
- Tidak ada klaim build/test tanpa bukti eksekusi.
- Tidak ada pembayaran/billing/provider AI lain.

## 17. Acceptance criteria tahap 01
- [x] `PROJECT_SPEC.md` ada dan memuat masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, KF/KNF, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Definisi indikator/bobot/arah/rubrik/formula K06 tersalin tepat (bobot tidak diubah).
- [x] Pemetaan 6 materi RPS ke fungsi nyata terdokumentasi.
- [x] Status `VALID`/`DATA_INCOMPLETE`/`INVALID` didefinisikan; hanya VALID dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` dibuat.
- [x] Tidak ada coding fitur aplikasi pada tahap ini.
