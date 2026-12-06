
#include "circularlist.h"

// Fungsi createData sesuai modul
address createData(string nama, string nim,
                   char jenis_kelamin, float ipk) {
    infotype x;
    address P;

    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;

    P = alokasi(x);

    return P;
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;

    createList(L);

    cout << "Coba insert first, last, dan after" << endl;

    // Insert First Danu
    P1 = createData("Danu", "04", 'L', 4.0);
    insertFirst(L, P1);

    // Insert Last Fahmi
    P1 = createData("Fahmi", "06", 'L', 3.45);
    insertLast(L, P1);

    // Insert First Bobi
    P1 = createData("Bobi", "02", 'L', 3.71);
    insertFirst(L, P1);

    // Insert First Ali
    P1 = createData("Ali", "01", 'L', 3.3);
    insertFirst(L, P1);

    // Insert Last Gita
    P1 = createData("Gita", "07", 'P', 3.75);
    insertLast(L, P1);

    // Insert After Gita
    x.nim = "07";
    P1 = findElm(L, x);

    P2 = createData("Cindi", "03", 'P', 3.5);
    insertAfter(L, P1, P2);

    // Insert After Bobi
    x.nim = "02";
    P1 = findElm(L, x);

    P2 = createData("Hilmi", "08", 'P', 3.3);
    insertAfter(L, P1, P2);

    // Insert After Danu
    x.nim = "04";
    P1 = findElm(L, x);

    P2 = createData("Eli", "05", 'P', 3.4);
    insertAfter(L, P1, P2);

    // Menampilkan seluruh data
    printInfo(L);

    return 0;
}
