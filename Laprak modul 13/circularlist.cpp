
#include "circularlist.h"

// Membuat list kosong
void createList(List &L) {
    L.first = Nil;
}

// Alokasi elemen baru
address alokasi(infotype x) {
    address P = new ElmList;

    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }

    return P;
}

// Dealokasi elemen
void dealokasi(address P) {
    if (P != Nil) {
        delete P;
    }
}

// Insert First
void insertFirst(List &L, address P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        L.first = P;
        P->next = P;
    } else {
        address Q = L.first;

        while (Q->next != L.first) {
            Q = Q->next;
        }

        P->next = L.first;
        Q->next = P;
        L.first = P;
    }
}

// Insert After
void insertAfter(List &L, address Prec, address P) {
    if (L.first == Nil || Prec == Nil || P == Nil) {
        return;
    }

    P->next = Prec->next;
    Prec->next = P;
}

// Insert Last
void insertLast(List &L, address P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        L.first = P;
        P->next = P;
    } else {
        address Q = L.first;

        while (Q->next != L.first) {
            Q = Q->next;
        }

        Q->next = P;
        P->next = L.first;
    }
}

// Delete First
void deleteFirst(List &L, address &P) {
    if (L.first == Nil) {
        P = Nil;
        return;
    }

    P = L.first;

    if (L.first->next == L.first) {
        L.first = Nil;
    } else {
        address Q = L.first;

        while (Q->next != L.first) {
            Q = Q->next;
        }

        L.first = L.first->next;
        Q->next = L.first;
    }

    P->next = Nil;
}

// Delete After
void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;

    if (L.first == Nil || Prec == Nil) {
        return;
    }

    P = Prec->next;

    // Jika hanya terdapat satu elemen
    if (P == L.first && P->next == L.first) {
        L.first = Nil;
    } else {
        Prec->next = P->next;

        // Jika elemen yang dihapus adalah first
        if (P == L.first) {
            L.first = P->next;
        }
    }

    P->next = Nil;
}

// Delete Last
void deleteLast(List &L, address &P) {
    if (L.first == Nil) {
        P = Nil;
        return;
    }

    if (L.first->next == L.first) {
        P = L.first;
        L.first = Nil;
    } else {
        address Q = L.first;

        while (Q->next->next != L.first) {
            Q = Q->next;
        }

        P = Q->next;
        Q->next = L.first;
    }

    P->next = Nil;
}

// Find Element berdasarkan NIM
address findElm(List L, infotype x) {
    if (L.first == Nil) {
        return Nil;
    }

    address P = L.first;

    do {
        if (P->info.nim == x.nim) {
            return P;
        }

        P = P->next;
    } while (P != L.first);

    return Nil;
}

// Print Info
void printInfo(List L) {
    if (L.first == Nil) {
        cout << "List kosong." << endl;
        return;
    }

    address P = L.first;

    do {
        cout << "Nama           : "
             << P->info.nama << endl;

        cout << "NIM            : "
             << P->info.nim << endl;

        cout << "Jenis Kelamin  : "
             << P->info.jenis_kelamin << endl;

        cout << "IPK            : "
             << P->info.ipk << endl;

        cout << "------------------------" << endl;

        P = P->next;
    } while (P != L.first);
}
