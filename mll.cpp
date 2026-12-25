#include "mll.h"

void createList(ListKurir &L) {
    // I.S. sembarang  F.S. L kosong
    L.first = NULL;
}

void createRiwayat(ListRiwayat &R) {
    // I.S. sembarang  F.S. R kosong
    R.first = NULL;
    R.last = NULL;
}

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

adrPaket createPaket(Paket x) {
    adrPaket P = new elmPaket;
    P->info = x;
    P->kurir = NULL;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertFirstKurir(ListKurir &L, adrKurir K) {
    // I.S. L terdefinisi, ID K belum ada  F.S. K di awal L
    K->next = L.first;
    L.first = K;
}

void insertLastPaket(adrKurir K, adrPaket P) {
    // I.S. resi P belum ada di kurir mana pun  F.S. P di akhir list paket K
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

adrKurir cariKurir(ListKurir L, string id) {
    adrKurir K = L.first;
    while (K != NULL && K->info.id != id) {
        K = K->next;
    }
    return K;
}

adrPaket cariPaket(ListKurir L, string resi) {
    adrKurir K = L.first;
    adrPaket hasil = NULL;
    while (K != NULL && hasil == NULL) {
        adrPaket P = K->firstPaket;
        while (P != NULL && P->info.resi != resi) {
            P = P->next;
        }
        hasil = P;
        K = K->next;
    }
    return hasil;
}

bool cekRelasi(adrKurir K, adrPaket P) {
    return K != NULL && P != NULL && P->kurir == K;
}

void lepasPaket(adrKurir K, adrPaket P) {
    // I.S. P berelasi dengan K  F.S. P lepas dari K (belum di-delete)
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

void hapusPaket(adrPaket &P) {
    // I.S. P terdefinisi dan sudah dihapus dari BST  F.S. P lepas dari kurir lalu dibebaskan
    if (P != NULL) {
        if (P->kurir != NULL) {
            lepasPaket(P->kurir, P);
        }
        delete P;
        P = NULL;
    }
}

void hapusKurir(ListKurir &L, adrKurir &K) {
    // I.S. K ada di L, resi paketnya sudah dihapus dari BST
    // F.S. K beserta seluruh paketnya terhapus
    while (K->firstPaket != NULL) {
        adrPaket P = K->firstPaket;
        hapusPaket(P);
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
    K = NULL;
}

int hitungPaket(adrKurir K) {
    int n = 0;
    adrPaket P = K->firstPaket;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}

int hitungKurirDariPaket(adrPaket P) {
    int n = 0;
    if (P != NULL && P->kurir != NULL) {
        n = 1;
    }
    return n;
}

int totalBerat(adrKurir K) {
    int total = 0;
    adrPaket P = K->firstPaket;
    while (P != NULL) {
        total += P->info.berat;
        P = P->next;
    }
    return total;
}

int ongkir(adrPaket P) {
    return P->info.berat * TARIF_PER_KG;
}

string namaStatus(int status) {
    string s = "Diproses";
    if (status == DIKIRIM) {
        s = "Dikirim";
    } else if (status == DITERIMA) {
        s = "Diterima";
    }
    return s;
}

bool lanjutStatus(adrPaket P) {
    // I.S. P terdefinisi  F.S. status naik satu tahap; jika DITERIMA, jumlahDiterima naik dan paket lepas dari kurir
    bool berhasil = false;
    if (P != NULL && P->info.status < DITERIMA) {
        P->info.status++;
        if (P->info.status == DITERIMA) {
            if (P->kurir != NULL) {
                P->kurir->jumlahDiterima++;
                lepasPaket(P->kurir, P);
            }
        }
        berhasil = true;
    }
    return berhasil;
}

bool samaWilayah(string a, string b) {
    // membandingkan tanpa membedakan huruf besar/kecil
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

bool alihkanPaket(adrKurir asal, adrKurir tujuan, ListRiwayat &R) {
    // I.S. asal dan tujuan terdefinisi
    // F.S. jika tujuan kosong dan sewilayah, seluruh paket asal pindah ke tujuan
    //      dan tercatat di riwayat R
    bool bisa = asal != NULL && tujuan != NULL && asal != tujuan
                && asal->firstPaket != NULL && tujuan->firstPaket == NULL
                && samaWilayah(asal->info.wilayah, tujuan->info.wilayah);
    if (bisa) {
        adrRiwayat H = new elmRiwayat;
        H->idAsal = asal->info.id;
        H->idTujuan = tujuan->info.id;
        H->jumlah = 0;
        H->daftarResi = "";
        H->next = NULL;

        adrPaket P = asal->firstPaket;
        while (P != NULL) {
            P->kurir = tujuan;
            H->jumlah++;
            H->daftarResi += P->info.resi + " ";
            P = P->next;
        }
        // tujuan kosong: cukup pindahkan first dan last, node tidak disalin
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

void tampilPaket(adrPaket P) {
    cout << "   - " << P->info.resi << " | " << P->info.penerima << " | "
         << P->info.alamat << " | " << P->info.berat << " kg | Rp"
         << ongkir(P) << " | " << namaStatus(P->info.status) << endl;
}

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

void tampilRanking(ListKurir L) {
    // I.S. L terdefinisi  F.S. kurir tercetak dari paket diterima terbanyak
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

void tampilBeratTerbesar(ListKurir L) {
    // menampilkan semua kurir dengan total berat tertinggi (termasuk jika seri)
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
    } else {
        K = L.first;
        while (K != NULL) {
            if (totalBerat(K) == maks) {
                cout << K->info.id << " " << K->info.nama << " : " << maks << " kg" << endl;
            }
            K = K->next;
        }
    }
}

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
