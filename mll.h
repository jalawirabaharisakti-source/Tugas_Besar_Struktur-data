#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

const int DIPROSES = 1;
const int DIKIRIM = 2;
const int DITERIMA = 3;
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

// child: double linked list
struct elmPaket {
    Paket info;
    adrKurir kurir;          // parent pemilik paket
    adrPaket next, prev;
};

// parent: single linked list, menyimpan first & last list child
struct elmKurir {
    Kurir info;
    int jumlahDiterima;      // tetap tersimpan walau paket sudah dihapus
    bool sudahDirank;        // penanda saat mencetak ranking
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

// I.S. L sembarang  F.S. L kosong
void createList(ListKurir &L);
// I.S. R sembarang  F.S. R kosong
void createRiwayat(ListRiwayat &R);
// I.S. x terdefinisi  F.S. mengembalikan node kurir baru
adrKurir createKurir(Kurir x);
// I.S. x terdefinisi  F.S. mengembalikan node paket baru
adrPaket createPaket(Paket x);

// I.S. ID K belum ada di L  F.S. K di awal L
void insertFirstKurir(ListKurir &L, adrKurir K);
// I.S. resi P unik  F.S. P di akhir list paket K
void insertLastPaket(adrKurir K, adrPaket P);

// I.S. L terdefinisi  F.S. alamat kurir ber-ID id, atau NULL
adrKurir cariKurir(ListKurir L, string id);
// I.S. L terdefinisi  F.S. alamat paket ber-resi resi, atau NULL
adrPaket cariPaket(ListKurir L, string resi);
// I.S. K dan P sembarang  F.S. true jika P dibawa K
bool cekRelasi(adrKurir K, adrPaket P);

// I.S. P berelasi dengan K  F.S. P lepas dari K
void lepasPaket(adrKurir K, adrPaket P);
// I.S. P ada di list  F.S. P dibebaskan
void hapusPaket(adrPaket &P);
// I.S. K ada di L  F.S. K dan paketnya terhapus
void hapusKurir(ListKurir &L, adrKurir &K);

// I.S. K terdefinisi  F.S. jumlah paket K
int hitungPaket(adrKurir K);
// I.S. P sembarang  F.S. jumlah kurir pembawa P (0/1)
int hitungKurirDariPaket(adrPaket P);
// I.S. K terdefinisi  F.S. total berat paket K
int totalBerat(adrKurir K);
// I.S. P terdefinisi  F.S. berat x tarif per kg
int ongkir(adrPaket P);

// I.S. status 1..3  F.S. nama status
string namaStatus(int status);
// I.S. P terdefinisi  F.S. status naik satu tahap, false jika sudah diterima
bool lanjutStatus(adrPaket P);

// I.S. a dan b terdefinisi  F.S. true jika wilayah sama
bool samaWilayah(string a, string b);
// I.S. asal dan tujuan terdefinisi  F.S. paket pindah jika tujuan kosong dan sewilayah
bool alihkanPaket(adrKurir asal, adrKurir tujuan, ListRiwayat &R);

// I.S. P terdefinisi  F.S. data P tercetak
void tampilPaket(adrPaket P);
// I.S. L terdefinisi  F.S. tiap kurir dan paketnya tercetak
void tampilKurirPaket(ListKurir L);
// I.S. L terdefinisi  F.S. tiap paket dan kurirnya tercetak
void tampilPaketKurir(ListKurir L);
// I.S. L terdefinisi  F.S. kurir tercetak urut paket diterima
void tampilRanking(ListKurir L);
// I.S. L terdefinisi  F.S. kurir dengan total berat terbesar tercetak
void tampilBeratTerbesar(ListKurir L);
// I.S. R terdefinisi  F.S. riwayat pengalihan tercetak
void tampilRiwayat(ListRiwayat R);

#endif