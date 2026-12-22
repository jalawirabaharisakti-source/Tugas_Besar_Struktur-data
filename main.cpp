#include <iostream>
#include <string>
#include <limits>
#include "bst.h"
#include "mll.h"

using namespace std;

// ==================== FUNGSI BANTU ====================

void bersihkanInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void tampilMenu() {
    cout << "\n========================================\n";
    cout << "     SISTEM PENUGASAN DAN PELACAKAN\n";
    cout << "              PAKET KURIR\n";
    cout << "========================================\n";
    cout << "1. Tambah Kurir\n";
    cout << "2. Tambah Paket\n";
    cout << "3. Cari Kurir\n";
    cout << "4. Lacak Paket (BST)\n";
    cout << "5. Update Status Paket\n";
    cout << "6. Tampilkan Kurir dan Paket\n";
    cout << "7. Tampilkan Paket dan Kurir\n";
    cout << "8. Alihkan Paket Kurir\n";
    cout << "9. Hapus Paket\n";
    cout << "10. Ranking Kurir\n";
    cout << "11. Kurir dengan Berat Terbesar\n";
    cout << "12. Riwayat Pengalihan Paket\n";
    cout << "13. Traversal BST\n";
    cout << "14. Informasi BST\n";
    cout << "0. Keluar\n";
    cout << "========================================\n";
    cout << "Pilih menu: ";
}

// Menyinkronkan data BST dengan MLL
void sinkronBST(adrNode root, ListKurir L) {
    if (root != NULL) {
        sinkronBST(root->left, L);

        adrPaket P = cariPaket(L, root->resi);

        if (P != NULL) {
            root->status = P->info.status - 1;

            if (P->kurir != NULL) {
                root->idKurir = P->kurir->info.id;
            } else {
                root->idKurir = "-";
            }
        }

        sinkronBST(root->right, L);
    }
}

// ==================== MAIN PROGRAM ====================

