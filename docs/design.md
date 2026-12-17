# DESIGN — K06 Prioritas Layanan Kesehatan

## 1. Acuan
- Sumber: `PROJECT_SPEC.md`, `00_README.md`, `01_analisis_spesifikasi.md` (K06).
- Formula akhir: `S = 0.50*M1 + 0.50*M2`.
- Data: tepat 30 record sintetis fiktif, seed default 42, reproducible.
- Batas: simulasi edukasi; bukan triase klinis/diagnosis/rekomendasi medis/keputusan layanan nyata. Tidak ada data pasien nyata.

## 2. IPO Keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Pilihan menu; seed (default 42); perintah generate/load; data kasus (id, nama fiktif, urgency_level, severity_level, vulnerability_level, waiting_minutes, service_need_level, resource_available_units); kata kunci pencarian (ID/nama); aksi CRUD; perintah undo; path/nama file. |
| **Process** | 1) Inisialisasi linked list kosong + stack kosong. 2) Generate 30 data fiktif (seed 42) atau muat dari file. 3) Validasi tiap record -> set status `VALID`/`DATA_INCOMPLETE`/`INVALID`. 4) Untuk dataset, hitung min/max indikator numerik (waiting_minutes, resource_available_units) di antara record VALID. 5) Hitung skor indikator (0-100), M1, M2, S untuk record VALID saja. 6) Selection Sort descending S untuk ranking. 7) Linear Search untuk cari ID/nama. 8) CRUD via pointer pada linked list; sebelum mutasi push aksi ke stack; undo = pop+restore. 9) Simpan/muat/ekspor laporan. |
| **Output** | Tabel 30 record + status; skor M1/M2/S (tampil 2 desimal); ranking prioritas (VALID saja); hasil pencarian; pesan validasi/error; laporan file; bukti jejak call stack. |

## 3. IPO Per Modul

### 3.1 Modul M1 — Urgensi
| Komponen | Isi |
|---|---|
| **Input** | `urgency_level` (0-4), `severity_level` (0-4), `vulnerability_level` (0-4) dari record VALID. |
| **Process** | Konversi ordinal URGENCY level 0-4 -> 0,25,50,75,100. Hitung `M1 = 0.50*skor_urgency + 0.30*skor_severity + 0.20*skor_vulnerability`. Simpan presisi internal. |
| **Output** | Skor indikator M1 dan nilai `M1` (0-100). |

### 3.2 Modul M2 — Antrean
| Komponen | Isi |
|---|---|
| **Input** | `waiting_minutes` (>=0), `service_need_level` (0-4), `resource_available_units` (>=0) dari record VALID; min/max waiting_minutes dan resource_available_units antar record VALID dalam dataset yang sama. |
| **Process** | `waiting_minutes` (URGENCY/BENEFIT): `score = 100*(x-min)/(max-min)`, jika max==min -> 50. `service_need_level` ordinal URGENCY: 0,25,50,75,100. `resource_available_units` (COST): `score = 100*(max-x)/(max-min)`, jika max==min -> 50. Hitung `M2 = 0.40*skor_wait + 0.40*skor_need + 0.20*skor_resource`. |
| **Output** | Skor indikator M2 dan nilai `M2` (0-100). |

### 3.3 Skor Akhir
- `S = 0.50*M1 + 0.50*M2` (hanya untuk record VALID; M1/M2 valid).
- Tampilkan S dengan 2 desimal; jangan bulatkan indikator sebelum agregasi.

## 4. Struktur Data

### 4.1 `Candidate` (record kasus)
```cpp
struct Candidate {
    std::string id;              // unik, mis. "K06-001"
    std::string nama_fiktif;     // nama fiktif, bukan data nyata
    int urgency_level;           // 0-4
    int severity_level;          // 0-4
    int vulnerability_level;     // 0-4
    double waiting_minutes;      // >= 0
    int service_need_level;      // 0-4
    double resource_available_units; // >= 0
    std::string status;          // "VALID" | "DATA_INCOMPLETE" | "INVALID"
    std::string alasan_status;   // alasan jika bukan VALID
    double m1;                   // skor modul M1
    double m2;                   // skor modul M2
    double s;                    // skor akhir
};
```

### 4.2 `Node` (linked list manual)
```cpp
struct Node {
    Candidate data;
    Node* next;
};
```

