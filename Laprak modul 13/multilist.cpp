
#include "multilist.h"


bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}


address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
        CreateListAnak(P->lanak);
    }

    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
    }

    return P;
}

void dealokasi(address P) {
    if (P != Nil) {
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

address_anak findElm(listanak L, infotypeanak X) {
    address_anak P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

bool fFindElmanak(listanak L, address_anak P) {
    address_anak Q = L.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

address findBefore(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil && Q != P) {
        Q = Q->next;
    }

    if (Q == Nil || Q == L.first) {
        return Nil;
    }

    return Q->prev;
}

address_anak findBeforeAnak(listanak L, address_anak P) {
    address_anak Q = L.first;

    while (Q != Nil && Q != P) {
        Q = Q->next;
    }

    if (Q == Nil || Q == L.first) {
        return Nil;
    }

    return Q->prev;
}


void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;

    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (!fFindElm(L, Prec)) return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;

    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P,
                     address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    if (!fFindElmanak(L, Prec)) return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }

    P = L.first;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }

    P = L.last;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec == Nil || !fFindElm(L, Prec)) return;
    if (Prec->next == Nil) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);

    if (P == Nil) return;

    while (!ListEmptyAnak(P->lanak)) {
        address_anak A;
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }

    if (P == L.first) {
        address Q;
        delFirst(L, Q);
        dealokasi(Q);
    } else if (P == L.last) {
        address Q;
        delLast(L, Q);
        dealokasi(Q);
    } else {
        address Prec = P->prev;
        address Q;
        delAfter(L, Q, Prec);
        dealokasi(Q);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }

    P = L.first;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }

    P = L.last;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P,
                  address_anak Prec) {
    P = Nil;

    if (Prec == Nil || !fFindElmanak(L, Prec)) return;
    if (Prec->next == Nil) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P == Nil) return;

    if (P == L.first) {
        address_anak Q;
        delFirstAnak(L, Q);
        dealokasiAnak(Q);
    } else if (P == L.last) {
        address_anak Q;
        delLastAnak(L, Q);
        dealokasiAnak(Q);
    } else {
        address_anak Prec = P->prev;
        address_anak Q;
        delAfterAnak(L, Q, Prec);
        dealokasiAnak(Q);
    }
}


void printInfoAnak(listanak L) {
    address_anak P = L.first;

    if (P == Nil) {
        cout << "  Tidak memiliki anak." << endl;
        return;
    }

    while (P != Nil) {
        cout << "  Anak: " << P->info << endl;
        P = P->next;
    }
}

void printInfo(listinduk L) {
    address P = L.first;

    if (P == Nil) {
        cout << "List induk kosong." << endl;
        return;
    }

    while (P != Nil) {
        cout << "Induk: " << P->info << endl;
        printInfoAnak(P->lanak);
        cout << "---------------------" << endl;
        P = P->next;
    }
}


int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

int nbListAnak(listanak L) {
    int jumlah = 0;
    address_anak P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}


void delAll(listinduk &L) {
    while (!ListEmpty(L)) {
        address P;
        delFirst(L, P);

        while (!ListEmptyAnak(P->lanak)) {
            address_anak A;
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }

        dealokasi(P);
    }
}
