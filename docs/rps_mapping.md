# Pemetaan 6 Materi RPS ke Bukti (K06)

| Materi RPS | Wajib | Lokasi file/fungsi | Cara demo/bukti |
|---|---|---|---|
| Sorting manual (Selection Sort) | Ya, tanpa `std::sort` | `src/ranking.cpp`: `lebihPrioritas`, `selectionSortRanking`, `buildRanking` | Menu 6/12 menampilkan ranking; `tools/test_stage05.cpp` PASS (ranking/urut); trace menunjukkan `selectionSortRanking` |
| Searching manual (Linear Search) | Ya, tanpa `std::find` | `src/linked_list.cpp`: `linearSearchById`, `linearSearchByName` | Menu 7 (cari ID) & 8 (cari nama); `tools/test_stage04.cpp` / `test_stage10.cpp` PASS |
| Pointer | Ya | `src/linked_list.h/.cpp`: `Node*`, `next`, traversal `cur = cur->next`, alokasi `new Node`, delete saat clear | Tunjukkan struktur Node/pointer; operasi insert/delete/search berjalan; no leak via `clearList` |
| Linked List manual | Ya, tanpa `std::list` | `src/linked_list.h/.cpp`: `initList, insertBack, deleteById, updateById, clearList, displayList, listToVector`; dipakai `src/app.cpp` | Menu 1-5/2; CRUD & load CSV ke list; `docs/linked_list_notes.md` |
| Stack LIFO manual | Ya, tanpa `std::stack` | `src/stack.h/.cpp`: `initStack, isEmpty, isFull, push, pop, peek`; `src/app.cpp` undo ADD/UPDATE/DELETE | Menu 9 Undo setelah CRUD; `tools/test_stage08.cpp` & `test_stage09.cpp` PASS (LIFO/overflow) |
| Call Stack (fungsi bertingkat) | Ya | `src/scoring.cpp`: `hitungSemuaSkor -> hitungSkorRecord -> hitungM1/hitungM2 -> skor...`; `src/ranking.cpp`: `showRanking -> buildRanking -> hitungSemuaSkor/selectionSortRanking`; trace `traceEnter/traceExit` | Jalankan `tools/test_stage05` (output `[CALL]/[RET]` berjenjang); atau telusuri breakpoint/debugger |

## Bukti Pendukung Tambahan
- Test gabungan: `tools/test_stage10.cpp` (27/0 PASS).
- Validasi data: `tools/validate_stage11.cpp` + `docs/validation_report.md` (PASS).
- Parity web vs C++: `TEST_PARITY.md` (7/7 PASS).
