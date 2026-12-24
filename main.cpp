// I.S.: Program dijalankan, struktur MLL dan BST belum terinisialisasi
// F.S.: Program berjalan interaktif mengelola kurir, paket, dan indeks BST hingga user memilih keluar
#include <iostream>
#include <string>
#include "bst.h"
#include "mll.h"

using namespace std;

// I.S.: -
// F.S.: Menu utama aplikasi tercetak ke layar
void tampilMenu() {
    cout << "\n==========================================" << endl;
    cout << "      SISTEM PENGIRIMAN (MLL + BST)       " << endl;
    cout << "==========================================" << endl;
    cout << "1.  Tambah Kurir" << endl;
    cout << "2.  Tambah Paket ke Kurir" << endl;
    cout << "3.  Tampilkan Daftar Kurir & Paketnya" << endl;
    cout << "4.  Cari Kurir (by ID)" << endl;
    cout << "5.  Cari Paket (via MLL by Resi)" << endl;
    cout << "6.  Lacak Resi Cepat (via BST)" << endl;
    cout << "7.  Update Status Paket (Lanjut Tahap)" << endl;
    cout << "8.  Hapus Paket (dari MLL & BST)" << endl;
    cout << "9.  Hapus Kurir Beserta Paketnya" << endl;
    cout << "10. Ranking Kurir (Paket Diterima)" << endl;
    cout << "11. Kurir dengan Total Berat Terbesar" << endl;
    cout << "12. Info & Traversal BST (Resi)" << endl;
    cout << "13. Muat Data Dummy (6 Kurir, 40 Paket)" << endl;
    cout << "0.  Keluar" << endl;
    cout << "==========================================" << endl;
    cout << "Pilih menu: ";
}

// I.S.: L dan root terdefinisi (boleh kosong)
// F.S.: 6 kurir dan 40 paket resi unik ditambahkan ke L dan BST (jika belum ada)
void muatDataDummy(ListKurir &L, adrNode &root) {
    Kurir daftarKurir[6] = {
        {"K01", "Budi Santoso", "Jakarta"},
        {"K02", "Siti Rahma", "Bandung"},
        {"K03", "Andi Wijaya", "Surabaya"},
        {"K04", "Dewi Lestari", "Yogyakarta"},
        {"K05", "Rizky Pratama", "Medan"},
        {"K06", "Nadia Putri", "Semarang"}
    };

    int i = 0;
    while (i < 6) {
        if (cariKurir(L, daftarKurir[i].id) == NULL) {
            insertFirstKurir(L, createKurir(daftarKurir[i]));
        }
        i++;
    }

    int totalDummy = 40;
    int idx = 1;
    int jumlahMasuk = 0;
    while (idx <= totalDummy) {
        string kodeIdx = (idx < 10) ? ("0" + to_string(idx)) : to_string(idx);
        string resi = "RESI2026" + kodeIdx;
        int kIdx = (idx - 1) % 6;
        string idKurir = daftarKurir[kIdx].id;
        adrKurir K = cariKurir(L, idKurir);

        if (K != NULL && searchBST(root, resi) == NULL && cariPaket(L, resi) == NULL) {
            Paket p;
            p.resi = resi;
            p.penerima = "Penerima " + kodeIdx;
            p.alamat = "Jl. Merdeka No. " + to_string(idx * 3) + ", " + daftarKurir[kIdx].wilayah;
            p.berat = (idx % 5) + 1;
            p.status = (idx % 3 == 0) ? DIKIRIM : DIPROSES;

            insertLastPaket(K, createPaket(p));
            insertBST(root, newNode(p.resi, K->info.id, p.status));
            jumlahMasuk++;
        }
        idx++;
    }

    cout << "Data dummy selesai dimuat (" << jumlahMasuk << " paket baru ditambahkan)." << endl;
}

