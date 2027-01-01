#include "mll.h"

// I.S. L sembarang
// F.S. L kosong
void createList(ListKurir &L) {
    L.first = NULL;
}

// I.S. R sembarang
// F.S. R kosong
void createRiwayat(ListRiwayat &R) {
    R.first = NULL;
    R.last = NULL;
}

// I.S. x terdefinisi
// F.S. mengembalikan node kurir baru
adrKurir createKurir(Kurir x) {
    adrKurir K = new elmKurir;
    K->info = x;
    K->jumlahDiterima = 0;
    K->sudahDirank = false;
    K->firstPaket = NULL;
    K->lastPaket = NULL;
    K->next = NULL;
    return K;
}

// I.S. x terdefinisi
// F.S. mengembalikan node paket baru
adrPaket createPaket(Paket x) {
    adrPaket P = new elmPaket;
    P->info = x;
    P->kurir = NULL;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

// I.S. ID K belum ada di L
// F.S. K di awal L
void insertFirstKurir(ListKurir &L, adrKurir K) {
    K->next = L.first;
    L.first = K;
}

// I.S. K ada, P belum berelasi
// F.S. P di akhir list paket K
void insertLastPaket(adrKurir K, adrPaket P) {
    P->kurir = K;
    P->next = NULL;
    P->prev = K->lastPaket;
    if (K->firstPaket == NULL) {
        K->firstPaket = P;
    } else {
        K->lastPaket->next = P;
    }
    K->lastPaket = P;
}

// I.S. L terdefinisi
// F.S. alamat kurir ber-ID id, atau NULL
adrKurir cariKurir(ListKurir L, string id) {
    adrKurir K = L.first;
    while (K != NULL && K->info.id != id) {
        K = K->next;
    }
    return K;
}

// I.S. L terdefinisi
// F.S. alamat paket ber-resi resi, atau NULL
adrPaket cariPaket(ListKurir L, string resi) {
    adrKurir K = L.first;
    adrPaket hasil = NULL;
    while (K != NULL && hasil == NULL) {
        hasil = K->firstPaket;
        while (hasil != NULL && hasil->info.resi != resi) {
            hasil = hasil->next;
        }
        K = K->next;
    }
    return hasil;
}

// I.S. K dan P sembarang
// F.S. true jika P dibawa K
bool cekRelasi(adrKurir K, adrPaket P) {
    return K != NULL && P != NULL && P->kurir == K;
}

// I.S. L terdefinisi
// F.S. kurir masuk jika ID unik, true jika berhasil
bool tambahKurir(ListKurir &L, Kurir x) {
    bool boleh = x.id != "" && x.id != "-" && x.wilayah != "" && cariKurir(L, x.id) == NULL;
    if (boleh) {
        insertFirstKurir(L, createKurir(x));
    }
    return boleh;
}

// I.S. L dan root terdefinisi
// F.S. paket masuk MLL dan BST jika resi unik, true jika berhasil
bool tambahPaket(ListKurir &L, adrNode &root, string idKurir, Paket x) {
    adrKurir K = cariKurir(L, idKurir);
    // resi dicek di BST, jadi resi paket yang sudah diterima juga tidak bisa dipakai lagi
    bool boleh = K != NULL && x.resi != "" && x.berat > 0 && searchBST(root, x.resi) == NULL;
    if (boleh) {
        x.status = DIPROSES;
        insertLastPaket(K, createPaket(x));
        insertBST(root, newNode(x.resi, idKurir, DIPROSES));
    }
    return boleh;
}

// I.S. P berelasi dengan K
// F.S. P lepas dari K, belum di-delete
void lepasPaket(adrKurir K, adrPaket P) {
    if (P->prev == NULL) {
        K->firstPaket = P->next;
    } else {
        P->prev->next = P->next;
    }
    if (P->next == NULL) {
        K->lastPaket = P->prev;
    } else {
        P->next->prev = P->prev;
    }
    P->next = NULL;
    P->prev = NULL;
    P->kurir = NULL;
}

// I.S. P sembarang
// F.S. jika P ada: relasi dilepas, P dibebaskan, P = NULL
void hapusPaket(adrPaket &P) {
    if (P != NULL) {
        if (P->kurir != NULL) {
            lepasPaket(P->kurir, P);
        }
        delete P;
        P = NULL;
    }
}

// I.S. L dan root terdefinisi
// F.S. paket ber-resi resi hilang dari MLL dan BST
void hapusPaketTotal(ListKurir &L, adrNode &root, string resi) {
    adrPaket P = cariPaket(L, resi);
    hapusPaket(P);
    deleteBST(root, resi);
}

// I.S. L dan root terdefinisi
// F.S. kurir ber-ID id dan paketnya terhapus jika ada
void hapusKurir(ListKurir &L, adrNode &root, string id) {
    adrKurir K = cariKurir(L, id);
    if (K != NULL) {
        while (K->firstPaket != NULL) {
            hapusPaketTotal(L, root, K->firstPaket->info.resi);
        }
        if (L.first == K) {
            L.first = K->next;
        } else {
            adrKurir Q = L.first;
            while (Q->next != K) {
                Q = Q->next;
            }
            Q->next = K->next;
        }
        delete K;
    }
}

// I.S. K terdefinisi
// F.S. jumlah paket K
int hitungPaket(adrKurir K) {
    int n = 0;
    adrPaket P = K->firstPaket;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}

// I.S. P sembarang
// F.S. jumlah kurir pembawa P (0 atau 1)
int hitungKurirDariPaket(adrPaket P) {
    int n = 0;
    if (P != NULL && P->kurir != NULL) {
        n = 1;
    }
    return n;
}

// I.S. K terdefinisi
// F.S. total berat paket K
int totalBerat(adrKurir K) {
    int total = 0;
    adrPaket P = K->firstPaket;
    while (P != NULL) {
        total += P->info.berat;
        P = P->next;
    }
    return total;
}

// I.S. berat terdefinisi
// F.S. berat x tarif per kg
int ongkir(int berat) {
    return berat * TARIF_PER_KG;
}

// I.S. status 0, 1, atau 2
// F.S. nama status
string namaStatus(int status) {
    string s = "Diproses";
    if (status == DIKIRIM) {
        s = "Dikirim";
    } else if (status == DITERIMA) {
        s = "Diterima";
    }
    return s;
}

// I.S. L dan root terdefinisi
// F.S. jika status belum DITERIMA, status naik satu tahap di MLL dan BST; jika Diterima, paket dihapus dari kurir
bool lanjutStatus(ListKurir &L, adrNode &root, string resi) {
    adrPaket P = cariPaket(L, resi);
    adrNode N = searchBST(root, resi);
    bool berhasil = (P != NULL && N != NULL && P->info.status < DITERIMA);
    if (berhasil) {
        P->info.status++;
        N->status = P->info.status;
        if (P->info.status == DITERIMA) {
            if (P->kurir != NULL) {
                P->kurir->jumlahDiterima++;
            }
            N->idKurir = "-";   // node BST tetap ada untuk pelacakan
            hapusPaket(P);
        }
    }
    return berhasil;
}


// I.S. a dan b terdefinisi
// F.S. true jika sama tanpa melihat huruf besar/kecil
bool samaWilayah(string a, string b) {
    bool sama = a.length() == b.length();
    size_t i = 0;
    while (sama && i < a.length()) {
        char x = a[i], y = b[i];
        if (x >= 'A' && x <= 'Z') x = x - 'A' + 'a';
        if (y >= 'A' && y <= 'Z') y = y - 'A' + 'a';
        sama = x == y;
        i++;
    }
    return sama;
}

// I.S. L, root, R terdefinisi
// F.S. jika tujuan kosong dan sewilayah, semua paket pindah, BST diperbarui, riwayat dicatat
bool alihkanPaket(ListKurir &L, adrNode root, string idAsal, string idTujuan, ListRiwayat &R) {
    adrKurir asal = cariKurir(L, idAsal);
    adrKurir tujuan = cariKurir(L, idTujuan);
    bool bisa = asal != NULL && tujuan != NULL && asal != tujuan
                && asal->firstPaket != NULL && tujuan->firstPaket == NULL
                && samaWilayah(asal->info.wilayah, tujuan->info.wilayah);
    if (bisa) {
        adrRiwayat H = new elmRiwayat;
        H->idAsal = idAsal;
        H->idTujuan = idTujuan;
        H->jumlah = 0;
        H->daftarResi = "";
        H->next = NULL;
        adrPaket P = asal->firstPaket;
        while (P != NULL) {
            P->kurir = tujuan;
            adrNode N = searchBST(root, P->info.resi);
            if (N != NULL) {
                N->idKurir = idTujuan;
            }
            H->jumlah++;
            H->daftarResi += P->info.resi + " ";
            P = P->next;
        }
        tujuan->firstPaket = asal->firstPaket;
        tujuan->lastPaket = asal->lastPaket;
        asal->firstPaket = NULL;
        asal->lastPaket = NULL;
        if (R.first == NULL) {
            R.first = H;
        } else {
            R.last->next = H;
        }
        R.last = H;
    }
    return bisa;
}

// I.S. L, root, R terdefinisi
// F.S. jika resi ada pada kurir asal dan sewilayah dengan tujuan, 1 paket pindah, BST diperbarui, riwayat dicatat
bool alihkanSatuPaket(ListKurir &L, adrNode root, string idAsal, string idTujuan, string resi, ListRiwayat &R) {
    adrKurir asal = cariKurir(L, idAsal);
    adrKurir tujuan = cariKurir(L, idTujuan);
    adrPaket P = cariPaket(L, resi);
    bool bisa = asal != NULL && tujuan != NULL && asal != tujuan
                && P != NULL && cekRelasi(asal, P)
                && samaWilayah(asal->info.wilayah, tujuan->info.wilayah);
    if (bisa) {
        lepasPaket(asal, P);
        insertLastPaket(tujuan, P);

        adrNode N = searchBST(root, resi);
        if (N != NULL) {
            N->idKurir = idTujuan;
        }

        adrRiwayat H = new elmRiwayat;
        H->idAsal = idAsal;
        H->idTujuan = idTujuan;
        H->jumlah = 1;
        H->daftarResi = resi + " ";
        H->next = NULL;

        if (R.first == NULL) {
            R.first = H;
        } else {
            R.last->next = H;
        }
        R.last = H;
    }
    return bisa;
}

// I.S. P terdefinisi
// F.S. data P tercetak
void tampilPaket(adrPaket P) {
    cout << "   - " << P->info.resi << " | " << P->info.penerima << " | "
         << P->info.alamat << " | " << P->info.berat << " kg | Rp"
         << ongkir(P->info.berat) << " | " << namaStatus(P->info.status) << endl;
}

// I.S. L dan root terdefinisi
// F.S. status paket dan kurirnya tercetak (dicari lewat BST)
void lacakPaket(ListKurir L, adrNode root, string resi) {
    adrNode N = searchBST(root, resi);
    if (N == NULL) {
        cout << "Resi tidak ditemukan." << endl;
    } else if (N->idKurir == "-") {
        cout << resi << " : " << namaStatus(N->status) << " (sudah tidak di daftar kurir)" << endl;
    } else {
        adrKurir K = cariKurir(L, N->idKurir);
        adrPaket P = cariPaket(L, resi);
        if (P != NULL) {
            tampilPaket(P);
        } else {
            cout << "Detail paket tidak ditemukan di MLL." << endl;
        }
        if (K != NULL) {
            cout << "Dibawa oleh: " << K->info.id << " " << K->info.nama
                 << " (" << K->info.wilayah << ")" << endl;
        } else {
            cout << "Data kurir tidak ditemukan." << endl;
        }
    }
}


// I.S. L terdefinisi
// F.S. tiap kurir dan paketnya tercetak
void tampilKurirPaket(ListKurir L) {
    adrKurir K = L.first;
    while (K != NULL) {
        cout << K->info.id << " - " << K->info.nama << " (" << K->info.wilayah
             << "), " << hitungPaket(K) << " paket, " << totalBerat(K) << " kg" << endl;
        adrPaket P = K->firstPaket;
        while (P != NULL) {
            tampilPaket(P);
            P = P->next;
        }
        K = K->next;
    }
}

// I.S. L terdefinisi
// F.S. tiap paket dan kurirnya tercetak
void tampilPaketKurir(ListKurir L) {
    adrKurir K = L.first;
    while (K != NULL) {
        adrPaket P = K->firstPaket;
        while (P != NULL) {
            cout << P->info.resi << " -> " << K->info.id << " " << K->info.nama
                 << " (" << namaStatus(P->info.status) << ")" << endl;
            P = P->next;
        }
        K = K->next;
    }
}

// I.S. L terdefinisi
// F.S. kurir tercetak urut jumlah paket diterima
void tampilRanking(ListKurir L) {
    adrKurir K = L.first;
    while (K != NULL) {
        K->sudahDirank = false;
        K = K->next;
    }
    int rank = 1;
    bool masihAda = L.first != NULL;
    while (masihAda) {
        adrKurir maks = NULL;
        K = L.first;
        while (K != NULL) {
            if (!K->sudahDirank && (maks == NULL || K->jumlahDiterima > maks->jumlahDiterima)) {
                maks = K;
            }
            K = K->next;
        }
        if (maks != NULL) {
            cout << rank << ". " << maks->info.id << " " << maks->info.nama
                 << " : " << maks->jumlahDiterima << " paket diterima" << endl;
            maks->sudahDirank = true;
            rank++;
        } else {
            masihAda = false;
        }
    }
}

// I.S. L terdefinisi
// F.S. kurir dengan total berat terbesar tercetak (termasuk seri)
void tampilBeratTerbesar(ListKurir L) {
    int maks = 0;
    adrKurir K = L.first;
    while (K != NULL) {
        if (totalBerat(K) > maks) {
            maks = totalBerat(K);
        }
        K = K->next;
    }
    if (maks == 0) {
        cout << "Belum ada paket." << endl;
    }
    K = L.first;
    while (K != NULL && maks > 0) {
        if (totalBerat(K) == maks) {
            cout << K->info.id << " " << K->info.nama << " : " << maks << " kg" << endl;
        }
        K = K->next;
    }
}

// I.S. R terdefinisi
// F.S. riwayat pengalihan tercetak
void tampilRiwayat(ListRiwayat R) {
    adrRiwayat H = R.first;
    int no = 1;
    if (H == NULL) {
        cout << "Belum ada pengalihan." << endl;
    }
    while (H != NULL) {
        cout << no << ". " << H->idAsal << " -> " << H->idTujuan << " (" << H->jumlah
             << " paket): " << H->daftarResi << endl;
        H = H->next;
        no++;
    }
}

// I.S. L dan root kosong
// F.S. 6 kurir (K06 kosong) dan 40 paket resi unik terisi
void isiDummy(ListKurir &L, adrNode &root) {
    string nama[6] = {"Budi", "Sari", "Andi", "Dewi", "Rizky", "Fajar"};
    string wil[6] = {"Ketintang", "Wonokromo", "Gayungan", "Rungkut", "Sukolilo", "Ketintang"};
    string orang[8] = {"Ani", "Bayu", "Citra", "Dimas", "Eka", "Gita", "Hadi", "Intan"};
    for (int i = 5; i >= 0; i--) {
        Kurir k;
        k.id = "K0" + string(1, char('1' + i));
        k.nama = nama[i];
        k.wilayah = wil[i];
        tambahKurir(L, k);
    }
    // urutan diacak supaya BST tidak miring ke satu sisi
    for (int n = 0; n < 40; n++) {
        int x = (n * 17 + 20) % 40;
        int i = x / 8, j = x % 8;
        Paket p;
        p.resi = string(1, char('A' + i)) + string(1, char('1' + j));
        p.penerima = orang[j];
        p.alamat = wil[i] + " No." + string(1, char('1' + j));
        p.berat = (n % 5) + 1;
        tambahPaket(L, root, "K0" + string(1, char('1' + i)), p);
    }
}
