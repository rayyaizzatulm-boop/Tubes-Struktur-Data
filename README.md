1. Multi-Linked List (MLL)

Konsep Multi-Linked List

Multi-Linked List (MLL) merupakan struktur data yang digunakan untuk menghubungkan data Parent dengan data Child. Pada project Marketplace Toko Pakaian, data toko berperan sebagai Parent, sedangkan data produk berperan sebagai Child.

Setiap toko dapat memiliki lebih dari satu produk. Hubungan tersebut dibuat menggunakan pointer `firstProduk` yang terdapat pada struktur Toko.

Diagram Multi-Linked List












Penjelasan Struktur MLL

A. List Parent (Toko)

List Parent merupakan list yang menyimpan seluruh data toko. Setiap node Toko memiliki atribut:
- `idToko`: Menyimpan ID toko.
- `nama`: Menyimpan nama toko.
- `kota`: Menyimpan lokasi toko.
- `rating`: Menyimpan rating toko.
- `firstProduk`: Pointer yang menunjuk ke produk pertama milik toko.
- `next`: Pointer yang menunjuk ke node toko berikutnya.

B. List Child (Produk)

List Child merupakan list yang menyimpan data produk pada masing-masing toko. Setiap node Produk memiliki atribut:
- `kode`: Menyimpan kode produk.
- `nama`: Menyimpan nama produk.
- `kategori`: Menyimpan kategori produk.
- `harga`: Menyimpan harga produk.
- `stok`: Menyimpan jumlah stok produk.
- `nodeBST`: Pointer yang menghubungkan produk dengan node BST berdasarkan harganya.
- `next`: Pointer yang menunjuk ke produk berikutnya.

C. Hubungan Parent dan Child

Hubungan antara Parent dan Child dilakukan melalui pointer `firstProduk`. Pointer tersebut menunjuk ke produk pertama yang dimiliki oleh suatu toko.

Selanjutnya, setiap produk terhubung dengan produk berikutnya menggunakan pointer `next`. Dengan demikian, setiap toko dapat memiliki beberapa produk dalam satu list Child.

Kesimpulan MLL

Struktur Multi-Linked List pada project ini menggunakan konsep satu Parent yang dapat memiliki banyak Child (one-to-many). Setiap toko memiliki daftar produk masing-masing, sehingga data produk dapat dikelompokkan berdasarkan toko pemiliknya.
