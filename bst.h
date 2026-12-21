#ifndef BST_H
#define BST_H

#include <string>
using namespace std;

// Node BST menyimpan key nomor resi serta data ringkas untuk pelacakan
struct Node {
    string resi;
    string idKurir; // "-" jika belum ada kurir atau relasi diputus
    int status;     // 0: Diproses, 1: Dikirim, 2: Diterima
    Node *left;
    Node *right;
};

typedef Node* adrNode;

// I.S.: root sembarang
// F.S.: root bernilai NULL
void createBST(adrNode &root);

// I.S.: data node siap dibuat
// F.S.: mengembalikan pointer node BST baru
adrNode newNode(string resi, string idKurir, int status);

// I.S.: root terdefinisi, n node baru
// F.S.: node n masuk ke posisi BST sesuai urutan resi
void insertBST(adrNode &root, adrNode n);

// I.S.: root terdefinisi
// F.S.: mengembalikan alamat node dengan resi tertentu, atau NULL jika tidak ada
adrNode searchBST(adrNode root, string resi);

// I.S.: root terdefinisi
// F.S.: node dengan resi tertentu dihapus (daun, 1 anak, atau 2 anak)
void deleteBST(adrNode &root, string resi);

// I.S.: root terdefinisi
// F.S.: mengembalikan node terkecil (paling kiri)
adrNode minNode(adrNode root);

// I.S.: root terdefinisi
// F.S.: mengembalikan node terbesar (paling kanan)
adrNode maxNode(adrNode root);

// I.S.: root terdefinisi
// F.S.: mencetak urutan resi secara in-order
void inOrder(adrNode root);

// I.S.: root terdefinisi
// F.S.: mencetak urutan resi secara pre-order
void preOrder(adrNode root);

// I.S.: root terdefinisi
// F.S.: mencetak urutan resi secara post-order
void postOrder(adrNode root);

// I.S.: root terdefinisi
// F.S.: mengembalikan tinggi pohon BST (kosong = 0)
int tinggiBST(adrNode root);

// I.S.: root terdefinisi
// F.S.: mengembalikan jumlah node pada BST
int jumlahNode(adrNode root);

#endif
