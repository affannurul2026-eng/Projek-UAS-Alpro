# Laporan Validasi, Statistik, dan Sensitivitas (Tahap 11) — K06

## Ruang Lingkup
Validasi dataset sintetis `data/dataset_synthetic.csv` (K06 Prioritas Layanan Kesehatan, simulasi fiktif) dan analisis sensitivitas bobot WHAT-IF.  
**Batasan:** data sintetis/simulasi edukasi; **bukan** bukti empiris, bukan kausalitas, bukan triase klinis/diagnosis/rekomendasi medis/keputusan layanan nyata, bukan klaim fairness/keamanan/standar profesional.

## Metode / Bukti Eksekusi
- Validator C++17: `tools/validate_stage11.cpp` (membaca CSV, cek header/30 baris/ID unik/tipe-rentang/status/origin/seed, hitung statistik, cek normalisasi/outlier/unit, cek hubungan desain sintetis, jalankan skenario sensitivitas bobot WHAT-IF).
- Perintah build (clean):  
  `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/validate_stage11.cpp src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/ranking.cpp -o tools/validate_stage11`  
  Hasil: **PASS** (exit 0, tanpa error; warning gaya sempat muncul lalu diperbaiki, build ulang bersih).
- Perintah jalankan: `./tools/validate_stage11`  
  Hasil akhir program: **`VALIDATION: PASS`**.

## 1. Hasil Validasi Data (Aktual)
| Cek | Hasil |
|---|---|
| Header cocok spesifikasi | YES |
| Jumlah baris data (tanpa header) | 30 |
| Loader (`loadCsvToList`) | OK, total_rows=30, loaded=30 |
| Node count | 30 |
| ID unik / duplikat | DuplicateID=0 (30 unik) |
| Status | VALID=30, DATA_INCOMPLETE=0, INVALID=0 |
| Rentang nilai (level 0-4, waiting>=0, resource>=0) | Range errors=0 |
| Konsistensi metadata | Origin!=SYNTHETIC=0, Seed!=42=0 |
| Tipe/parse | PASS (loader berhasil parse semua baris) |
| Konsistensi turunan | Tidak ada field turunan; nilai numerik/level konsisten dengan rentang dan satuan |

## 2. Statistik Deskriptif (Dataset 30 Record)
| Variabel | n | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|---:|
| Urgency level (0-4) | 30 | 0.00 | 4.00 | 2.00 | 2.00 |
| Severity level (0-4) | 30 | 0.00 | 4.00 | 2.03 | 2.00 |
| Vulnerability level (0-4) | 30 | 0.00 | 4.00 | 1.77 | 2.00 |
| Waiting minutes (menit) | 30 | 0.00 | 180.00 | 59.67 | 58.00 |
| Service need level (0-4) | 30 | 0.00 | 4.00 | 2.30 | 2.00 |
| Resource available (unit) | 30 | 0.00 | 20.00 | 6.53 | 6.00 |

Frekuensi kategori level:
- Urgency: L0=7, L1=3, L2=10, L3=3, L4=7
- Severity: L0=6, L1=5, L2=5, L3=10, L4=4
- Vulnerability: L0=4, L1=7, L2=13, L3=4, L4=2
- Service need: L0=4, L1=4, L2=10, L3=3, L4=9

## 3. Ringkasan Skor Baseline (VALID=30)
Baseline (sesuai data dictionary/spec, **tidak diubah**):  
- M1 = 0.50*Urgency + 0.30*Severity + 0.20*Vulnerability  
- M2 = 0.40*Waiting(URGENCY min-max) + 0.40*Need(ordinal) + 0.20*Resource(COST min-max)  
- S  = 0.50*M1 + 0.50*M2

| Skor | n | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|---:|
| M1 | 30 | 0.00 | 100.00 | 49.08 | 51.25 |
| M2 | 30 | 5.00 | 100.00 | 49.73 | 46.94 |
| S final | 30 | 2.50 | 100.00 | 49.40 | 49.18 |

Top 5 baseline: K06-002(100.00), K06-021(85.56), K06-007(83.28), K06-024(81.53), K06-025(79.25)  
Bottom 5 baseline: K06-018(16.31), K06-016(15.89), K06-009(12.78), K06-005(9.83), K06-001(2.50)