### 4.3 Stack LIFO manual (undo)
```cpp
enum ActionType { ACT_ADD, ACT_UPDATE, ACT_DELETE };
struct Action {
    ActionType type;
    Candidate before; // snapshot sebelum perubahan (untuk UPDATE/DELETE)
    Candidate after;  // snapshot sesudah perubahan (untuk ADD/UPDATE)
};
struct ActionStack {
    Action items[MAX_ACTION]; // array manual (kapasitas tetap) atau node-based
    int top;                  // -1 jika kosong
};
```
Operasi: `initStack`, `isEmpty` (top==-1), `isFull`, `push`, `pop`, `peek` (top element). Semua O(1).

### 4.4 Penggunaan pointer dan linked list
- `Node* head` menyimpan alamat node pertama; `head == nullptr` berarti list kosong.
- Traversal: `Node* cur = head; while (cur != nullptr) { ... cur = cur->next; }`.
- Insert/tambah: alokasi `new Node`, set `next`, sambung pointer (`tail->next = newNode` atau sisip).
- Hapus: cari node target dengan pointer `prev` dan `cur`; `prev->next = cur->next; delete cur;`.
- Update/cari: kembalikan `Node*` ke node yang cocok agar pemanggil bisa mengubah `cur->data`.
- Selection Sort menukar isi `Candidate` (data) antar node (atau menukar pointer data) dengan bantuan pointer; tidak memakai `std::list`/`std::sort`.
- Fungsi menerima `Node*`/`Node*&`/pointer ke data untuk menunjukkan penggunaan pointer eksplisit.

## 5. Menu Aplikasi (rencana)
```text
=== K06 - Prioritas Layanan Kesehatan (Simulasi) ===
1. Generate 30 data sintetis (seed 42)
2. Tampilkan semua data
3. Hitung skor & ranking
4. Cari data (ID/Nama)
5. Tambah data
6. Ubah data
7. Hapus data
8. Undo aksi terakhir
9. Simpan data ke file
10. Muat data dari file
11. Ekspor laporan ranking
0. Keluar
Pilih:
```

## 6. Validasi dan Error Handling

### 6.1 Validasi record
- `id` kosong atau `nama_fiktif` kosong -> `DATA_INCOMPLETE`.
- Field level (`urgency_level`, `severity_level`, `vulnerability_level`, `service_need_level`) kosong/tidak diketahui -> `DATA_INCOMPLETE`; bukan integer 0-4 -> `INVALID`.
- `waiting_minutes` kosong -> `DATA_INCOMPLETE`; < 0 atau non-numerik -> `INVALID`.
- `resource_available_units` kosong -> `DATA_INCOMPLETE`; < 0 atau non-numerik -> `INVALID`.
- Record dengan status bukan `VALID` tetap disimpan/ditampilkan, tetapi **tidak dihitung** dan **tidak masuk ranking**.

### 6.2 Error handling
- Input menu non-numerik/out of range: tampilkan pesan, minta input ulang (jangan crash).
- File gagal dibuka: tampilkan pesan error, kembali ke menu.
- List kosong saat sort/search/undo: tampilkan pesan informatif.
- Stack kosong saat undo: "Tidak ada aksi untuk di-undo".
- Stack penuh saat push: tolak aksi mutasi dengan pesan (atau kebijakan jelas), jangan corrupt state.
- Division by zero normalisasi: jika `max==min` gunakan skor 50 dan catat.
- Duplikasi ID saat tambah: tolak dengan pesan.

## 7. Aturan Ranking
- Hanya record `VALID` yang dihitung M1, M2, S dan masuk ranking.
- Urutan: `S` descending. Tie-breaker deterministik: `S` desc, `M1` desc, `M2` desc, `id` asc.
- Sorting manual: Selection Sort (tanpa `std::sort`).
- Presisi internal penuh (double); tampilan 2 desimal.

## 8. Pseudocode

### 8.1 Alur utama
```text
FUNCTION main()
    head <- NULL; initStack(undo)
    LOOP
        tampilkanMenu(); pilih <- bacaInput()
        IF pilih==1 THEN head <- generateData(seed=42); clearStack(undo)
        ELSE IF pilih==2 THEN tampilkanList(head)
        ELSE IF pilih==3 THEN hitungDanRanking(head)      // call stack terlihat
        ELSE IF pilih==4 THEN menuCari(head)
        ELSE IF pilih==5 THEN tambahData(head, undo)
        ELSE IF pilih==6 THEN ubahData(head, undo)
        ELSE IF pilih==7 THEN hapusData(head, undo)
        ELSE IF pilih==8 THEN undoAksi(head, undo)
        ELSE IF pilih==9 THEN simpanFile(head)
        ELSE IF pilih==10 THEN head <- muatFile(); clearStack(undo)
        ELSE IF pilih==11 THEN eksporLaporan(head)
        ELSE IF pilih==0 THEN keluar
        ELSE tampilkan "Pilihan tidak valid"
    END LOOP
END FUNCTION
```

