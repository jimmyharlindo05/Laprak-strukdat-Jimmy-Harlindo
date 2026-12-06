
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address first;
};

// 1. Create List
void createList(List &L);

// 2. Alokasi
address alokasi(infotype x);

// 3. Dealokasi
void dealokasi(address P);

// 4. Insert First
void insertFirst(List &L, address P);

// 5. Insert After
void insertAfter(List &L, address Prec, address P);

// 6. Insert Last
void insertLast(List &L, address P);

// 7. Delete First
void deleteFirst(List &L, address &P);

// 8. Delete After
void deleteAfter(List &L, address Prec, address &P);

// 9. Delete Last
void deleteLast(List &L, address &P);

// 10. Find Element
address findElm(List L, infotype x);

// 11. Print Info
void printInfo(List L);

#endif
