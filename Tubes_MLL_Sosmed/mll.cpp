#include "mll.h"

void createListPost(ListPost &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyPost(ListPost L) {
    return (L.first == NULL && L.last == NULL);
}

adrPost createParent(int idPost, string caption, int jumlahLikes) {
    adrPost P = new elmPost;
    P->info.idPost = idPost;
    P->info.caption = caption;
    P->info.jumlahLikes = jumlahLikes;
    P->next = NULL;
    P->prev = NULL;
    P->firstChild = NULL;
    return P;
}

void insertParent(ListPost &L, adrPost P) {
    if (isEmptyPost(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

adrPost findParent(ListPost L, int idPost) {
    adrPost P = L.first;
    while (P != NULL) {
        if (P->info.idPost == idPost) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteAllChild(adrPost P) {
    if (P == NULL) return;
    adrKomentar C = P->firstChild;
    while (C != NULL) {
        adrKomentar temp = C;
        C = C->next;
        delete temp;
    }
    P->firstChild = NULL;
}

void deleteParent(ListPost &L, int idPost) {
    if (isEmptyPost(L)) {
        cout << ">> Daftar postingan masih kosong!" << endl;
        return;
    }

    adrPost P = findParent(L, idPost);
    if (P == NULL) {
        cout << ">> Postingan dengan ID " << idPost << " tidak ditemukan!" << endl;
        return;
    }

    deleteAllChild(P);

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
        P->next = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
        P->prev = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = NULL;
        P->prev = NULL;
    }

    delete P;
    cout << ">> Postingan ID " << idPost << " beserta seluruh komentarnya berhasil dihapus." << endl;
}

void printParent(ListPost L) {
    if (isEmptyPost(L)) {
        cout << ">> Daftar postingan masih kosong." << endl;
        return;
    }

    cout << "\n================ DAFTAR POSTINGAN ================" << endl;
    adrPost P = L.first;
    while (P != NULL) {
        cout << "[ID: " << P->info.idPost << "] | Likes: " << P->info.jumlahLikes
             << " | Caption: \"" << P->info.caption << "\"" << endl;
        P = P->next;
    }
    cout << "==================================================" << endl;
}

adrKomentar createChild(int idKomentar, string username, string isiKomentar, int likes) {
    adrKomentar C = new elmKomentar;
    C->info.idKomentar = idKomentar;
    C->info.username = username;
    C->info.isiKomentar = isiKomentar;
    C->info.likes = likes;
    C->next = NULL;
    return C;
}

void insertChild(adrPost P, adrKomentar C) {
    if (P == NULL) return;
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrKomentar Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrKomentar findChild(adrPost P, int idKomentar) {
    if (P == NULL) return NULL;
    adrKomentar C = P->firstChild;
    while (C != NULL) {
        if (C->info.idKomentar == idKomentar) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

void deleteChild(adrPost P, int idKomentar) {
    if (P == NULL) {
        cout << ">> Postingan tidak valid." << endl;
        return;
    }
    if (P->firstChild == NULL) {
        cout << ">> Postingan ini belum memiliki komentar." << endl;
        return;
    }

    adrKomentar C = P->firstChild;
    adrKomentar prevC = NULL;

    while (C != NULL && C->info.idKomentar != idKomentar) {
        prevC = C;
        C = C->next;
    }

    if (C == NULL) {
        cout << ">> Komentar dengan ID " << idKomentar << " tidak ditemukan pada postingan ini." << endl;
        return;
    }

    if (C == P->firstChild) {
        P->firstChild = C->next;
    } else {
        prevC->next = C->next;
    }

    C->next = NULL;
    delete C;
    cout << ">> Komentar ID " << idKomentar << " berhasil dihapus." << endl;
}

void printChild(adrPost P) {
    if (P == NULL) return;
    if (P->firstChild == NULL) {
        cout << "   (Belum ada komentar pada postingan ini)" << endl;
        return;
    }

    adrKomentar C = P->firstChild;
    while (C != NULL) {
        cout << "   -> [ID: " << C->info.idKomentar << "] @" << C->info.username
             << " : \"" << C->info.isiKomentar << "\" (Likes: " << C->info.likes << ")" << endl;
        C = C->next;
    }
}

void printAll(ListPost L) {
    if (isEmptyPost(L)) {
        cout << ">> Belum ada data postingan tersimpan." << endl;
        return;
    }

    cout << "\n================ DAFTAR SELURUH POSTINGAN & KOMENTAR ================" << endl;
    adrPost P = L.first;
    while (P != NULL) {
        cout << "\n[POST ID: " << P->info.idPost << "] | Likes: " << P->info.jumlahLikes << endl;
        cout << "Caption : \"" << P->info.caption << "\"" << endl;
        cout << "Daftar Komentar:" << endl;
        printChild(P);
        cout << "---------------------------------------------------------------------" << endl;
        P = P->next;
    }
}

int countComments(adrPost P) {
    if (P == NULL) return 0;
    int total = 0;
    adrKomentar C = P->firstChild;
    while (C != NULL) {
        total++;
        C = C->next;
    }
    return total;
}

adrPost findMostLikedPost(ListPost L) {
    if (isEmptyPost(L)) return NULL;
    adrPost maxP = L.first;
    adrPost P = L.first->next;
    while (P != NULL) {
        if (P->info.jumlahLikes > maxP->info.jumlahLikes) {
            maxP = P;
        }
        P = P->next;
    }
    return maxP;
}

void initDummyData(ListPost &L) {
    if (findParent(L, 101) != NULL) {
        cout << ">> Data contoh sudah pernah dimuat sebelumnya!" << endl;
        return;
    }

    adrPost p1 = createParent(101, "Halo dunia! Hari pertama belajar Struktur Data", 120);
    adrPost p2 = createParent(102, "Ngoding C++ Multi Linked List itu seru", 45);
    adrPost p3 = createParent(103, "Persiapan presentasi Tugas Besar", 230);

    insertParent(L, p1);
    insertParent(L, p2);
    insertParent(L, p3);

    insertChild(p1, createChild(1, "andi", "Keren kak, semangat!", 5));
    insertChild(p1, createChild(2, "budi", "Mantap infonya!", 2));
    insertChild(p3, createChild(3, "citra", "Semangat kelompoknya!", 9));
    insertChild(p3, createChild(4, "deni", "Ditunggu demonya!", 4));
    insertChild(p3, createChild(5, "eka", "Gas terus!", 7));

    cout << ">> Berhasil memuat 3 Postingan dan 5 Komentar contoh!" << endl;
}