### 8.2 Validasi record
```text
FUNCTION validasi(rec) -> (status, alasan)
    IF rec.id kosong OR rec.nama_fiktif kosong THEN RETURN (DATA_INCOMPLETE, "id/nama kosong")
    FOR tiap field level IN [urgency,severity,vulnerability,service_need]
        IF field kosong THEN RETURN (DATA_INCOMPLETE, "level kosong")
        IF field < 0 OR field > 4 THEN RETURN (INVALID, "level di luar 0-4")
    END FOR
    IF waiting_minutes kosong THEN RETURN (DATA_INCOMPLETE, "waiting kosong")
    IF waiting_minutes < 0 THEN RETURN (INVALID, "waiting < 0")
    IF resource_available_units kosong THEN RETURN (DATA_INCOMPLETE, "resource kosong")
    IF resource_available_units < 0 THEN RETURN (INVALID, "resource < 0")
    RETURN (VALID, "")
END FUNCTION
```

### 8.3 Hitung skor (call stack bertingkat)
```text
FUNCTION hitungDanRanking(head)
    // call stack: hitungDanRanking -> hitungSemuaSkor -> hitungSkorRecord -> hitungM1/hitungM2 -> skorOrdinal/skorMinMax
    hitungSemuaSkor(head)
    selectionSortRanking(head)  // hanya urutkan view record VALID
    tampilkanRanking(head)
END FUNCTION

FUNCTION hitungSemuaSkor(head)
    (minW,maxW,minR,maxR) <- cariMinMaxValid(head)
    cur <- head
    WHILE cur != NULL
        IF cur.data.status == "VALID" THEN
            cur.data <- hitungSkorRecord(cur.data, minW,maxW,minR,maxR)
        END IF
        cur <- cur.next
    END WHILE
END FUNCTION

FUNCTION hitungSkorRecord(rec, minW,maxW,minR,maxR) -> rec
    rec.m1 <- hitungM1(rec)
    rec.m2 <- hitungM2(rec, minW,maxW,minR,maxR)
    rec.s  <- 0.50*rec.m1 + 0.50*rec.m2
    RETURN rec
END FUNCTION

FUNCTION hitungM1(rec) -> double
    u  <- skorOrdinalUrgency(rec.urgency_level)      // 0->0,...,4->100
    sv <- skorOrdinalUrgency(rec.severity_level)
    v  <- skorOrdinalUrgency(rec.vulnerability_level)
    RETURN 0.50*u + 0.30*sv + 0.20*v
END FUNCTION

FUNCTION hitungM2(rec, minW,maxW,minR,maxR) -> double
    w  <- skorMinMaxBenefit(rec.waiting_minutes, minW, maxW)   // URGENCY
    n  <- skorOrdinalUrgency(rec.service_need_level)
    r  <- skorMinMaxCost(rec.resource_available_units, minR, maxR)
    RETURN 0.40*w + 0.40*n + 0.20*r
END FUNCTION

FUNCTION skorOrdinalUrgency(level) -> double
    RETURN level * 25.0
END FUNCTION

FUNCTION skorMinMaxBenefit(x, min, max) -> double
    IF max == min THEN RETURN 50.0
    RETURN 100.0 * (x - min) / (max - min)
END FUNCTION

FUNCTION skorMinMaxCost(x, min, max) -> double
    IF max == min THEN RETURN 50.0
    RETURN 100.0 * (max - x) / (max - min)
END FUNCTION
```

### 8.4 Selection Sort (ranking desc)
```text
FUNCTION selectionSortRanking(arrValid, n) // arrValid = array pointer/index ke record VALID
    FOR i <- 0 TO n-2
        best <- i
        FOR j <- i+1 TO n-1
            IF lebihPrioritas(arrValid[j], arrValid[best]) THEN best <- j
        END FOR
        IF best != i THEN swap(arrValid[i], arrValid[best])
    END FOR
END FUNCTION

FUNCTION lebihPrioritas(a, b) -> bool
    IF a.s != b.s THEN RETURN a.s > b.s
    IF a.m1 != b.m1 THEN RETURN a.m1 > b.m1
    IF a.m2 != b.m2 THEN RETURN a.m2 > b.m2
    RETURN a.id < b.id
END FUNCTION
```

