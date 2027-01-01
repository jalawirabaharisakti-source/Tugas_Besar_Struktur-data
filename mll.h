#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
#include "bst.h"
using namespace std;

// kode status sama dengan bst.h
const int DIPROSES = 0;
const int DIKIRIM = 1;
const int DITERIMA = 2;
const int TARIF_PER_KG = 2000;

typedef struct elmKurir *adrKurir;
typedef struct elmPaket *adrPaket;
typedef struct elmRiwayat *adrRiwayat;

struct Paket {
    string resi, penerima, alamat;
    int berat;
    int status;
};
struct Kurir {
    string id, nama, wilayah;
};
struct elmPaket {            // child: double linked list
    Paket info;
    adrKurir kurir;
    adrPaket next, prev;
};
struct elmKurir {            // parent
    Kurir info;
    int jumlahDiterima;
    bool sudahDirank;
    adrPaket firstPaket, lastPaket;
    adrKurir next;
};
struct elmRiwayat {
    string idAsal, idTujuan, daftarResi;
    int jumlah;
    adrRiwayat next;
};
struct ListKurir { adrKurir first; };
struct ListRiwayat { adrRiwayat first, last; };

// I.S. L sembarang
// F.S. L kosong
void createList(ListKurir &L);

// I.S. R sembarang
// F.S. R kosong
void createRiwayat(ListRiwayat &R);

// I.S. x terdefinisi
// F.S. mengembalikan node kurir baru
adrKurir createKurir(Kurir x);

// I.S. x terdefinisi
// F.S. mengembalikan node paket baru
adrPaket createPaket(Paket x);

// I.S. ID K belum ada di L
// F.S. K di awal L
void insertFirstKurir(ListKurir &L, adrKurir K);

// I.S. K ada, P belum berelasi
// F.S. P di akhir list paket K
void insertLastPaket(adrKurir K, adrPaket P);

// I.S. L terdefinisi
// F.S. alamat kurir ber-ID id, atau NULL
adrKurir cariKurir(ListKurir L, string id);

// I.S. L terdefinisi
// F.S. alamat paket ber-resi resi, atau NULL
adrPaket cariPaket(ListKurir L, string resi);

// I.S. K dan P sembarang
// F.S. true jika P dibawa K
bool cekRelasi(adrKurir K, adrPaket P);

// I.S. L terdefinisi
// F.S. kurir masuk jika ID unik, true jika berhasil
bool tambahKurir(ListKurir &L, Kurir x);

// I.S. L dan root terdefinisi
// F.S. paket masuk MLL dan BST jika resi unik, true jika berhasil
bool tambahPaket(ListKurir &L, adrNode &root, string idKurir, Paket x);

// I.S. P berelasi dengan K
// F.S. P lepas dari K, belum di-delete
void lepasPaket(adrKurir K, adrPaket P);

// I.S. P sembarang
// F.S. jika P ada: relasi dilepas, P dibebaskan, P = NULL
void hapusPaket(adrPaket &P);

// I.S. L dan root terdefinisi
// F.S. paket ber-resi resi hilang dari MLL dan BST
void hapusPaketTotal(ListKurir &L, adrNode &root, string resi);

// I.S. L dan root terdefinisi
// F.S. kurir ber-ID id dan paketnya terhapus jika ada
void hapusKurir(ListKurir &L, adrNode &root, string id);

// I.S. K terdefinisi
// F.S. jumlah paket K
int hitungPaket(adrKurir K);

// I.S. P sembarang
// F.S. jumlah kurir pembawa P (0 atau 1)
int hitungKurirDariPaket(adrPaket P);

// I.S. K terdefinisi
// F.S. total berat paket K
int totalBerat(adrKurir K);

// I.S. berat terdefinisi
// F.S. berat x tarif per kg
int ongkir(int berat);

// I.S. status 0, 1, atau 2
// F.S. nama status
string namaStatus(int status);

// I.S. L dan root terdefinisi
// F.S. status naik satu tahap di MLL dan BST; jika Diterima, paket dihapus dari kurir
bool lanjutStatus(ListKurir &L, adrNode &root, string resi);

// I.S. a dan b terdefinisi
// F.S. true jika sama tanpa melihat huruf besar/kecil
bool samaWilayah(string a, string b);

// I.S. L, root, R terdefinisi
// F.S. jika tujuan kosong dan sewilayah, semua paket pindah, BST diperbarui, riwayat dicatat
bool alihkanPaket(ListKurir &L, adrNode root, string idAsal, string idTujuan, ListRiwayat &R);

// I.S. L, root, R terdefinisi
// F.S. jika resi ada pada kurir asal dan sewilayah dengan tujuan, 1 paket pindah, BST diperbarui, riwayat dicatat
bool alihkanSatuPaket(ListKurir &L, adrNode root, string idAsal, string idTujuan, string resi, ListRiwayat &R);

// I.S. P terdefinisi
// F.S. data P tercetak
void tampilPaket(adrPaket P);

// I.S. L dan root terdefinisi
// F.S. status paket dan kurirnya tercetak (dicari lewat BST)
void lacakPaket(ListKurir L, adrNode root, string resi);

// I.S. L terdefinisi
// F.S. tiap kurir dan paketnya tercetak
void tampilKurirPaket(ListKurir L);

// I.S. L terdefinisi
// F.S. tiap paket dan kurirnya tercetak
void tampilPaketKurir(ListKurir L);

// I.S. L terdefinisi
// F.S. kurir tercetak urut jumlah paket diterima
void tampilRanking(ListKurir L);

// I.S. L terdefinisi
// F.S. kurir dengan total berat terbesar tercetak (termasuk seri)
void tampilBeratTerbesar(ListKurir L);

// I.S. R terdefinisi
// F.S. riwayat pengalihan tercetak
void tampilRiwayat(ListRiwayat R);

// I.S. L dan root kosong
// F.S. 6 kurir (K06 kosong) dan 40 paket resi unik terisi
void isiDummy(ListKurir &L, adrNode &root);

#endif
