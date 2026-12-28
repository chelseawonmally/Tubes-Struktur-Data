#include <iostream>
#include <limits>
#include "mll.h"

using namespace std;

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    ListPost L;
    createListPost(L);

    int pilihan;
    do {
        cout << "\n============================================================" << endl;
        cout << "   SISTEM MANAJEMEN POSTINGAN & KOMENTAR MEDIA SOSIAL" << endl;
        cout << "============================================================" << endl;
        cout << " [1] Tambah Postingan Baru (Insert Parent)" << endl;
        cout << " [2] Tampilkan Daftar Postingan (Print Parent)" << endl;
        cout << " [3] Cari Postingan berdasarkan ID (Find Parent)" << endl;
        cout << " [4] Hapus Postingan (Delete Parent)" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << " [5] Tambah Komentar ke Postingan (Insert Child)" << endl;
        cout << " [6] Tampilkan Komentar pada Postingan (Print Child)" << endl;
        cout << " [7] Cari Komentar pada Postingan (Find Child)" << endl;
        cout << " [8] Hapus Komentar pada Postingan (Delete Child)" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << " [9] Tampilkan Semua Postingan & Komentar (Print All MLL)" << endl;
        cout << "[10] Rekapitulasi: Hitung Komentar & Postingan Terpopuler" << endl;
        cout << "[11] Muat Data Contoh Otomatis (3 Postingan & 5 Komentar)" << endl;
        cout << " [0] Keluar" << endl;
        cout << "============================================================" << endl;
        cout << "Pilih menu [0-11]: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            clearInputBuffer();
            cout << ">> Input harus berupa angka!" << endl;
            continue;
        }

        switch (pilihan) {
            case 1: {
                int id, likes;
                string caption;
                cout << "Masukkan ID Postingan (angka): ";
                cin >> id;
                if (findParent(L, id) != NULL) {
                    cout << ">> Gagal: ID Postingan " << id << " sudah digunakan!" << endl;
                    break;
                }
                clearInputBuffer();
                cout << "Masukkan Caption Postingan   : ";
                getline(cin, caption);
                cout << "Masukkan Jumlah Likes        : ";
                cin >> likes;

                adrPost P = createParent(id, caption, likes);
                insertParent(L, P);
                cout << ">> Postingan berhasil ditambahkan!" << endl;
                break;
            }
            case 2: {
                printParent(L);
                break;
            }
            case 3: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong." << endl;
                    break;
                }
                int id;
                cout << "Masukkan ID Postingan yang dicari: ";
                cin >> id;
                adrPost P = findParent(L, id);
                if (P != NULL) {
                    cout << ">> Postingan Ditemukan!" << endl;
                    cout << "   ID      : " << P->info.idPost << endl;
                    cout << "   Caption : \"" << P->info.caption << "\"" << endl;
                    cout << "   Likes   : " << P->info.jumlahLikes << endl;
                } else {
                    cout << ">> Postingan dengan ID " << id << " tidak ditemukan." << endl;
                }
                break;
            }
            case 4: {
                int id;
                cout << "Masukkan ID Postingan yang akan dihapus: ";
                cin >> id;
                deleteParent(L, id);
                break;
            }
            case 5: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong. Tambahkan postingan dulu!" << endl;
                    break;
                }
                int idPost;
                cout << "Masukkan ID Postingan tujuan: ";
                cin >> idPost;
                adrPost P = findParent(L, idPost);
                if (P == NULL) {
                    cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan." << endl;
                    break;
                }

                int idKomen, likes;
                string user, isi;
                cout << "Masukkan ID Komentar (angka): ";
                cin >> idKomen;
                if (findChild(P, idKomen) != NULL) {
                    cout << ">> Gagal: ID Komentar " << idKomen << " sudah ada di postingan ini!" << endl;
                    break;
                }
                clearInputBuffer();
                cout << "Masukkan Username           : ";
                getline(cin, user);
                cout << "Masukkan Isi Komentar       : ";
                getline(cin, isi);
                cout << "Masukkan Jumlah Likes       : ";
                cin >> likes;

                adrKomentar C = createChild(idKomen, user, isi, likes);
                insertChild(P, C);
                cout << ">> Komentar berhasil ditambahkan ke Postingan ID " << idPost << "!" << endl;
                break;
            }
            case 6: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong." << endl;
                    break;
                }
                int idPost;
                cout << "Masukkan ID Postingan: ";
                cin >> idPost;
                adrPost P = findParent(L, idPost);
                if (P == NULL) {
                    cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan." << endl;
                } else {
                    cout << "\nDaftar Komentar pada Postingan ID " << idPost
                         << " (\"" << P->info.caption << "\"):" << endl;
                    printChild(P);
                }
                break;
            }
            case 7: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong." << endl;
                    break;
                }
                int idPost, idKomen;
                cout << "Masukkan ID Postingan: ";
                cin >> idPost;
                adrPost P = findParent(L, idPost);
                if (P == NULL) {
                    cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan." << endl;
                    break;
                }
                cout << "Masukkan ID Komentar yang dicari: ";
                cin >> idKomen;
                adrKomentar C = findChild(P, idKomen);
                if (C != NULL) {
                    cout << ">> Komentar Ditemukan!" << endl;
                    cout << "   ID Komentar : " << C->info.idKomentar << endl;
                    cout << "   Username    : @" << C->info.username << endl;
                    cout << "   Isi         : \"" << C->info.isiKomentar << "\"" << endl;
                    cout << "   Likes       : " << C->info.likes << endl;
                } else {
                    cout << ">> Komentar ID " << idKomen << " tidak ditemukan pada postingan ini." << endl;
                }
                break;
            }
            case 8: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong." << endl;
                    break;
                }
                int idPost, idKomen;
                cout << "Masukkan ID Postingan: ";
                cin >> idPost;
                adrPost P = findParent(L, idPost);
                if (P == NULL) {
                    cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan." << endl;
                    break;
                }
                cout << "Masukkan ID Komentar yang akan dihapus: ";
                cin >> idKomen;
                deleteChild(P, idKomen);
                break;
            }
            case 9: {
                printAll(L);
                break;
            }
            case 10: {
                if (isEmptyPost(L)) {
                    cout << ">> Daftar postingan masih kosong." << endl;
                    break;
                }
                int idPost;
                cout << "Masukkan ID Postingan untuk menghitung total komentarnya: ";
                cin >> idPost;
                adrPost P = findParent(L, idPost);
                if (P != NULL) {
                    cout << ">> Total komentar pada Postingan ID " << idPost
                         << " adalah: " << countComments(P) << " komentar." << endl;
                } else {
                    cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan." << endl;
                }

                adrPost populer = findMostLikedPost(L);
                if (populer != NULL) {
                    cout << ">> Postingan Terpopuler: [ID: " << populer->info.idPost
                         << "] \"" << populer->info.caption << "\" dengan "
                         << populer->info.jumlahLikes << " likes." << endl;
                }
                break;
            }
            case 11: {
                initDummyData(L);
                break;
            }
            case 0: {
                cout << ">> Terima kasih! Program selesai." << endl;
                break;
            }
            default: {
                cout << ">> Pilihan tidak valid, silakan pilih 0-11." << endl;
                break;
            }
        }
    } while (pilihan != 0);

    return 0;
}
