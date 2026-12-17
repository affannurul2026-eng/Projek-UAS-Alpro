# Metode M2 — Antrean (K06 Prioritas Layanan Kesehatan)

## Tujuan
Menghitung skor modul **M2 (Antrean)** dari 3 indikator sesuai spesifikasi K06. Hasil M2 dipakai pada skor akhir: `S = 0.50*M1 + 0.50*M2`.

## Indikator, Bobot, Satuan, Arah, Rubrik
Total bobot M2 = **100%**.

| Indikator | Field sumber | Bobot | Satuan | Arah | Rumus/rubrik |
|---|---|---:|---|---|---|
| Lama antrean | `waiting_minutes` | 40% | menit | URGENCY | `100*(x-min)/(max-min)`; jika `max==min` => 50 |
| Kebutuhan layanan | `service_need_level` | 40% | level 0–4 | URGENCY | 0=0,1=25,2=50,3=75,4=100 |
| Ketersediaan sumber daya | `resource_available_units` | 20% | unit tersedia | COST | `100*(max-x)/(max-min)`; jika `max==min` => 50 (lebih rendah = lebih tinggi) |

## Turunan / Definisi Perhitungan
- `waiting_minutes` dipakai langsung (satuan menit, >=0). Tidak ada turunan jam/hari.
- `service_need_level` dipakai langsung sebagai level ordinal 0-4.
- `resource_available_units` dipakai langsung (unit tersedia, >=0). Arah COST: ketersediaan lebih rendah menghasilkan skor keterbatasan lebih tinggi.

## Rumus Agregasi
- `M2 = 0.40*skor_lama_antrean + 0.40*skor_kebutuhan_layanan + 0.20*skor_ketersediaan_sumber_daya`
- Ekuivalen: `M2 = Σ((bobot/100) * skor_indikator)`.

## Aturan Validasi / Konversi
- `waiting_minutes` kosong/tidak diketahui -> `DATA_INCOMPLETE`; negatif -> `INVALID`.
- `service_need_level` kosong -> `DATA_INCOMPLETE`; di luar 0-4 -> `INVALID`.
- `resource_available_units` kosong -> `DATA_INCOMPLETE`; negatif -> `INVALID`.
- Normalisasi min-maks dilakukan antar record `VALID` dalam dataset/skenario yang sama.
- Jika `max==min` pada indikator min-maks: skor = 50 (dicatat/berlaku konsisten).
- Jangan hitung skor bila indikator wajib kosong/tidak valid; record non-VALID tidak masuk ranking.
- Presisi internal disimpan (double); tampilan 2 desimal; indikator tidak dibulatkan sebelum agregasi.

## Contoh Perhitungan Manual
Data contoh (dataset VALID):
- `waiting_minutes = 60`, dengan `min=0`, `max=120`
- `service_need_level = 3`
- `resource_available_units = 5`, dengan `min=0`, `max=20`

Konversi indikator:
- Lama antrean (URGENCY/BENEFIT): `100*(60-0)/(120-0) = 50.00`
- Kebutuhan layanan (ordinal): level 3 = `75.00`
- Ketersediaan sumber daya (COST): `100*(20-5)/(20-0) = 75.00`

Agregasi:
- `M2 = 0.40*50.00 + 0.40*75.00 + 0.20*75.00`
- `M2 = 20.00 + 30.00 + 15.00 = 65.00`

Contoh batas:
- Maksimum: waiting=max, need=4, resource=min => `0.40*100 + 0.40*100 + 0.20*100 = 100.00`
- Minimum: waiting=min, need=0, resource=max => `0.40*0 + 0.40*0 + 0.20*0 = 0.00`
- `max==min`: skor indikator min-maks = `50.00`

## Implementasi (C++)
- `src/scoring.h` / `src/scoring.cpp`
  - `skorLamaAntrean(waiting,isKnown,min,max)` (URGENCY/BENEFIT min-max)
  - `skorKebutuhanLayanan(level,isKnown)` (ordinal 0-4)
  - `skorKetersediaanSumberDaya(units,isKnown,min,max)` (COST min-max)
  - `hitungM2(candidate,minWait,maxWait,minRes,maxRes,cfg)`

## Bukti Uji
- `tools/test_m2.cpp`: min/max/middle, `max==min` = 50, kosong DATA_INCOMPLETE, negatif/di luar rentang INVALID, contoh manual M2=65.00, min/max ekstrem, batas campuran, total bobot 100%.
- Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_m2.cpp src/scoring.cpp src/linked_list.cpp -o tools/test_m2 && ./tools/test_m2`
- Hasil: **PASS (21/21)**.
- Regresi: `test_m1` PASS (19/19), `test_stage05` PASS (14/14).

## Asumsi & Keterbatasan
- Data fiktif/simulasi edukasi; bukan triase klinis/keputusan medis.
- "Lama antrean lebih lama = prioritas lebih tinggi" dimodelkan sebagai URGENCY/BENEFIT.
- "Ketersediaan lebih rendah = keterbatasan lebih tinggi" dimodelkan sebagai COST.
- M2 dihitung hanya untuk record `VALID` pada dataset/skenario yang sama.
