# Catatan Stack, Riwayat, dan File Handling (Tahap 09)

## 1. Stack Manual (LIFO) — Data Aplikasi
- Implementasi: `src/stack.h`, `src/stack.cpp`
- Struktur: `ActionStack` dengan array dinamis manual (`ActionRecord* items`), `top`, `capacity` (fixed capacity).
- Operasi:
  - `initStack(capacity)` — alokasi array, `top = -1`. O(1)
  - `isEmpty` — `top < 0`. O(1)
  - `isFull` — `top >= capacity-1`. O(1)
  - `push` — tolak jika penuh (overflow check), lalu `top++`, simpan record. O(1)
  - `pop` — tolak jika kosong, ambil `items[top]`, lalu `top--`. O(1)
  - `peek` — baca `items[top]` tanpa menghapus. O(1)
  - `clearStack` — `delete[] items`, reset pointer/top/capacity.

## 2. Penggunaan untuk Riwayat / Undo (LIFO nyata)
- Aksi mutasi yang dipush: `ADD`, `UPDATE`, `DELETE` (snapshot `before`/`after`).
- Undo (`doRiwayat`): menampilkan riwayat dari top ke bottom (LIFO), lalu `pop` 1 aksi terakhir.
  - Undo ADD => hapus record yang baru ditambah.
  - Undo DELETE => insert kembali record `before`.
  - Undo UPDATE => restore record `before`.
- Jika stack penuh, aksi mutasi tetap dilakukan pada data, tetapi tidak disimpan ke riwayat (pesan ditampilkan).

## 3. File Handling CSV
- Implementasi: `src/csv_loader.h`, `src/csv_loader.cpp`, dipakai oleh `src/app.cpp`.
- Format: CSV header tetap, pemisah koma, escaping field (`csvEscape`) untuk koma/kutip/newline; parser mendukung quoted field.
- Save: `saveListToCsv(path, list)` menulis header + seluruh node linked list secara traversal.
- Load: `loadCsvToList(path, list)` bersifat **transactional**:
  1. Buka file; jika gagal => error.
  2. Parse/validasi ke `LinkedList temp` (bukan data aktif).
  3. Cek header/kolom/tipe/rentang/ID duplikat.
  4. Jika ada error (file kosong, rusak, field kurang, ID duplikat, parse gagal) => `clearList(temp)`, return error, **data aktif tidak diubah**.
  5. Jika semua valid => `clearList(list)` lalu commit `temp` ke `list`.
- Error yang ditangani: file tidak ditemukan/gagal buka, file kosong/tanpa data, field kurang, format numerik salah, ID duplikat, status/rentang tidak valid, kegagalan tulis/flush.

## 4. Perbedaan Stack Data Aplikasi vs Call Stack Runtime
- **Stack data aplikasi (manual)**: struktur data yang kita buat di kode (`ActionStack`) untuk menyimpan riwayat aksi undo. Kita kontrol isi, kapasitas, push/pop/peek, dan kapan dipakai. Hidup sebagai data program.
- **Call Stack runtime (mesin/OS/runtime)**: stack internal yang dikelola compiler/runtime saat fungsi dipanggil/return (stack frame: parameter, lokal, alamat return). Kita tidak mengelola memorinya manual; kita hanya menunjukkan jejaknya lewat pemanggilan fungsi bertingkat dan trace `[CALL]/[RET]` pada modul scoring/ranking.
- Keduanya LIFO, tetapi tujuan dan pengelolanya berbeda: stack aplikasi untuk fitur undo/riwayat; call stack runtime untuk mekanisme eksekusi fungsi.

## 5. Bukti Uji
- `tools/test_stage09.cpp`: PASS (30/30)
  - Stack: init, push, overflow ditolak, peek, pop LIFO, pop/peek saat kosong.
  - File: round-trip save/load 30 record identik (bandingkan field), file tidak ditemukan/kosong/rusak/field kurang/ID duplikat ditolak dan data aktif tidak berubah (transactional), escaping koma/kutip round-trip.
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src ...` PASS.
