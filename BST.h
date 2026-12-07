
#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"

// Struktur referensi produk
struct NodeRefProduk {
    adrProduk infoProduk;
    adrRef next;
};

// Struktur Node BST
struct NodeBST {
    int harga;
    adrRef firstRef;
    adrBST left;
    adrBST right;
};

// Struktur Tree Harga
struct TreeHarga {
    adrBST root;
};

// Deklarasi fungsi BST
void createTree(TreeHarga &T);

adrBST alokasiNodeBST(int harga);
adrRef alokasiRefProduk(adrProduk p);

void insertBST(TreeHarga &T, adrProduk p);
void insertRef(adrBST node, adrProduk p);

adrBST searchBST(TreeHarga T, int harga);

void printBST(adrBST node);
void searchRange(adrBST node, int hargaMin, int hargaMax);

adrBST findMin(adrBST node);
adrBST findMax(adrBST node);

void deleteRef(adrBST node, adrProduk p);
void deleteBST(TreeHarga &T, int harga);

#endif
