#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);
    address P4 = alokasi(25);

    insertFirst(L, P1);
    insertLast(L, P2);
    insertLast(L, P3);
    insertAfter(L, P4, P2);

    insertFirstAnak(P1->lanak, alokasiAnak(101));
    insertLastAnak(P1->lanak, alokasiAnak(103));
    address_anak PA1 = findElm(P1->lanak, 101);
    insertAfterAnak(P1->lanak, alokasiAnak(102), PA1);

    insertFirstAnak(P2->lanak, alokasiAnak(201));
    insertLastAnak(P2->lanak, alokasiAnak(202));

    insertLastAnak(P3->lanak, alokasiAnak(301));

    cout << "=== Kondisi Awal Multi Linked List ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    cout << "=== Pencarian Elemen ===" << endl;
    address cariInduk = findElm(L, 20);
    if (cariInduk != Nil) {
        cout << "Induk 20 ditemukan." << endl;
        address_anak cariAnak = findElm(cariInduk->lanak, 202);
        if (cariAnak != Nil) {
            cout << "Anak 202 ditemukan pada induk 20." << endl;
        }
    }
    cout << endl;

    cout << "=== Hapus Anak 102 dari Induk 10 ===" << endl;
    delPAnak(P1->lanak, 102);
    printInfo(L);
    cout << endl;

    cout << "=== Hapus Induk 25 ===" << endl;
    delP(L, 25);
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    cout << "=== Hapus Semua Elemen (delAll) ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}