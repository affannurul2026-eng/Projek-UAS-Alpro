# Data Dictionary — Dataset Sintetis K06

## Metadata
- File: `data/dataset_synthetic.csv`
- Jumlah record: **30** (tepat)
- Jenis: **sintetis/fiktif** (bukan data pasien nyata)
- Seed default: **42** (`std::mt19937`)
- Reproduksibilitas: seed sama + algoritma generator sama => dataset sama
- Generator: `tools/generate_data.cpp` (C++17, standard library)
- Kolom metadata: `data_origin=SYNTHETIC`, `seed=42`

## Definisi Kolom

| Kolom | Tipe | Satuan/Rentang | Wajib | Keterangan |
|---|---|---|---|---|
| `id` | string | format `K06-001` s.d. `K06-030`, unik | Ya | ID kasus fiktif |
| `nama_fiktif` | string | `PasienFiktif_<Nama>` | Ya | Nama fiktif; bukan identitas nyata |
| `urgency_level` | integer | 0–4 (level) | Ya | Tingkat urgensi simulasi (URGENCY) |
| `severity_level` | integer | 0–4 (level) | Ya | Tingkat keparahan simulasi (URGENCY) |
| `vulnerability_level` | integer | 0–4 (level) | Ya | Faktor kerentanan (URGENCY) |
| `waiting_minutes` | integer | menit, >= 0 | Ya | Lama antrean (URGENCY) |
| `service_need_level` | integer | 0–4 (level) | Ya | Kebutuhan layanan (URGENCY) |
| `resource_available_units` | integer | unit, >= 0 | Ya | Ketersediaan sumber daya (COST) |
| `status` | enum string | `VALID` / `DATA_INCOMPLETE` / `INVALID` | Ya | Status validasi record |
| `note` | string | bebas | Tidak | Penanda kasus uji (edge/tie) |
| `data_origin` | string | `SYNTHETIC` | Ya | Asal data |
| `seed` | integer | 42 | Ya | Seed generator |

## Distribusi dan Hubungan yang Dibangun (simulasi)
- `urgency_level`: distribusi diskrit berbobot ({10,20,30,25,15} untuk level 0-4) — tidak seragam.
- `severity_level`: dikorelasikan dengan `urgency_level` + noise kecil (-1..1), di-clamp ke 0-4.
- `vulnerability_level`: distribusi diskrit semi-independen, dengan sedikit dorongan naik jika severity tinggi.
- `service_need_level`: berbasis rata-rata (urgency+severity) dibulatkan + noise kecil, di-clamp 0-4.
- `waiting_minutes`: meningkat dengan `service_need_level` dan `urgency_level` (basis 10 + need*12 + urgency*5) + noise (-10..15) + variasi ekstra (0..20), minimum 0. (URGENCY: lebih lama = prioritas lebih tinggi)
- `resource_available_units`: cenderung berlawanan dengan kebutuhan/urgensi (basis 12 - need*2 - urgency/2) + noise (-2..2), minimum 0. (COST: lebih rendah = skor keterbatasan lebih tinggi)

Hubungan ini bersifat skenario simulasi yang masuk akal untuk pengujian algoritma; **bukan kausalitas empiris**.

## Kasus Uji yang Disisipkan (tetap VALID, dalam 30 record)
- `K06-001` (`edge_min`): semua level 0, waiting 0, resource 15 (batas bawah).
- `K06-002` (`edge_max`): semua level 4, waiting 180, resource 0 (batas atas/bawah resource).
- `K06-003` (`edge_mix`): urgensi tinggi tetapi resource tinggi & waiting rendah.
- `K06-011` & `K06-012` (`tie_case`): nilai indikator identik untuk menguji tie-break ranking.

## Validasi & Aturan Status
- `VALID`: semua field wajib ada dan dalam rentang.
- `DATA_INCOMPLETE`: field wajib kosong/tidak diketahui (bukan 0).
- `INVALID`: di luar rentang/tipe salah.
- Hanya `VALID` yang dihitung/diranking.
- Dataset utama 30 record ini berstatus `VALID` semua. Record incomplete/invalid (jika dibutuhkan) akan dipisahkan sebagai test fixture pada tahap pengujian, bukan disamarkan sebagai nol.

## Asumsi & Keterbatasan
- Data sepenuhnya fiktif untuk simulasi UAS; bukan data pasien/klinis nyata.
- Bobot/rubrik/formula adalah rancangan simulasi, bukan standar medis.
- Normalisasi min-maks dilakukan antar 30 record dalam dataset/skenario yang sama; jika `max==min` skor 50.
- Nilai dibatasi agar tidak negatif dan level tetap 0-4.
