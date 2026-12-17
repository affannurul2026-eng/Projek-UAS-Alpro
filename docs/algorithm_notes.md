# Catatan Algoritma — Tahap 05 (K06)

## 1. Selection Sort Manual (Ranking)
- File: `src/ranking.cpp` (`selectionSortRanking`, `lebihPrioritas`)
- Kriteria urut (tie-break sesuai prompt 05): `S` menurun; jika sama `M1` menurun; jika masih sama `ID` menaik.
- Hanya record `VALID` yang dikumpulkan ke array ranking (record incomplete/invalid tidak diranking).
- "Tukar seluruh record": saat swap, objek `RankingItem` (berisi seluruh `Candidate`) ditukar utuh.

Pseudocode:
```text
PROCEDURE selectionSortRanking(arr, n)
  FOR i <- 0 TO n-2
    best <- i
    FOR j <- i+1 TO n-1
      IF lebihPrioritas(arr[j], arr[best]) THEN best <- j
    END FOR
    IF best != i THEN swap(arr[i], arr[best])   // tukar seluruh record
  END FOR
END PROCEDURE

FUNCTION lebihPrioritas(a,b)
  IF a.S != b.S RETURN a.S > b.S
  IF a.M1 != b.M1 RETURN a.M1 > b.M1
  RETURN a.id < b.id
END FUNCTION
```

Trace singkat (contoh konsep, n=4, skor S): [10,30,20,30(tie)]
- i=0: best=1 (30) -> swap index 0<->1 => [30,10,20,30]
- i=1: best=3 (30, tie S sama, M1/id dipakai) -> swap 1<->3 => [30,30,20,10]
- i=2: best=2 => no swap => final [30,30,20,10]

Kompleksitas: waktu O(n^2) (dua loop bersarang), swap O(1) per iterasi luar; ruang tambahan O(1) (in-place pada array).

## 2. Linear Search Manual
- File: `src/ranking.cpp` (`linearSearchById`, `linearSearchByName`)
- ID: bandingkan satu per satu dari head sampai ketemu/`nullptr`.
- Nama (atribut domain): pencocokan substring case-insensitive manual (tanpa `std::find`), mengembalikan semua hasil.

Pseudocode:
```text
FUNCTION linearSearchById(head, key) -> Node*
  cur <- head
  WHILE cur != NULL
    IF cur.data.id == key THEN RETURN cur
    cur <- cur.next
  END WHILE
  RETURN NULL
END FUNCTION
```

Trace singkat (cari K06-003 pada list K06-001,K06-002,K06-003):
- cek K06-001 != K06-003
- cek K06-002 != K06-003
- cek K06-003 == K06-003 -> FOUND

Kompleksitas: waktu O(n), ruang O(1) (ID) / O(k) untuk daftar hasil nama.

## 3. Call Stack Runtime (fungsi bertingkat nyata)
- File: `src/ranking.cpp` (`showRanking` -> `buildRanking`), `src/scoring.cpp` (`hitungSemuaSkor` -> `hitungM1/hitungM2/hitungS` -> `skorOrdinalUrgency/skorMinMaxBenefit/skorMinMaxCost`).
- Bukti call stack: fungsi saling memanggil secara nyata; `ScoreConfig.trace` mencetak marker `[CALL]/[RET]` saat masuk/keluar fungsi (instrumentasi runtime). **Bukan** struct `CallStack` palsu pengganti call stack mesin.
- Rantai utama: `showRanking() -> buildRanking() -> hitungSemuaSkor() -> hitungSkorRecord() -> hitungM1()/hitungM2()/hitungS() -> fungsi skor indikator`.

Contoh trace aktual (dari `tools/test_stage05`, 3 record VALID, min==max => skor 50):
```text
[CALL] -> showRanking
  [CALL] -> buildRanking
    [CALL] -> hitungSemuaSkor
      [CALL] -> hitungSkorRecord(K06-001)
        [CALL] -> hitungM1
          [CALL] -> skorOrdinalUrgency(urgency)
          [RET ] <- skorOrdinalUrgency(urgency)
          ...
        [RET ] <- hitungM1
        [CALL] -> hitungM2
          [CALL] -> skorMinMaxBenefit(waiting)
          ...
          [CALL] -> skorMinMaxCost(resource)
          ...
        [RET ] <- hitungM2
        [CALL] -> hitungS
        [RET ] <- hitungS
      [RET ] <- hitungSkorRecord(K06-001)
      ... (K06-002, K06-003)
    [RET ] <- hitungSemuaSkor
    [CALL] -> selectionSortRanking
    [RET ] <- selectionSortRanking
  [RET ] <- buildRanking
  [CALL] -> displayRanking
  [RET ] <- displayRanking
[RET ] <- showRanking
```

## 4. Kompleksitas (ringkas)
| Operasi | Waktu | Ruang |
|---|---:|---:|
| Selection Sort | O(n^2) | O(1) tambahan |
| Linear Search (ID/nama) | O(n) | O(1) / O(k) hasil |
| Hitung skor semua record | O(n) | O(1) |
| Traversal linked list | O(n) | O(1) |

## 5. Bukti lokasi kode
- `src/ranking.h` / `src/ranking.cpp`: selection sort, tie-break, linear search ID/nama, show/build ranking.
- `src/scoring.h` / `src/scoring.cpp`: hitungM1/M2/S, normalisasi min-max, trace call/return runtime.
- `tools/test_stage05.cpp`: uji sort/search/call stack trace.