### 8.5 Linear Search
```text
FUNCTION linearSearchById(head, key) -> Node*
    cur <- head
    WHILE cur != NULL
        IF cur.data.id == key THEN RETURN cur
        cur <- cur.next
    END WHILE
    RETURN NULL
END FUNCTION

FUNCTION linearSearchByName(head, key) // tampilkan semua yang cocok
    cur <- head; found <- false
    WHILE cur != NULL
        IF contains(cur.data.nama_fiktif, key) THEN tampilkan(cur.data); found <- true
        cur <- cur.next
    END WHILE
    IF NOT found THEN tampilkan "Tidak ditemukan"
END FUNCTION
```

### 8.6 Stack / Undo
```text
FUNCTION push(stack, action) -> bool
    IF stack.top == MAX_ACTION-1 THEN RETURN false
    stack.top <- stack.top + 1
    stack.items[stack.top] <- action
    RETURN true
END FUNCTION

FUNCTION pop(stack, outAction) -> bool
    IF stack.top == -1 THEN RETURN false
    outAction <- stack.items[stack.top]
    stack.top <- stack.top - 1
    RETURN true
END FUNCTION

FUNCTION undoAksi(headRef, stack)
    IF NOT pop(stack, act) THEN tampilkan "Tidak ada aksi untuk di-undo"; RETURN
    IF act.type == ACT_ADD THEN hapusById(headRef, act.after.id)     // batalkan tambah
    ELSE IF act.type == ACT_DELETE THEN insertBack(headRef, act.before) // batalkan hapus
    ELSE IF act.type == ACT_UPDATE THEN replaceById(headRef, act.before) // kembalikan sebelum
END FUNCTION
```

## 9. Flowchart Mermaid

### 9.1 Alur utama
```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi head=NULL, stack kosong]
    B --> C[Tampilkan menu]
    C --> D{Pilih menu}
    D -->|1 Generate| E[Generate 30 data seed 42]
    D -->|2 Tampil| F[Traversal linked list & tampilkan]
    D -->|3 Hitung+Ranking| G[Hitung skor lalu Selection Sort]
    D -->|4 Cari| H[Linear Search ID/Nama]
    D -->|5-7 CRUD| I[Validasi input & mutasi list + push stack]
    D -->|8 Undo| J[Pop stack & restore]
    D -->|9-11 File/Laporan| K[Simpan/Muat/Ekspor]
    D -->|0 Keluar| Z([Selesai])
    D -->|Lainnya| X[Pesan pilihan tidak valid]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    X --> C
```

### 9.2 Input dan validasi
```mermaid
flowchart TD
    A([Input record]) --> B{ID & nama ada?}
    B -->|Tidak| I[DATA_INCOMPLETE]
    B -->|Ya| C{Semua level 0-4 ada & valid?}
    C -->|Kosong| I
    C -->|Di luar 0-4| J[INVALID]
    C -->|Ya| D{waiting_minutes ada & >=0?}
    D -->|Kosong| I
    D -->|<0 / salah| J
    D -->|Ya| E{resource_available_units ada & >=0?}
    E -->|Kosong| I
    E -->|<0 / salah| J
    E -->|Ya| V[VALID]
    I --> R([Simpan status, jangan ranking])
    J --> R
    V --> S([Lanjut hitung skor])
```

### 9.3 Hitung skor
```mermaid
flowchart TD
    A([Mulai hitung]) --> B[Cari min/max waiting & resource antar record VALID]
    B --> C[Set cur = head]
    C --> D{cur != NULL?}
    D -->|Tidak| Z([Selesai])
    D -->|Ya| E{status VALID?}
    E -->|Tidak| N[cur = cur.next]
    E -->|Ya| F[hitungM1: ordinal urgency/severity/vulnerability]
    F --> G[hitungM2: minmax waiting, ordinal need, minmax cost resource]
    G --> H[S = 0.50*M1 + 0.50*M2]
    H --> N
    N --> D
```

### 9.4 Sorting / ranking
```mermaid
flowchart TD
    A([Mulai ranking]) --> B[Kumpulkan pointer record VALID ke array]
    B --> C{n > 1?}
    C -->|Tidak| G[Tampilkan ranking]
    C -->|Ya| D[i = 0]
    D --> E{ i < n-1 ?}
    E -->|Tidak| G
    E -->|Ya| F[cari index best = argmax prioritas di i..n-1]
    F --> H[swap arr[i], arr[best]]
    H --> I[i = i+1]
    I --> E
    G --> Z([Selesai])
```

