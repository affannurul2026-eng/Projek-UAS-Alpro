# Audit Final — Tahap 12 (K06)

Tanggal: 2026-12-15

## 1. Audit Secret / Kredensial
- Perintah: grep pola `ghp_`, `github_pat_`, `AKIA...`, private key, `api_key/password/secret/token = "..."`
- Hasil: **tidak ditemukan** (output kosong).
- Catatan: tidak ada token/password/API key disimpan di repo. Jangan commit `.env`/credential.

## 2. Audit Data Pribadi
- Dataset `data/dataset_synthetic.csv`: 30 record, nama fiktif (`*Fiktif`), `data_origin=SYNTHETIC`, `seed=42`.
- Tidak ada data pasien/mahasiswa/warga nyata.

## 3. Audit Full Online / Free Tier
- Digunakan: C++17 `g++` standard library, Python/Node hanya alat bantu lokal verifikasi (tidak dependency berbayar, tidak layanan eksternal).
- Tidak ada layanan berbayar, DB berbayar, hosting pihak ketiga, domain berbayar, API berbayar.
- GitHub Pages hanya rencana kuota gratis; belum diaktifkan/dideploy (lihat DEPLOY_BLOCKED).

## 4. Audit Publikasi / Git / Pages
- `git remote -v`: origin `https://github.com/affannurul2026-eng/Projek-UAS-Alpro` (fetch/push).
- `git status`: banyak file proyek belum di-commit (workspace lokal).
- Persetujuan eksplisit publikasi/public+Pages dari pengguna: **BELUM ADA**.
- Tindakan commit/push/publish/ubah visibility: **TIDAK DILAKUKAN**.
- Status: `AUTH_BLOCKED`? tidak dicek gh auth karena tidak diperlukan tanpa izin; publikasi `PUBLISH_BLOCKED` / deploy `DEPLOY_BLOCKED`.

## 5. Status Build/Test (aktual)
- Build `app_k06`: PASS.
- `test_stage04` 42/0 PASS; `test_stage05` 14/0 PASS; `test_m1` 19/0 PASS; `test_m2` 21/0 PASS; `test_stage08` 15/0 PASS; `test_stage09` 30/0 PASS; `test_stage10` 27/0 PASS.
- `validate_stage11`: PASS (`VALIDATION: PASS`).
- Parity C++ vs Web JS (`TEST_PARITY.md`): 7/7 PASS.
- Deploy GitHub Pages aktif + uji tanpa login: **NOT RUN / DEPLOY_BLOCKED**.

## 6. Risiko / Bloker
- URL demo web belum ada karena butuh persetujuan eksplisit publikasi dan aktivasi Pages oleh pemilik repo.
- Jika kuota gratis Codespaces/GitHub habis atau ada permintaan billing: FULL STOP.
