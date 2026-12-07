
#include "MLL.h"
#include "BST.h"

// Menampilkan semua toko dan produknya
void tampilkanSemua(ListToko L) {
    adrToko t = L.first;

    if (t == NULL) {
        cout << "Belum ada toko." << endl;
    }

    while (t != NULL) {
        cout << "\nNama Toko: " << t->nama << endl;
        cout << "Kota: " << t->kota << endl;

        printProduk(t);

        t = t->next;
    }
}

// Menambahkan data dummy
void dataDummy(ListToko &L, TreeHarga &T) {
    adrToko t1 = alokasiToko("T01", "BajuA", "Bandung", 4.8);
    adrToko t2 = alokasiToko("T02", "BajuB", "Jakarta", 4.5);
    adrToko t3 = alokasiToko("T03", "BajuC", "Depok", 4.7);

    insertToko(L, t1);
    insertToko(L, t2);
    insertToko(L, t3);

    adrProduk p1 = alokasiProduk("P01", "Kaos", "Atasan", 50000, 10);
    adrProduk p2 = alokasiProduk("P02", "Kemeja", "Atasan", 100000, 5);
    adrProduk p3 = alokasiProduk("P03", "Jeans", "Bawahan", 120000, 8);
    adrProduk p4 = alokasiProduk("P04", "Rok", "Bawahan", 75000, 0);
    adrProduk p5 = alokasiProduk("P05", "Hoodie", "Jaket", 150000, 3);

    insertProduk(t1, p1);
    insertBST(T, p1);

    insertProduk(t1, p2);
    insertBST(T, p2);

    insertProduk(t2, p3);
    insertBST(T, p3);

    insertProduk(t2, p4);
    insertBST(T, p4);

    insertProduk(t3, p5);
    insertBST(T, p5);
}

// Menambahkan toko baru
void tambahToko(ListToko &L) {
    string id, nama, kota;
    float rating;

    cout << "\nID Toko: ";
    cin >> id;

    if (searchToko(L, id) != NULL) {
        cout << "ID toko sudah digunakan." << endl;
    } else {
        cout << "Nama Toko: ";
        cin >> nama;

        cout << "Kota: ";
        cin >> kota;

        cout << "Rating: ";
        cin >> rating;

        adrToko p = alokasiToko(id, nama, kota, rating);

        insertToko(L, p);

        cout << "Toko berhasil ditambahkan!" << endl;
    }
}

// Menambahkan produk baru
void tambahProduk(ListToko &L, TreeHarga &T) {
    string id, kode, nama, kategori;
    int harga, stok;

    cout << "\nMasukkan ID Toko: ";
    cin >> id;

    adrToko t = searchToko(L, id);

    if (t == NULL) {
        cout << "Toko tidak ditemukan." << endl;
    } else {
        cout << "Kode Produk: ";
        cin >> kode;

        if (searchProduk(t, kode) != NULL) {
            cout << "Kode produk sudah digunakan di toko ini." << endl;
        } else {
            cout << "Nama Produk: ";
            cin >> nama;

            cout << "Kategori: ";
            cin >> kategori;

            cout << "Harga: ";
            cin >> harga;

            cout << "Stok: ";
            cin >> stok;

            if (harga <= 0 || stok < 0) {
                cout << "Harga atau stok tidak valid." << endl;
            } else {
                adrProduk p = alokasiProduk(kode, nama, kategori, harga, stok);

                insertProduk(t, p);
                insertBST(T, p);

                cout << "Produk berhasil ditambahkan!" << endl;
            }
        }
    }
}

// Menampilkan produk termurah dan termahal
void tampilkanMinMax(TreeHarga T) {
    if (T.root == NULL) {
        cout << "Belum ada produk." << endl;
    } else {
        adrBST min = findMin(T.root);
        adrBST max = findMax(T.root);

        cout << "\nProduk Termurah:" << endl;

        adrRef p = min->firstRef;

        while (p != NULL) {
            cout << "Nama  : " << p->infoProduk->nama << endl;
            cout << "Harga : Rp" << min->harga << endl;

            p = p->next;
        }

        cout << "\nProduk Termahal:" << endl;

        p = max->firstRef;

        while (p != NULL) {
            cout << "Nama  : " << p->infoProduk->nama << endl;
            cout << "Harga : Rp" << max->harga << endl;

            p = p->next;
        }
    }
}