int main() {
    ListKurir L;
    ListRiwayat R;
    adrNode root;

    createList(L);
    createRiwayat(R);
    createBST(root);

    int pilihan;

    do {
        tampilMenu();

        if (!(cin >> pilihan)) {
            cin.clear();
            bersihkanInput();
            cout << "Input tidak valid!\n";
            continue;
        }

        bersihkanInput();

        switch (pilihan) {

        // ================= TAMBAH KURIR =================
        case 1: {
            Kurir K;

            cout << "\n=== Tambah Kurir ===\n";
            cout << "Masukkan ID Kurir : ";
            getline(cin, K.id);

            if (cariKurir(L, K.id) != NULL) {
                cout << "ID kurir sudah terdaftar!\n";
                break;
            }

            cout << "Masukkan Nama Kurir : ";
            getline(cin, K.nama);

            cout << "Masukkan Wilayah : ";
            getline(cin, K.wilayah);

            adrKurir baru = createKurir(K);
            insertFirstKurir(L, baru);

            cout << "Kurir berhasil ditambahkan!\n";
            break;
        }

        // ================= TAMBAH PAKET =================
        case 2: {
            Paket P;
            string id;

            cout << "\n=== Tambah Paket ===\n";
            cout << "Masukkan ID Kurir : ";
            getline(cin, id);

            adrKurir K = cariKurir(L, id);

            if (K == NULL) {
                cout << "Kurir tidak ditemukan!\n";
                break;
            }

            cout << "Masukkan Nomor Resi : ";
            getline(cin, P.resi);

            if (searchBST(root, P.resi) != NULL) {
                cout << "Nomor resi sudah terdaftar!\n";
                break;
            }

            cout << "Masukkan Nama Penerima : ";
            getline(cin, P.penerima);

            cout << "Masukkan Alamat : ";
            getline(cin, P.alamat);

            cout << "Masukkan Berat Paket (kg) : ";
            if (!(cin >> P.berat) || P.berat <= 0) {
                cin.clear();
                bersihkanInput();
                cout << "Berat paket tidak valid!\n";
                break;
            }

            bersihkanInput();

            P.status = DIPROSES;

            // Insert ke Multi Linked List
            adrPaket paketBaru = createPaket(P);
            insertLastPaket(K, paketBaru);

            // Insert ke Binary Search Tree
            adrNode nodeBaru = newNode(P.resi, K->info.id, 0);
            insertBST(root, nodeBaru);

            cout << "Paket berhasil ditambahkan!\n";
            cout << "Ongkir : Rp" << ongkir(paketBaru) << endl;

            break;
        }

        // ================= CARI KURIR =================
        case 3: {
            string id;

            cout << "\n=== Cari Kurir ===\n";
            cout << "Masukkan ID Kurir : ";
            getline(cin, id);

            adrKurir K = cariKurir(L, id);

            if (K != NULL) {
                cout << "\nID Kurir     : " << K->info.id;
                cout << "\nNama Kurir   : " << K->info.nama;
                cout << "\nWilayah      : " << K->info.wilayah;
                cout << "\nJumlah Paket : " << hitungPaket(K);
                cout << "\nTotal Berat  : " << totalBerat(K)
                     << " kg\n";
            } else {
                cout << "Kurir tidak ditemukan!\n";
            }

            break;
        }

        // ================= PELACAKAN BST =================
        case 4: {
            string resi;

            cout << "\n=== Pelacakan Paket ===\n";
            cout << "Masukkan Nomor Resi : ";
            getline(cin, resi);

            adrNode hasil = searchBST(root, resi);

            if (hasil != NULL) {
                cout << "\nResi      : " << hasil->resi;
                cout << "\nID Kurir  : " << hasil->idKurir;
                cout << "\nStatus    : "
                     << namaStatus(hasil->status + 1) << endl;

                adrPaket P = cariPaket(L, resi);

                if (P != NULL) {
                    cout << "\nDetail Paket:\n";
                    tampilPaket(P);
                }
            } else {
                cout << "Nomor resi tidak ditemukan!\n";
            }

            break;
        }

        // ================= UPDATE STATUS =================
        case 5: {
            string resi;

            cout << "\n=== Update Status Paket ===\n";
            cout << "Masukkan Nomor Resi : ";
            getline(cin, resi);

            adrPaket P = cariPaket(L, resi);

            if (P == NULL) {
                cout << "Paket tidak ditemukan!\n";
                break;
            }

            cout << "Status sebelumnya : "
                 << namaStatus(P->info.status) << endl;

            if (lanjutStatus(P)) {
                sinkronBST(root, L);

                cout << "Status berhasil diperbarui!\n";
                cout << "Status sekarang : "
                     << namaStatus(P->info.status) << endl;
            } else {
                cout << "Paket sudah diterima!\n";
            }

            break;
        }

        // ================= TAMPIL KURIR =================
        case 6: {
            cout << "\n=== Data Kurir dan Paket ===\n";
            tampilKurirPaket(L);
            break;
        }

        // ================= TAMPIL PAKET =================
        case 7: {
            cout << "\n=== Data Paket dan Kurir ===\n";
            tampilPaketKurir(L);
            break;
        }

        // ================= ALIHKAN PAKET =================
        case 8: {
            string idAsal, idTujuan;

            cout << "\n=== Pengalihan Paket ===\n";
            cout << "Masukkan ID Kurir Asal : ";
            getline(cin, idAsal);

            cout << "Masukkan ID Kurir Tujuan : ";
            getline(cin, idTujuan);

            adrKurir asal = cariKurir(L, idAsal);
            adrKurir tujuan = cariKurir(L, idTujuan);

            if (asal == NULL || tujuan == NULL) {
                cout << "Kurir tidak ditemukan!\n";
                break;
            }

            if (asal == tujuan) {
                cout << "Kurir asal dan tujuan tidak boleh sama!\n";
                break;
            }

            if (alihkanPaket(asal, tujuan, R)) {
                sinkronBST(root, L);
                cout << "Pengalihan paket berhasil!\n";
            } else {
                cout << "Pengalihan gagal!\n";
                cout << "Wilayah harus sama dan kurir tujuan kosong.\n";
            }

            break;
        }

        // ================= HAPUS PAKET =================
        case 9: {
            string resi;

            cout << "\n=== Hapus Paket ===\n";
            cout << "Masukkan Nomor Resi : ";
            getline(cin, resi);

            adrPaket P = cariPaket(L, resi);

            if (P == NULL) {
                cout << "Paket tidak ditemukan!\n";
                break;
            }

            hapusPaket(P);
            deleteBST(root, resi);

            cout << "Paket berhasil dihapus!\n";
            break;
        }

        // ================= RANKING KURIR =================
        case 10: {
            cout << "\n=== Ranking Kurir ===\n";
            tampilRanking(L);
            break;
        }

        // ================= BERAT TERBESAR =================
        case 11: {
            cout << "\n=== Kurir Berat Terbesar ===\n";
            tampilBeratTerbesar(L);
            break;
        }

        // ================= RIWAYAT =================
        case 12: {
            cout << "\n=== Riwayat Pengalihan ===\n";
            tampilRiwayat(R);
            break;
        }

        // ================= TRAVERSAL BST =================
        case 13: {
            if (root == NULL) {
                cout << "BST masih kosong!\n";
                break;
            }

            cout << "\n=== Traversal BST ===\n";

            cout << "\nIn-Order   : ";
            inOrder(root);

            cout << "\nPre-Order  : ";
            preOrder(root);

            cout << "\nPost-Order : ";
            postOrder(root);

            cout << endl;
            break;
        }

        // ================= INFORMASI BST =================
        case 14: {
            cout << "\n=== Informasi BST ===\n";
            cout << "Jumlah Node : " << jumlahNode(root) << endl;
            cout << "Tinggi BST  : " << tinggiBST(root) << endl;

            if (root != NULL) {
                cout << "Resi Terkecil : "
                     << minNode(root)->resi << endl;

                cout << "Resi Terbesar : "
                     << maxNode(root)->resi << endl;
            }

            break;
        }

        case 0:
            cout << "Program selesai. Terima kasih!\n";
            break;

        default:
            cout << "Pilihan menu tidak valid!\n";
        }

    } while (pilihan != 0);

    // Menghapus seluruh data sebelum program berakhir
    while (root != NULL) {
        string resi = root->resi;
        deleteBST(root, resi);
    }

    while (L.first != NULL) {
        adrKurir K = L.first;
        hapusKurir(L, K);
    }

    while (R.first != NULL) {
        adrRiwayat temp = R.first;
        R.first = R.first->next;
        delete temp;
    }

    R.last = NULL;

    return 0;
}