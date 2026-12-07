# Marketplace Toko dan Produk (MLL-00)

Program C++ untuk mengelola marketplace yang berisi banyak toko, dengan setiap produk hanya dijual oleh satu toko.

**Nama:** [nama]
**NIM:** [NIM]
**Kelas:** [kelas]

## Deskripsi
Marketplace menampung banyak toko, dan setiap produk hanya dijual oleh satu toko. Produk juga diindeks berdasarkan harga menggunakan BST agar pencarian rentang harga lintas toko lebih efisien.

## Struktur Data
| Struktur | Peran | Isi |
|---|---|---|
| Multi Linked List (MLL) | Parent: Toko | ID toko, nama, kota, rating |
| Multi Linked List (MLL) | Child: Produk | kode, nama, kategori, harga, stok |
| Binary Search Tree (BST) | Indeks harga produk | harga, daftar referensi produk |

Catatan desain:
- Satu node BST mewakili satu harga. Jika beberapa produk memiliki harga yang sama, produk-produk tersebut disimpan sebagai list referensi (`NodeRefProduk`) pada node yang sama, sehingga tidak ada node duplikat.
- Setiap produk menyimpan pointer `nodeBST` ke node harga miliknya, sehingga memudahkan penghapusan produk dari BST.

## Struktur File
| File | Isi |
|---|---|
| `MLL.h` / `MLL.cpp` | Struktur dan operasi list Toko dan Produk |
| `BST.h` / `BST.cpp` | Struktur dan operasi BST harga |
| `main.cpp` | Menu utama, data dummy, dan fitur khusus |

## Fitur
1. Menampilkan semua toko
2. Menambahkan toko (ID toko dicek agar tidak duplikat)
3. Menambahkan produk (kode unik per toko, harga > 0, stok >= 0)
4. Menampilkan semua toko beserta produknya
5. Mencari produk dalam rentang harga tertentu melalui BST
6. Menampilkan produk termurah dan termahal (`findMin` / `findMax`)
7. Menampilkan toko dengan total nilai stok (harga x stok) tertinggi
8. Menghapus seluruh produk dengan stok 0 dari toko tertentu, sekaligus memperbarui BST
9. Keluar

Fitur opsional (keranjang, rekomendasi sekategori, statistik rata-rata harga per kategori) tidak diimplementasikan.

## Data Dummy

**Toko**
| ID | Nama | Kota | Rating |
|---|---|---|---|
| T01 | BajuA | Bandung | 4.8 |
| T02 | BajuB | Jakarta | 4.5 |
| T03 | BajuC | Depok | 4.7 |

**Produk**
| Kode | Nama | Kategori | Harga | Stok | Toko |
|---|---|---|---|---|---|
| P01 | Kaos | Atasan | 50.000 | 10 | T01 |
| P02 | Kemeja | Atasan | 100.000 | 5 | T01 |
| P03 | Jeans | Bawahan | 120.000 | 8 | T02 |
| P04 | Rok | Bawahan | 75.000 | 0 | T02 |
| P05 | Hoodie | Jaket | 150.000 | 3 | T03 |

**Bentuk BST (urutan insert P01 sampai P05)**
```
        50000
           \
          100000
          /    \
       75000  120000
                  \
                 150000
```

## Skenario Pengujian
| Menu | Input | Hasil yang diharapkan |
|---|---|---|
| 5 | min 70000, max 120000 | Rok (75.000), Kemeja (100.000), Jeans (120.000) |
| 6 | - | Termurah: Kaos (50.000), Termahal: Hoodie (150.000) |
| 7 | - | BajuA dengan total Rp1.000.000 (BajuB Rp960.000, BajuC Rp450.000) |
| 8 | ID toko `T02` | Rok dihapus (stok 0), node 75000 hilang dari BST |
| 5 | min 70000, max 120000 (setelah menu 8) | Hanya Kemeja dan Jeans |
| 5 | min 200, max 100 | "Rentang harga tidak valid." |
| 3 | tambah produk dengan harga 100000 | Masuk ke node 100000 yang sudah ada |

## Cara Menjalankan
```bash
g++ main.cpp MLL.cpp BST.cpp -o marketplace
./marketplace
```

Catatan: input menggunakan `cin >>`, jadi nama tidak boleh mengandung spasi (gunakan `Kaos_Polos`).