### 9.5 Searching
```mermaid
flowchart TD
    A([Mulai cari]) --> B{Mode cari}
    B -->|ID| C[cur=head]
    C --> D{cur != NULL?}
    D -->|Tidak| E[Tidak ditemukan]
    D -->|Ya| F{cur.data.id == key?}
    F -->|Ya| G[Tampilkan record]
    F -->|Tidak| H[cur=cur.next]
    H --> D
    B -->|Nama| I[cur=head, found=false]
    I --> J{cur != NULL?}
    J -->|Tidak| K{found?}
    K -->|Tidak| E
    K -->|Ya| Z([Selesai])
    J -->|Ya| L{nama cocok?}
    L -->|Ya| M[Tampilkan; found=true]
    L -->|Tidak| N[lanjut]
    M --> N[cur=cur.next]
    N --> J
    G --> Z
    E --> Z
```

### 9.6 Penyimpanan (simpan/muat)
```mermaid
flowchart TD
    A([Mulai file op]) --> B{Operasi}
    B -->|Simpan| C[Buka file output]
    C --> D{Berhasil?}
    D -->|Tidak| E[Pesan error file]
    D -->|Ya| F[Traversal list, tulis CSV/teks per record]
    F --> G[Tutup file & pesan sukses]
    B -->|Muat| H[Buka file input]
    H --> I{Berhasil?}
    I -->|Tidak| E
    I -->|Ya| J[Baca baris, parse field]
    J --> K{Baris valid format?}
    K -->|Tidak| L[Set DATA_INCOMPLETE/INVALID sesuai kasus]
    K -->|Ya| M[Validasi nilai & bentuk Node]
    L --> N[Append ke linked list baru]
    M --> N
    N --> O{Masih ada baris?}
    O -->|Ya| J
    O -->|Tidak| P[Ganti head list lama, clear stack]
    P --> G
    E --> Z([Selesai])
    G --> Z
```

## 10. Analisis Kompleksitas

| Operasi | Algoritma/Struktur | Kompleksitas Waktu | Kompleksitas Ruang | Keterangan |
|---|---|---:|---:|---|
| Generate 30 data | loop tetap | O(n) | O(n) | n=30 record |
| Validasi record | cek field per record | O(n) | O(1) tambahan | sekali per record/batch |
| Hitung min/max | traversal list | O(n) | O(1) | satu pass |
| Hitung skor | traversal list + hitung M1/M2 | O(n) | O(1) | satu pass |
| Ranking | **Selection Sort** pada array record VALID | **O(n²)** | O(n) untuk array pointer record VALID | dua loop bersarang; swap O(1) |
| Pencarian ID/Nama | **Linear Search** | **O(n)** | O(1) | cek satu per satu sampai ketemu/akhir |
| Traversal/tampil | linked list traversal | **O(n)** | O(1) | kunjungi tiap node |
| Tambah di akhir | traversal ke tail (tanpa tail ptr) | O(n) | O(1) | O(1) jika simpan tail |
| Hapus/ubah/cari node | linear traversal | O(n) | O(1) | pointer prev/cur |
| Push stack | stack LIFO manual | **O(1)** | O(1) | top++ |
| Pop stack | stack LIFO manual | **O(1)** | O(1) | top-- |
| Peek stack | stack LIFO manual | **O(1)** | O(1) | baca items[top] |
| Simpan/muat file | baca/tulis per record | O(n) | O(1) tambahan | I/O linear |

Catatan: n dibatasi 30 untuk kasus ini, tetapi kompleksitas dinyatakan secara umum.

## 11. Jejak Call Stack (contoh)
Contoh saat menu "Hitung & Ranking":
```text
main()
  -> menuHitungRanking(head)
    -> hitungSemuaSkor(head)
      -> hitungSkorRecord(rec,...)
        -> hitungM1(rec)
          -> skorOrdinalUrgency(level)
        -> hitungM2(rec,...)
          -> skorMinMaxBenefit(x,min,max)
          -> skorOrdinalUrgency(level)
          -> skorMinMaxCost(x,min,max)
    -> selectionSortRanking(arr,n)
      -> lebihPrioritas(a,b)
```
Jejak ini akan ditampilkan/ditunjukkan di implementasi untuk memenuhi aspek Call Stack.

## 12. Batasan Desain
- Tidak ada source code aplikasi pada tahap ini.
- Semua data fiktif; tidak ada data pasien nyata.
- `std::sort`, `std::find`, `std::list`, `std::stack` tidak digunakan untuk menggantikan materi manual.