// Mencari toko dengan total nilai stok tertinggi
void tokoStokTertinggi(ListToko L) {
    adrToko t = L.first;
    adrToko terbaik = NULL;
    int totalTerbesar = -1;

    while (t != NULL) {
        adrProduk p = t->firstProduk;
        int total = 0;

        while (p != NULL) {
            total = total + (p->harga * p->stok);
            p = p->next;
        }

        if (total > totalTerbesar) {
            totalTerbesar = total;
            terbaik = t;
        }

        t = t->next;
    }

    if (terbaik == NULL) {
        cout << "Belum ada toko." << endl;
    } else {
        cout << "\nToko dengan nilai stok tertinggi:" << endl;
        cout << "Nama Toko: " << terbaik->nama << endl;
        cout << "Total Nilai Stok: Rp" << totalTerbesar << endl;
    }
}

// Menghapus produk dengan stok 0
void hapusProdukStokNol(ListToko L, TreeHarga &T) {
    string id;

    cout << "\nMasukkan ID Toko: ";
    cin >> id;

    adrToko t = searchToko(L, id);

    if (t == NULL) {
        cout << "Toko tidak ditemukan." << endl;
    } else {
        adrProduk p = t->firstProduk;
        adrProduk prev = NULL;
        int jumlah = 0;

        while (p != NULL) {
            adrProduk next = p->next;

            if (p->stok == 0) {
                adrBST node = p->nodeBST;

                deleteRef(node, p);

                if (node->firstRef == NULL) {
                    deleteBST(T, p->harga);
                }

                if (prev == NULL) {
                    t->firstProduk = next;
                } else {
                    prev->next = next;
                }

                cout << "Produk " << p->nama << " berhasil dihapus." << endl;

                delete p;
                jumlah++;
            } else {
                prev = p;
            }

            p = next;
        }

        cout << "Jumlah produk dihapus: " << jumlah << endl;
    }
}

int main() {
    ListToko L;
    TreeHarga T;

    createList(L);
    createTree(T);

    dataDummy(L, T);

    int pilih;

    do {
        cout << "\n====================================" << endl;
        cout << "       MARKETPLACE TOKO PAKAIAN" << endl;
        cout << "====================================" << endl;
        cout << "1. Menampilkan semua toko" << endl;
        cout << "2. Menambahkan toko" << endl;
        cout << "3. Menambahkan produk" << endl;
        cout << "4. Menampilkan semua produk" << endl;
        cout << "5. Mencari produk berdasarkan rentang harga" << endl;
        cout << "6. Menampilkan produk termurah dan termahal" << endl;
        cout << "7. Menampilkan toko dengan nilai stok tertinggi" << endl;
        cout << "8. Menghapus produk dengan stok 0" << endl;
        cout << "9. Keluar" << endl;
        cout << "====================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == 1) {
            printToko(L);
        }
        else if (pilih == 2) {
            tambahToko(L);
        }
        else if (pilih == 3) {
            tambahProduk(L, T);
        }
        else if (pilih == 4) {
            tampilkanSemua(L);
        }
        else if (pilih == 5) {
            int min, max;

            cout << "Harga minimum: ";
            cin >> min;

            cout << "Harga maksimum: ";
            cin >> max;

            if (min <= max) {
                searchRange(T.root, min, max);
            } else {
                cout << "Rentang harga tidak valid." << endl;
            }
        }
        else if (pilih == 6) {
            tampilkanMinMax(T);
        }
        else if (pilih == 7) {
            tokoStokTertinggi(L);
        }
        else if (pilih == 8) {
            hapusProdukStokNol(L, T);
        }
        else if (pilih == 9) {
            cout << "Terima kasih sudah menggunakan marketplace!" << endl;
        }
        else {
            cout << "Pilihan tidak tersedia." << endl;
        }

    } while (pilih != 9);

    return 0;
}
