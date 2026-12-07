
#include "MLL.h"

// Membuat list toko kosong
void createList(ListToko &L) {
    L.first = NULL;
}

// Membuat alokasi toko baru
adrToko alokasiToko(string id, string nama, string kota, float rating) {
    adrToko p = new Toko;

    p->idToko = id;
    p->nama = nama;
    p->kota = kota;
    p->rating = rating;
    p->firstProduk = NULL;
    p->next = NULL;

    return p;
}

// Membuat alokasi produk baru
adrProduk alokasiProduk(string kode, string nama, string kategori, int harga, int stok) {
    adrProduk p = new Produk;

    p->kode = kode;
    p->nama = nama;
    p->kategori = kategori;
    p->harga = harga;
    p->stok = stok;
    p->nodeBST = NULL;
    p->next = NULL;

    return p;
}

// Menambahkan toko ke dalam list
void insertToko(ListToko &L, adrToko p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrToko q = L.first;

        while (q->next != NULL) {
            q = q->next;
        }

        q->next = p;
    }
}

// Menambahkan produk ke dalam toko
void insertProduk(adrToko t, adrProduk p) {
    if (t->firstProduk == NULL) {
        t->firstProduk = p;
    } else {
        adrProduk q = t->firstProduk;

        while (q->next != NULL) {
            q = q->next;
        }

        q->next = p;
    }
}

// Mencari toko berdasarkan ID
adrToko searchToko(ListToko L, string id) {
    adrToko p = L.first;

    while (p != NULL) {
        if (p->idToko == id) {
            return p;
        }

        p = p->next;
    }

    return NULL;
}

// Mencari produk berdasarkan kode
adrProduk searchProduk(adrToko t, string kode) {
    if (t == NULL) {
        return NULL;
    }

    adrProduk p = t->firstProduk;

    while (p != NULL) {
        if (p->kode == kode) {
            return p;
        }

        p = p->next;
    }

    return NULL;
}

// Menampilkan semua toko
void printToko(ListToko L) {
    adrToko p = L.first;

    if (p == NULL) {
        cout << "Belum ada toko." << endl;
    } else {
        while (p != NULL) {
            cout << "ID Toko : " << p->idToko << endl;
            cout << "Nama    : " << p->nama << endl;
            cout << "Kota    : " << p->kota << endl;
            cout << "Rating  : " << p->rating << endl;
            cout << "------------------------" << endl;

            p = p->next;
        }
    }
}

// Menampilkan semua produk dalam toko
void printProduk(adrToko t) {
    if (t == NULL) {
        cout << "Toko tidak ditemukan." << endl;
    } else {
        adrProduk p = t->firstProduk;

        if (p == NULL) {
            cout << "Belum ada produk." << endl;
        } else {
            while (p != NULL) {
                cout << "Kode     : " << p->kode << endl;
                cout << "Nama     : " << p->nama << endl;
                cout << "Kategori : " << p->kategori << endl;
                cout << "Harga    : Rp" << p->harga << endl;
                cout << "Stok     : " << p->stok << endl;
                cout << "------------------------" << endl;

                p = p->next;
            }
        }
    }
}