int main() {
    ListKurir L;
    adrNode root;

    createList(L);
    createBST(root);

    int pilihan = -1;
    bool jalan = true;

    while (jalan) {
        tampilMenu();
        bool inputValid = true;

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!" << endl;
            inputValid = false;
        } else {
            cin.ignore(1000, '\n');
        }

        if (inputValid) {
            if (pilihan == 1) {
                Kurir k;
                cout << "ID Kurir   : ";
                getline(cin, k.id);
                if (cariKurir(L, k.id) != NULL) {
                    cout << "Gagal: ID kurir sudah terdaftar!" << endl;
                } else {
                    cout << "Nama Kurir : ";
                    getline(cin, k.nama);
                    cout << "Wilayah    : ";
                    getline(cin, k.wilayah);
                    insertFirstKurir(L, createKurir(k));
                    cout << "Kurir berhasil ditambahkan." << endl;
                }
            } else if (pilihan == 2) {
                string idKurir;
                cout << "Masukkan ID Kurir tujuan: ";
                getline(cin, idKurir);
                adrKurir K = cariKurir(L, idKurir);
                if (K == NULL) {
                    cout << "Gagal: Kurir tidak ditemukan!" << endl;
                } else {
                    Paket p;
                    cout << "No. Resi   : ";
                    getline(cin, p.resi);
                    if (searchBST(root, p.resi) != NULL || cariPaket(L, p.resi) != NULL) {
                        cout << "Gagal: Nomor resi sudah ada!" << endl;
                    } else {
                        cout << "Penerima   : ";
                        getline(cin, p.penerima);
                        cout << "Alamat     : ";
                        getline(cin, p.alamat);
                        cout << "Berat (kg) : ";
                        if (!(cin >> p.berat) || p.berat <= 0) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Gagal: Berat harus angka positif!" << endl;
                        } else {
                            cin.ignore(1000, '\n');
                            p.status = DIPROSES;
                            insertLastPaket(K, createPaket(p));
                            insertBST(root, newNode(p.resi, K->info.id, p.status));
                            cout << "Paket berhasil ditambahkan ke kurir " << K->info.nama << "." << endl;
                        }
                    }
                }
            } else if (pilihan == 3) {
                if (L.first == NULL) {
                    cout << "Belum ada data kurir." << endl;
                } else {
                    cout << "\n--- DAFTAR KURIR & PAKET ---" << endl;
                    tampilKurirPaket(L);
                }
            } else if (pilihan == 4) {
                string idKurir;
                cout << "Masukkan ID Kurir: ";
                getline(cin, idKurir);
                adrKurir K = cariKurir(L, idKurir);
                if (K == NULL) {
                    cout << "Kurir tidak ditemukan." << endl;
                } else {
                    cout << "Ditemukan: " << K->info.id << " - " << K->info.nama
                         << " (" << K->info.wilayah << ") | "
                         << hitungPaket(K) << " paket | "
                         << totalBerat(K) << " kg" << endl;
                }
            } else if (pilihan == 5) {
                string resi;
                cout << "Masukkan No. Resi: ";
                getline(cin, resi);
                adrPaket P = cariPaket(L, resi);
                if (P == NULL) {
                    cout << "Paket tidak ditemukan di MLL." << endl;
                } else {
                    cout << "Detail Paket:" << endl;
                    tampilPaket(P);
                }
            } else if (pilihan == 6) {
                string resi;
                cout << "Masukkan No. Resi (BST): ";
                getline(cin, resi);
                adrNode n = searchBST(root, resi);
                if (n == NULL) {
                    cout << "Resi tidak ditemukan di BST." << endl;
                } else {
                    cout << "Ditemukan di BST -> Resi: " << n->resi
                         << " | ID Kurir: " << n->idKurir
                         << " | Status: " << namaStatus(n->status) << endl;
                }
            } else if (pilihan == 7) {
                string resi;
                cout << "Masukkan No. Resi yang akan diupdate statusnya: ";
                getline(cin, resi);
                adrPaket P = cariPaket(L, resi);
                if (P == NULL) {
                    cout << "Paket tidak ditemukan." << endl;
                } else {
                    if (lanjutStatus(P)) {
                        if (P->info.status == DITERIMA) {
                            adrNode n = searchBST(root, resi);
                            if (n != NULL) {
                                n->status = DITERIMA;
                            }
                            hapusPaket(P);
                            cout << "Paket berstatus Diterima: jumlahDiterima bertambah dan paket dihapus dari daftar kurir." << endl;
                        } else {
                            adrNode n = searchBST(root, resi);
                            if (n != NULL) {
                                n->status = P->info.status;
                            }
                            cout << "Status berhasil diperbarui menjadi: "
                                 << namaStatus(P->info.status) << endl;
                        }
                    } else {
                        cout << "Paket sudah berstatus Diterima (tidak bisa naik lagi)." << endl;
                    }
                }
            } else if (pilihan == 8) {
                string resi;
                cout << "Masukkan No. Resi yang akan dihapus: ";
                getline(cin, resi);
                adrPaket P = cariPaket(L, resi);
                if (P == NULL) {
                    cout << "Paket tidak ditemukan." << endl;
                } else {
                    deleteBST(root, resi);
                    hapusPaket(P);
                    cout << "Paket berhasil dihapus dari MLL dan BST." << endl;
                }
            } else if (pilihan == 9) {
                string idKurir;
                cout << "Masukkan ID Kurir yang akan dihapus: ";
                getline(cin, idKurir);
                adrKurir K = cariKurir(L, idKurir);
                if (K == NULL) {
                    cout << "Kurir tidak ditemukan." << endl;
                } else {
                    adrPaket P = K->firstPaket;
                    while (P != NULL) {
                        deleteBST(root, P->info.resi);
                        P = P->next;
                    }
                    hapusKurir(L, K);
                    cout << "Kurir beserta seluruh paketnya berhasil dihapus." << endl;
                }
            } else if (pilihan == 10) {
                cout << "\n--- RANKING KURIR ---" << endl;
                if (L.first == NULL) {
                    cout << "Belum ada data kurir." << endl;
                } else {
                    tampilRanking(L);
                }
            } else if (pilihan == 11) {
                cout << "\n--- TOTAL BERAT TERBESAR ---" << endl;
                tampilBeratTerbesar(L);
            } else if (pilihan == 12) {
                cout << "\n--- INFORMASI BST ---" << endl;
                cout << "Jumlah Node : " << jumlahNode(root) << endl;
                cout << "Tinggi BST  : " << tinggiBST(root) << endl;
                if (root != NULL) {
                    cout << "Min Resi    : " << minNode(root)->resi << endl;
                    cout << "Max Resi    : " << maxNode(root)->resi << endl;
                    cout << "InOrder     : "; inOrder(root); cout << endl;
                    cout << "PreOrder    : "; preOrder(root); cout << endl;
                    cout << "PostOrder   : "; postOrder(root); cout << endl;
                }
            } else if (pilihan == 13) {
                muatDataDummy(L, root);
            } else if (pilihan == 0) {
                cout << "Keluar dari program." << endl;
                jalan = false;
            } else {
                cout << "Pilihan tidak valid!" << endl;
            }
        }
    }

    return 0;
}