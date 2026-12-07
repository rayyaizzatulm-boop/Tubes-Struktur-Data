
#include "BST.h"

// Membuat tree kosong
void createTree(TreeHarga &T) {
    T.root = NULL;
}

// Membuat node BST baru
adrBST alokasiNodeBST(int harga) {
    adrBST p = new NodeBST;

    p->harga = harga;
    p->firstRef = NULL;
    p->left = NULL;
    p->right = NULL;

    return p;
}

// Membuat referensi produk baru
adrRef alokasiRefProduk(adrProduk p) {
    adrRef q = new NodeRefProduk;

    q->infoProduk = p;
    q->next = NULL;

    return q;
}

// Menambahkan referensi produk ke node BST
void insertRef(adrBST node, adrProduk p) {
    adrRef q = alokasiRefProduk(p);

    if (node->firstRef == NULL) {
        node->firstRef = q;
    } else {
        adrRef r = node->firstRef;

        while (r->next != NULL) {
            r = r->next;
        }

        r->next = q;
    }

    p->nodeBST = node;
}

// Memasukkan produk ke dalam BST
void insertBST(TreeHarga &T, adrProduk p) {
    if (T.root == NULL) {
        T.root = alokasiNodeBST(p->harga);
        insertRef(T.root, p);
    } else {
        adrBST q = T.root;
        adrBST parent = NULL;

        while (q != NULL && q->harga != p->harga) {
            parent = q;

            if (p->harga < q->harga) {
                q = q->left;
            } else {
                q = q->right;
            }
        }

        if (q != NULL) {
            insertRef(q, p);
        } else {
            adrBST baru = alokasiNodeBST(p->harga);
            insertRef(baru, p);

            if (p->harga < parent->harga) {
                parent->left = baru;
            } else {
                parent->right = baru;
            }
        }
    }
}

// Mencari harga dalam BST
adrBST searchBST(TreeHarga T, int harga) {
    adrBST p = T.root;

    while (p != NULL && p->harga != harga) {
        if (harga < p->harga) {
            p = p->left;
        } else {
            p = p->right;
        }
    }

    return p;
}

// Menampilkan isi BST secara berurutan
void printBST(adrBST node) {
    if (node != NULL) {
        printBST(node->left);

        adrRef p = node->firstRef;

        while (p != NULL) {
            cout << "Nama Produk : " << p->infoProduk->nama << endl;
            cout << "Harga       : Rp" << node->harga << endl;
            cout << "------------------------" << endl;

            p = p->next;
        }

        printBST(node->right);
    }
}

// Mencari produk berdasarkan rentang harga
void searchRange(adrBST node, int hargaMin, int hargaMax) {
    if (node != NULL) {
        if (node->harga > hargaMin) {
            searchRange(node->left, hargaMin, hargaMax);
        }

        if (node->harga >= hargaMin && node->harga <= hargaMax) {
            adrRef p = node->firstRef;

            while (p != NULL) {
                cout << "Nama Produk : " << p->infoProduk->nama << endl;
                cout << "Harga       : Rp" << node->harga << endl;
                cout << "Stok        : " << p->infoProduk->stok << endl;
                cout << "------------------------" << endl;

                p = p->next;
            }
        }

        if (node->harga < hargaMax) {
            searchRange(node->right, hargaMin, hargaMax);
        }
    }
}

// Mencari harga paling kecil
adrBST findMin(adrBST node) {
    if (node == NULL) {
        return NULL;
    }

    while (node->left != NULL) {
        node = node->left;
    }

    return node;
}

// Mencari harga paling besar
adrBST findMax(adrBST node) {
    if (node == NULL) {
        return NULL;
    }

    while (node->right != NULL) {
        node = node->right;
    }

    return node;
}

// Menghapus referensi produk dari node BST
void deleteRef(adrBST node, adrProduk p) {
    if (node != NULL) {
        adrRef q = node->firstRef;
        adrRef prev = NULL;

        while (q != NULL && q->infoProduk != p) {
            prev = q;
            q = q->next;
        }

        if (q != NULL) {
            if (prev == NULL) {
                node->firstRef = q->next;
            } else {
                prev->next = q->next;
            }

            delete q;
            p->nodeBST = NULL;
        }
    }
}

// Menghapus semua referensi dalam satu node
void hapusSemuaRef(adrBST node) {
    adrRef p = node->firstRef;

    while (p != NULL) {
        adrRef q = p;
        p->infoProduk->nodeBST = NULL;
        p = p->next;
        delete q;
    }

    node->firstRef = NULL;
}

// Mengambil node dengan harga terkecil
adrBST ambilMin(adrBST &node) {
    if (node->left == NULL) {
        adrBST p = node;
        node = node->right;
        p->right = NULL;

        return p;
    }

    return ambilMin(node->left);
}

// Menghapus node BST berdasarkan harga
void hapusNode(adrBST &node, int harga) {
    if (node != NULL) {
        if (harga < node->harga) {
            hapusNode(node->left, harga);
        } else if (harga > node->harga) {
            hapusNode(node->right, harga);
        } else {
            adrBST p = node;

            if (node->left == NULL) {
                node = node->right;
                hapusSemuaRef(p);
                delete p;
            } else if (node->right == NULL) {
                node = node->left;
                hapusSemuaRef(p);
                delete p;
            } else {
                adrBST q = ambilMin(node->right);

                q->left = node->left;
                q->right = node->right;

                node = q;

                // Memperbarui alamat BST pada produk
                adrRef r = node->firstRef;

                while (r != NULL) {
                    r->infoProduk->nodeBST = node;
                    r = r->next;
                }

                hapusSemuaRef(p);
                delete p;
            }
        }
    }
}

// Menghapus node BST dari tree
void deleteBST(TreeHarga &T, int harga) {
    hapusNode(T.root, harga);
}
