
#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Forward declaration
struct Toko;
struct Produk;
struct NodeBST;
struct NodeRefProduk;

// Alias pointer
typedef Toko* adrToko;
typedef Produk* adrProduk;
typedef NodeBST* adrBST;
typedef NodeRefProduk* adrRef;

// Struktur Toko sebagai Parent
struct Toko {
    string idToko;
    string nama;
    string kota;
    float rating;
    adrProduk firstProduk;
    adrToko next;
};

// List Toko
struct ListToko {
    adrToko first;
};

// Struktur Produk sebagai Child
struct Produk {
    string kode;
    string nama;
    string kategori;
    int harga;
    int stok;
    adrBST nodeBST;
    adrProduk next;
};

// Deklarasi fungsi MLL
void createList(ListToko &L);

adrToko alokasiToko(string id, string nama, string kota, float rating);
adrProduk alokasiProduk(string kode, string nama, string kategori, int harga, int stok);

void insertToko(ListToko &L, adrToko p);
void insertProduk(adrToko t, adrProduk p);

adrToko searchToko(ListToko L, string id);
adrProduk searchProduk(adrToko t, string kode);

void printToko(ListToko L);
void printProduk(adrToko t);

#endif
