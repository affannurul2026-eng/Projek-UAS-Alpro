# Metode M1 — Urgensi (K06 Prioritas Layanan Kesehatan)

## Tujuan
Menghitung skor modul **M1 (Urgensi)** dari 3 indikator sesuai spesifikasi K06. Hasil M1 dipakai sebagai komponen skor akhir: `S = 0.50*M1 + 0.50*M2`.

## Indikator, Bobot, Arah, Rubrik
Total bobot M1 = **100%**.

| Indikator | Field | Bobot | Satuan | Arah | Rubrik |
|---|---|---:|---|---|---|
| Tingkat urgensi simulasi | `urgency_level` | 50% | level 0–4 | URGENCY | 0=0, 1=25, 2=50, 3=75, 4=100 |
| Tingkat keparahan simulasi | `severity_level` | 30% | level 0–4 | URGENCY | 0=0, 1=25, 2=50, 3=75, 4=100 |
| Faktor kerentanan | `vulnerability_level` | 20% | level 0–4 | URGENCY | 0=0, 1=25, 2=50, 3=75, 4=100 |

## Rumus
Konversi level ordinal (URGENCY):
- `skor = level * 25` untuk level valid 0..4.

Agregasi M1:
- `M1 = 0.50*skor_urgensi + 0.30*skor_keparahan + 0.20*skor_kerentanan`
- Ekuivalen: `M1 = Σ((bobot/100) * skor_indikator)`.

## Aturan Validasi / Konversi
- Level 0–4: dipetakan eksplisit ke 0,25,50,75,100.
- Nilai kosong/tidak diketahui: `DATA_INCOMPLETE` (bukan 0).
- Nilai di luar rentang (mis. -1, 5): `INVALID`.
- Record dengan status bukan `VALID` tidak dihitung dan tidak masuk ranking.
- URGENCY diperlakukan seperti BENEFIT (nilai lebih besar = prioritas lebih tinggi).
- Aturan umum normalisasi (untuk indikator numerik modul lain): BENEFIT `100*(x-min)/(max-min)`, COST `100*(max-x)/(max-min)`, jika `max==min` maka skor 50. (M1 memakai ordinal level, bukan min-max.)
- Presisi internal disimpan (double); tampilan 2 desimal; tidak membulatkan indikator sebelum agregasi.

## Contoh Perhitungan Manual
Contoh kasus:
- `urgency_level = 4` -> skor urgensi = 100
- `severity_level = 2` -> skor keparahan = 50
- `vulnerability_level = 1` -> skor kerentanan = 25

Perhitungan:
- `M1 = 0.50*100 + 0.30*50 + 0.20*25`
- `M1 = 50 + 15 + 5`
- `M1 = 70.00`

Contoh batas:
- Minimum (0,0,0): `0.50*0 + 0.30*0 + 0.20*0 = 0.00`
- Maksimum (4,4,4): `0.50*100 + 0.30*100 + 0.20*100 = 100.00`
- Tengah (2,2,2): `0.50*50 + 0.30*50 + 0.20*50 = 50.00`

## Implementasi (C++)
- `src/scoring.h` / `src/scoring.cpp`
  - `skorOrdinalLevel(nama, level, isKnown)` -> `IndicatorScore` (score/status/reason; mapping eksplisit; unknown=DATA_INCOMPLETE; out-of-range=INVALID)
  - `skorUrgensi(level,isKnown)` (konversi terpisah)
  - `skorKeparahan(level,isKnown)` (konversi terpisah)
  - `skorKerentanan(level,isKnown)` (konversi terpisah)
  - `hitungM1(candidate, cfg)` -> agregasi bobot (tanpa pembulatan indikator)

## Bukti Uji
- `tools/test_m1.cpp` (unit test): mapping 0-4, fungsi indikator terpisah, data kosong DATA_INCOMPLETE, out-of-range INVALID, contoh manual M1=70, min/max/tengah/batas campuran, cek total bobot 100%, cek aturan max==min benefit/cost.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m1.cpp src/scoring.cpp src/linked_list.cpp -o tools/test_m1 && ./tools/test_m1`
- Hasil: **PASS (19/19)**.

## Asumsi & Keterbatasan
- Data fiktif/simulasi edukasi; bukan triase klinis/diagnosis/rekomendasi medis.
- Rubrik level 0-4 adalah skala simulasi, bukan standar klinis.
- M1 hanya dihitung untuk record `VALID`.
- Tidak ada pembobotan ulang di luar spesifikasi K06.