## 4. Normalisasi, max==min, Pembagian Nol, Outlier, Unit
- Waiting min==max? **NO** (0.00 vs 180.00). Resource min==max? **NO** (0.00 vs 20.00).
- Risiko pembagian nol: **tidak ada** (min!=max untuk indikator numerik min-max; ordinal pakai mapping tetap).
- Outlier sederhana (>2SD, pemeriksaan deskriptif): waiting_minutes = 1 (mean=59.67, sd=34.32); resource_available_units = 1 (mean=6.53, sd=4.59). Outlier dipertahankan sebagai kasus batas sintetis (bukan error).
- Unit/kesesuaian: level 0-4 (integer) untuk urgency/severity/vulnerability/service_need; waiting dalam menit >=0; resource dalam unit >=0. **Konsisten**.

## 5. Hubungan Variabel (Karakteristik Data Sintetis)
*Catatan: ini karakteristik desain data sintetis untuk pengujian, **bukan bukti empiris/kausal**.*
- Rata-rata waiting per need level: L0=17.25 (n=4), L1=36.75 (n=4), L2=56.10 (n=10), L3=45.33 (n=3), L4=97.44 (n=9) — pola naik secara umum sesuai desain generator.
- Severity dalam +/-1 dari urgency: 30/30 (korelasi desain).
- Rata-rata resource saat need>=3: 3.67 (n=12) vs need<=2: 8.44 (n=18) — sesuai desain resource berlawanan beban.

## 6. Sensitivitas Bobot (WHAT-IF, Terpisah dari Baseline)
**Baseline tidak diubah.** Skenario hanya simulasi perbandingan.

| Skenario | Perubahan bobot (WHAT-IF) | Top 5 (ID(S)) |
|---|---|---|
| Baseline | Final 0.50*M1+0.50*M2; M1(0.50,0.30,0.20); M2(0.40,0.40,0.20) | K06-002(100.00), K06-021(85.56), K06-007(83.28), K06-024(81.53), K06-025(79.25) |
| S1 | Final 0.70*M1 + 0.30*M2 | K06-002(100.00), K06-021(89.33), K06-007(83.97), K06-024(81.92), K06-025(80.55) |
| S2 | Final 0.30*M1 + 0.70*M2 | K06-002(100.00), K06-007(82.59), K06-021(81.78), K06-024(81.14), K06-025(77.95) |
| S3 | M1(0.70,0.20,0.10) | K06-002(100.00), K06-007(87.03), K06-021(86.81), K06-024(85.28), K06-025(83.00) |
| S4 | M2(0.20,0.30,0.50) resource lebih berat | K06-002(100.00), K06-021(88.53), K06-007(87.89), K06-024(85.39), K06-025(81.25) |

Perubahan peringkat contoh:
- K06-002: 1/1/1/1/1 (stabil atas)
- K06-021: 2/2/3/3/2 (sedikit bergeser)
- K06-003: 12/9/18/11/18 (sensitif terhadap bobot)
- K06-026: 9/10/8/9/10 (relatif stabil)
- K06-001: 30/30/30/30/30 (stabil bawah)

Interpretasi: beberapa peringkat tengah sensitif terhadap bobot (khususnya K06-003), sedangkan ekstrem atas/bawah relatif stabil. Ini observasi skenario simulasi, bukan kesimpulan klinis.

## 7. Temuan, Keterbatasan, Rekomendasi
Temuan:
- Dataset memenuhi aturan validasi teknis tahap 11 (30 record, unik, lengkap, rentang benar, seed/origin konsisten).
- Tidak ada max==min pada indikator numerik baseline; tidak ada pembagian nol.
- Ada 1 outlier deskriptif pada waiting dan 1 pada resource (masih dalam rentang sah).

Keterbatasan:
- Data sintetis, kecil (30), dan dibangkitkan dengan aturan sederhana; tidak mewakili populasi nyata.
- Hubungan variabel adalah desain generator, bukan bukti empiris/kausal.
- Sensitivitas hanya 4 skenario WHAT-IF sederhana.

Rekomendasi:
- Pertahankan baseline data dictionary; gunakan skenario WHAT-IF hanya sebagai lampiran analisis.
- Jika ada fixture `DATA_INCOMPLETE/INVALID` terpisah untuk demo, uji loader/validasi secara eksplisit (sudah didukung tahap 04/09/10).
- Jangan gunakan hasil untuk keputusan klinis/nyata.
