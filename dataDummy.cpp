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