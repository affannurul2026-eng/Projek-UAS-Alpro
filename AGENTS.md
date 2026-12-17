# AGENTS.md — Aturan Kerja OpenCode (K06)

## Identitas proyek
- Repo: `Projek-UAS-Alpro` (K06 — Prioritas Layanan Kesehatan, simulasi fiktif).
- Implementasi utama: **C++17 console** (`g++`, standard library). Demo web statis hanya parity UI.

## Aturan wajib (non-negotiable)
1. **Satu-satunya AI:** Big Pickle via OpenCode. DILARANG provider/model lain, fallback, auto-switch.
2. **FULL STOP** jika Big Pickle limit/rate-limit/tidak tersedia/minta bayar/API key berbayar/akses gratis tidak pasti: hentikan, jangan retry berulang, jangan ganti model, jangan aktifkan billing/kartu. Catat di `PROGRESS.md` lalu laporkan.
3. **Gratis saja:** Codespaces/GitHub Pages hanya kuota gratis. Jika ada indikasi biaya/kuota habis: FULL STOP.
4. **Data:** tepat 30 record, sintetis/fiktif, seed default 42. Tidak ada data pasien/identitas nyata. Tidak ada secret/token/password di repo.
5. **Algoritma manual:** jangan pakai `std::sort` (ganti sorting manual), `std::find` (ganti searching manual), `std::list` (ganti linked list), `std::stack` (ganti stack). 6 materi RPS harus terintegrasi bermakna.
6. **Validasi data:** status `VALID`, `DATA_INCOMPLETE`, `INVALID`. Hanya `VALID` dihitung/diranking. Kosong/tidak diketahui = `DATA_INCOMPLETE` (bukan 0). Di luar rentang = `INVALID`.
7. **Perhitungan:** simpan presisi internal; tampilkan skor 2 desimal; jangan bulatkan indikator sebelum agregasi. Normalisasi min-maks antar 30 record dalam dataset/skenario yang sama. Jika `max==min` skor 50 (catat).
8. **Kejujuran bukti:** jangan klaim build/test/pass jika belum dijalankan. Catat `PASS`/`FAIL`/`NOT RUN` dengan bukti.
9. **Git/publikasi:** jangan commit/push/publish Pages tanpa persetujuan eksplisit pengguna & tanpa cek secret/data pribadi. Jangan ubah visibility repo tanpa izin. Jika publikasi diblokir: catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`.
10. **Bahasa utama C++17**; jangan pakai Python sebagai implementasi/generator/validator utama.

## Cara kerja per tahap
- Kerjakan **satu tahap/prompt saja** sesuai instruksi user; jangan lanjut tahap berikutnya tanpa diminta.
- Baca file relevan sebelum mengubah. Jangan timpa pekerjaan yang sudah ada tanpa memeriksa.
- Ubah hanya file yang diperlukan. Jangan cetak dataset/source besar ke chat.
- Setelah tahap: perbarui `PROGRESS.md` (status, file diubah, perintah, hasil PASS/FAIL/NOT RUN, kendala), lalu laporkan ringkas + bukti.
- Jika butuh keputusan berisiko/berbiaya/publikasi: minta konfirmasi user dan berhenti menunggu.

## Struktur yang diharapkan (bertahap)
- Dokumen: `PROJECT_SPEC.md`, `DESIGN.md` (nanti), `PROGRESS.md`, `TEST_PARITY.md` (nanti), dll sesuai prompt.
- Kode C++17: `src/` (modular) + build via `g++`.
- Web demo: `web/` (+ `docs/` untuk Pages bila disetujui).
- Data/laporan: `data/` / `output/` (fiktif).

## Gaya perubahan
- Minimal, fokus pada tahap aktif. Pertahankan konvensi yang sudah ada.
- Jangan tambah komentar berlebihan/kode mati. Jangan buat file dokumentasi ekstra di luar yang diminta tahap.
