# Catatan Pointer & Linked List Manual (Tahap 04)

## Struktur
- `Candidate` (`src/candidate.h`): menyimpan field kasus K06 + status + skor.
- `Node` (`src/linked_list.h`): `Candidate data; Node* next;` (singly linked list).
- `LinkedList`: menyimpan `Node* head` (alamat node pertama).

## Pointer & alamat (konseptual)
- `head` menyimpan alamat node pertama, atau `nullptr` jika list kosong.
- Setiap node menyimpan `next` = alamat node berikutnya; node terakhir `next == nullptr`.
- Akses data via pointer: `cur->data.id` (ekuivalen `(*cur).data.id`).
- `new Node(...)` mengalokasikan node di heap dan mengembalikan alamatnya; `delete cur` membebaskan memori node tersebut.
- Setelah `delete`, pointer diset `nullptr`/tidak dipakai lagi untuk mencegah dangling pointer/double free.

## Operasi & traversal
- **Traversal/display/count:** mulai dari `cur=head`; selama `cur!=nullptr` proses node, lalu `cur=cur->next`. O(n).
- **Insert back:** jika kosong `head=node`; jika tidak traversal ke tail lalu `tail->next=node`. Cek duplikat ID dulu (O(n)).
- **Find by ID:** traversal linear; return pointer node atau `nullptr`. O(n).
- **Update:** find node by ID, lalu salin data baru ke `node->data`. O(n).
- **Delete (awal/tengah/akhir):** simpan `prev` dan `cur`; jika match: `prev==nullptr ? head=cur->next : prev->next=cur->next`; lalu `delete cur`. O(n).
- **Clear/destructor logika:** simpan `nextNode=cur->next` sebelum `delete cur`, lalu lanjut. O(n).

## Keamanan pointer
- Selalu cek `nullptr` sebelum dereference.
- Tidak ada double free: node yang dihapus langsung keluar dari rantai dan pointer tidak dihapus ulang.
- Tidak ada memory leak: `clearList` menghapus seluruh node; dipanggil pada akhir pengujian.

## Kompleksitas
| Operasi | Waktu | Ruang tambahan |
|---|---:|---:|
| isEmpty | O(1) | O(1) |
| count/traversal/display | O(n) | O(1) |
| findById | O(n) | O(1) |
| insertBack/insertFront (termasuk cek duplikat) | O(n) | O(1) |
| updateById | O(n) | O(1) |
| deleteById | O(n) | O(1) |
| clearList | O(n) | O(1) |

## Bukti uji tahap 04
- `g++ -std=c++17 -Wall -Wextra -pedantic -I./src tools/test_stage04.cpp src/linked_list.cpp src/csv_loader.cpp -o tools/test_stage04` → PASS.
- `./tools/test_stage04` → PASS (42/42). Mencakup: list kosong, 1 node, banyak node, duplikat ID, ID tidak ditemukan, delete awal/tengah/akhir/satu-satunya, load 30 CSV, parse gagal lapor baris & tidak sisipkan record parsial, duplikat CSV ditolak.
