# Checklist Penerimaan Akhir — K06

Status: PASS/FAIL/NOT RUN berdasarkan bukti aktual (2026-12-15).

| Kriteria | Status | Bukti |
|---|---|---|
| Satu-satunya AI: Big Pickle via OpenCode (tidak ada switch/fallback) | PASS (proses) | Dikerjakan via sesi Big Pickle; tidak ada konfigurasi provider lain |
| C++17 + g++ + standard library, console modular | PASS | `src/*.cpp/h`, build `app_k06` PASS |
| Tepat 30 record sintetis, fiktif, seed 42 | PASS | `data/dataset_synthetic.csv`, `docs/data_dictionary.md`, validator tahap 11 |
| 6 materi RPS terintegrasi (sort/search manual, pointer, linked list, stack, call stack) | PASS | `docs/rps_mapping.md`, kode `src/*`, test 04/05/08/09 |
| Tidak pakai `std::sort/find/list/stack` | PASS (audit kode) | implementasi manual di `src/ranking.cpp`, `src/linked_list.cpp`, `src/stack.cpp` |
| Validasi `VALID/DATA_INCOMPLETE/INVALID`; hanya VALID dihitung/ranking | PASS | `src/csv_loader.cpp`, test 04/09/10, demo web |
| Formula S=0.50*M1+0.50*M2; normalisasi min-max; max==min=>50; 2 desimal | PASS | `src/scoring.cpp`, `docs/data_dictionary.md`, test M1/M2/05 |
| CRUD + search + sort + stack undo + save/load | PASS | `src/app.cpp`, test 08/09/10, smoke |
| Test/build dijalankan & dicatat jujur | PASS | `PROGRESS.md`, ringkasan: 04/05/M1/M2/08/09/10 semua PASS (168 asersi total) |
| Validasi data + sensitivitas | PASS | `tools/validate_stage11.cpp`, `docs/validation_report.md` |
| Demo web statis ada + parity diuji | PASS (parity) | `web/`, `docs/` copy, `TEST_PARITY.md` 7/7 PASS |
| URL GitHub Pages aktif & diuji tanpa login | NOT RUN / DEPLOY_BLOCKED | `WEB_DEMO_URL.txt` (butuh persetujuan publikasi + aktivasi Pages) |
| Audit secret/data pribadi | PASS | `docs/audit_final.md` (grep pola kosong; data fiktif) |
| Commit/push/publish | NOT RUN (menunggu persetujuan) | tidak dilakukan; perlu persetujuan eksplisit |
| Tidak ada biaya/billing | PASS | tidak ada layanan berbayar; tidak ada aksi billing |

## Item Gagal/Belum
- Deploy/verifikasi GitHub Pages (URL aktif tanpa login): **DEPLOY_BLOCKED** sampai persetujuan eksplisit & aktivasi Pages oleh pemilik repo.
- Commit/push: menunggu persetujuan eksplisit pengguna.

Tidak mengklaim selesai penuh karena item deploy/publikasi belum diverifikasi.
