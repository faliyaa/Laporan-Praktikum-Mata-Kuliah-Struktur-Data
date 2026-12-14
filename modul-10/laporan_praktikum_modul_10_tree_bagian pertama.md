# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>
<p align="center">Adhara Faliya Utanti - 109082500033</p>

## Dasar Teori
Berbeda dengan struktur data linear seperti linked list, stack, dan queue yang datanya tersusun berurutan satu jalur, **Tree (pohon)** merupakan struktur data non-linear yang merepresentasikan hubungan hierarkis antar elemen [1][3]. Secara formal, tree digambarkan sebagai graph tak berarah yang terhubung dan tidak mengandung sirkuit (siklus), di mana terdapat satu simpul paling atas tanpa pendahulu yang disebut akar (*root*), sedangkan simpul-simpul lainnya masing-masing hanya memiliki satu simpul induk (*parent*) [1][4].

Dalam pemrograman struktur data, implementasi operasi pada tree hampir selalu memanfaatkan konsep **fungsi rekursif**, yaitu subprogram yang memanggil dirinya sendiri secara berulang hingga mencapai kondisi berhenti (*base case*) [1][2]. Pendekatan rekursif membuat penelusuran cabang-cabang pohon yang bercabang dua ke kiri dan ke kanan menjadi jauh lebih ringkas dan mudah dibaca dibandingkan cara iteratif biasa [2].

### A. Konsep Rekursif dalam Pemrograman<br/>
Agar fungsi rekursif tidak berjalan tanpa henti (*infinite recursion*), struktur logikanya harus memenuhi dua kriteria utama [1][2]:

#### 1. Base Case (Kondisi Berhenti)
Merupakan kondisi khusus yang menghentikan pemanggilan diri sendiri dan langsung mengembalikan nilai tertentu, misalnya saat parameter bernilai `0` pada perhitungan pangkat atau saat pointer node bernilai `Nil` pada penelusuran tree [1].

#### 2. Recursive Case (Pemanggilan Diri Sendiri)
Bagian logika yang memanggil kembali fungsi tersebut dengan perubahan nilai parameter yang makin mendekati *base case*, contohnya memanggil `pangkat_2(x - 1)` atau menelusuri `root->left` dan `root->right` [1][3].

#### 3. Kelebihan dan Kekurangan Rekursif
Rekursif unggul dalam menyederhanakan kode untuk masalah yang berpola berulang seperti traversal tree [1]. Namun di sisi lain, setiap pemanggilan fungsi membutuhkan alokasi memori tambahan di *call stack* untuk menyimpan *activation record* dan variabel lokal hingga fungsi selesai dieksekusi [1][3].

### B. Binary Search Tree (BST) dan Traversal<br/>
**Binary Tree** adalah jenis tree di mana setiap simpul maksimal hanya boleh memiliki dua anak, yaitu anak kiri (*left child*) dan anak kanan (*right child*) [1][4]. Salah satu bentuk khusus yang paling sering dipakai untuk pencarian data adalah **Binary Search Tree (BST)** [3][4].

#### 1. Aturan Penyisipan dan Pencarian BST
Pada Binary Search Tree, penempatan data diatur secara terurut: seluruh nilai pada *left subtree* harus lebih kecil daripada nilai *parent*-nya, sedangkan seluruh nilai pada *right subtree* harus lebih besar daripada nilai *parent*-nya [1][4]. Aturan ini membuat proses pencarian data bisa langsung memangkas setengah area pencarian di setiap langkah [3].

#### 2. Penghapusan Node dan Nilai Ekstrem (Most-Left & Most-Right)
Karena terurut, simpul paling kiri dari root (**Most-Left**) selalu menyimpan nilai terkecil di dalam tree, sedangkan simpul paling kanan (**Most-Right**) selalu menyimpan nilai terbesar [1]. Sementara itu, saat menghapus node pada BST ada tiga kemungkinan kondisi: menghapus daun (*leaf*) langsung didealokasi, menghapus node dengan satu anak langsung digantikan anaknya, dan menghapus node dengan dua anak digantikan oleh *successor* (node terkecil pada *right subtree* / *most-left* kanan) agar struktur BST tetap terurut [1][4].

#### 3. Metode Traversal pada Binary Tree
Traversal adalah proses mengunjungi seluruh simpul di dalam tree tepat satu kali dengan urutan tertentu [1][3]:
- **Pre-order (Root - Left - Right):** Cetak data simpul saat ini lebih dulu, lalu telusuri cabang kiri, dan terakhir cabang kanan [1].
- **In-order (Left - Root - Right):** Telusuri cabang kiri sampai mentok, cetak data simpul saat ini, lalu telusuri cabang kanan. Pada BST, hasil *in-order* selalu menghasilkan deretan angka yang terurut dari kecil ke besar [1][4].
- **Post-order (Left - Right - Root):** Telusuri cabang kiri dan cabang kanan terlebih dulu, baru cetak data simpul induknya di akhir [1].

## Guided 

### 1. Guided 1 - Implementasi Fungsi Rekursif (Pangkat 2)

#### [Header - rekursif.h]
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```
File header `rekursif.h` ini isinya cukup singkat, hanya mendeklarasikan prototipe fungsi `pangkat_2` dengan satu parameter bertipe `int` beserta *include guard* supaya tidak terjadi pendefinisian ganda saat dikompilasi bersama file lain.

#### [Source - rekursif.cpp]
```C++
#include "rekursif.h"

// implementasi fungsi rekrusif pangkat 2.
int pangkat_2(int x) {
    // kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }// Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x -1);
    }
}
```
Di file `rekursif.cpp` ini dituliskan cara kerja fungsi `pangkat_2` secara rekursif. Kalau nilai `x` sudah menyentuh `0` (*base case*), fungsi langsung mengembalikan angka `1` karena $2^0 = 1$. Selama `x` masih lebih besar dari `0`, fungsi akan mengalikan `2` dengan hasil pemanggilan dirinya sendiri dengan nilai `x - 1` sampai akhirnya menyentuh kondisi berhenti tadi.

#### [Main - main.cpp]
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
File `main.cpp` berfungsi sebagai tampilan utama untuk meminta input bilangan bulat `x` dari pengguna. Di sini ada pengecekan validasi sederhana: kalau pengguna memasukkan angka negatif, program akan menolak karena fungsi rekursif kita hanya menangani pangkat non-negatif. Jika `x >= 0`, program langsung memanggil `pangkat_2(x)` dan menampilkan hasilnya ke layar.

---

### 2. Guided 2 - Implementasi ADT Binary Search Tree (BST)

#### [Header - bst.h]
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST {
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```
File `bst.h` mendefinisikan struktur dasar Binary Search Tree menggunakan pointer. Setiap simpul direpresentasikan oleh `struct BST` yang menyimpan nilai integer `angka` beserta dua pointer penunjuk anak, yaitu `left` dan `right`. Selain itu, didaftarkan juga berbagai prototipe operasi lengkap untuk mengelola tree, mulai dari penyisipan node, pencarian detail relasi node, penghapusan satu node maupun seluruh tree, tiga jenis traversal, hingga perhitungan ukuran (*size*) dan tinggi (*height*) pohon.

#### [Source - bst.cpp]
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```
File `bst.cpp` berisi implementasi lengkap dari seluruh operasi BST. Pada `insertNode`, data baru dibandingkan dengan simpul yang sedang dikunjungi: kalau lebih kecil diarahkan rekursif ke `tree->left`, dan kalau lebih besar ke `tree->right` sampai menemukan posisi `Nil`. Fungsi `searchByData` tidak cuma mencari apakah angkanya ada, tapi juga melacak dan menampilkan siapa `parent`, `sibling` (saudara satu induk), serta anak kiri dan kanannya. Untuk penghapusan data di `deleteNode`, sudah ditangani empat kondisi lengkap termasuk saat simpul memiliki dua anak dengan mengambil nilai terkecil dari subtree kanan (`mostLeft(tree->right)`) sebagai penggantinya. Selain itu, fungsi `size` menghitung total seluruh simpul secara rekursif, sedangkan `height` menghitung kedalaman level terpanjang dengan nilai `-1` ketika tree masih kosong.

#### [Main - main.cpp]
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
File `main.cpp` menyediakan antarmuka menu interaktif berbasis `do-while` dan `switch-case` sehingga pengguna bisa menguji langsung semua operasi BST secara dinamis, mulai dari menambah angka baru, menghapus node tertentu, mencari silsilah sebuah node, melihat hasil urutan traversal, sampai menghapus keseluruhan isi pohon sebelum keluar dari program.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked List di dalam file `bstree.h`, implementasinya pada `bstree.cpp`, dan uji coba pada `main.cpp`.

#### [Header - bstree.h]
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

#### [Source - bstree.cpp]
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

#### [Main - main.cpp]
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```

### Output Unguided 1 :
![Screenshot Output Unguided 1_1](https://github.com/faliyaa/Laporan-Praktikum-Mata-Kuliah-Struktur-Data/blob/main/modul-10/output/Output-Unguided-1.png)

Pada Unguided 1 ini kita membangun ADT Binary Search Tree dari awal sesuai spesifikasi soal. Di file `bstree.h`, setiap simpul didefinisikan menggunakan `struct Node` dengan atribut `info` bertipe `infotype` (`int`) serta dua pointer `left` dan `right`. Di dalam `bstree.cpp`, fungsi `alokasi` bertugas memesan memori node baru dan mengatur kedua pointer anaknya ke `Nil`. Saat `insertNode` dipanggil di `main.cpp`, perhatikan bahwa angka `6` dimasukkan dua kali, namun karena kondisi percabangan hanya mengecek `x < root->info` dan `x > root->info`, data duplikat otomatis diabaikan sehingga tidak ada nilai ganda di dalam BST. Ketika `printInorder` dijalankan (kiri - tengah - kanan), program mencetak deretan angka `1 - 2 - 3 - 4 - 5 - 6 - 7 -` secara terurut naik.

---

### 2. Buatlah fungsi untuk menghitung jumlah node (`hitungJumlahNode`), total info (`hitungTotalInfo`), dan kedalaman maksimal (`hitungKedalaman`) pada Binary Search Tree.

#### [Header - bstree.h]
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```

#### [Source - bstree.cpp]
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return 0;
    } else {
        return root->info + hitungTotalInfo(root->left, start) + hitungTotalInfo(root->right, start);
    }
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}
```

#### [Main - main.cpp]
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
```

### Output Unguided 2 :
![Screenshot Output Unguided 2_1](https://github.com/faliyaa/Laporan-Praktikum-Mata-Kuliah-Struktur-Data/blob/main/modul-10/output/Output-Unguided-2.png)

Pada Unguided 2 kita menambahkan tiga fungsi rekursif ke dalam ADT BST sebelumnya. Fungsi `hitungJumlahNode` bekerja dengan cara menghitung `1` untuk simpul yang sedang aktif lalu menjumlahkannya dengan total simpul di cabang kiri dan kanan, sehingga dari data input `1` sampai `7` diperoleh jumlah node sebanyak `7`. Fungsi `hitungTotalInfo` memakai pola rekursif yang mirip, bedanya nilai yang dijumlahkan adalah `root->info` dari setiap node sehingga menghasilkan total `28` ($1+2+3+4+5+6+7$). Sementara itu, pada `hitungKedalaman`, parameter `start` dimulai dari `0` dan terus bertambah `+ 1` setiap kali turun satu tingkat ke anak kiri maupun kanan, lalu membandingkan cabang mana yang paling panjang. Karena urutan penyisipan dimulai dari `1` sebagai root hingga membentuk lintasan terpanjang `1 -> 2 -> 6 -> 4 -> 5` (atau `1 -> 2 -> 6 -> 4 -> 3`), kedalaman maksimal yang dihasilkan adalah `5`.

---

### 3. Print tree secara pre-order dan post-order berdasarkan ilustrasi tree pada modul.

#### [Header - bstree.h]
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### [Source - bstree.cpp]
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

#### [Main - main.cpp]
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :
![Screenshot Output Unguided 3_1](https://github.com/faliyaa/Laporan-Praktikum-Mata-Kuliah-Struktur-Data/blob/main/modul-10/output/Output-Unguided-3.png)

Untuk Unguided 3 ini kita membentuk pohon sesuai ilustrasi Gambar 10-18 di modul, di mana simpul `6` menjadi *root*, lalu memiliki anak kiri `4` (yang bercabang ke `2` dan `5`, dan `2` bercabang lagi ke `1` dan `3`) serta anak kanan `7`. Supaya bentuk pohonnya persis seperti gambar tersebut, urutan `insertNode` di `main.cpp` dimulai dari `6`, kemudian `4`, `7`, `2`, `5`, `1`, dan `3`. Di dalam `bstree.cpp` ditambahkan prosedur `printPreorder` yang mencetak simpul induk terlebih dahulu sebelum turun ke cabang kiri dan kanan (`6 - 4 - 2 - 1 - 3 - 5 - 7 -`), serta `printPostorder` yang menelusuri seluruh cabang kiri dan kanan hingga ke daun sebelum mencetak simpul induknya (`1 - 3 - 2 - 5 - 4 - 7 - 6 -`).

## Kesimpulan
Dari praktikum Modul 10 mengenai Tree dan Rekursif ini, dapat disimpulkan bahwa struktur data Tree sangat efektif untuk menyimpan data yang bersifat hierarkis, khususnya Binary Search Tree (BST) yang menyusun elemen secara terurut berdasarkan perbandingan nilai lebih kecil di cabang kiri dan lebih besar di cabang kanan. Penggunaan fungsi rekursif terbukti mempermudah penulisan algoritma pada BST—mulai dari proses penyisipan, pencarian, penghapusan, perhitungan jumlah serta kedalaman simpul, hingga penelusuran data (*traversal*). Selain itu, perbedaan urutan cetak pada traversal menghasilkan keluaran yang berbeda sesuai kebutuhan: *Pre-order* berguna untuk menyalin struktur pohon dari root, *In-order* menghasilkan data yang sudah terurut menaik, dan *Post-order* cocok digunakan saat ingin memproses atau menghapus simpul dari bagian daun terlebih dahulu menuju root.

## Referensi
[1] Triase. (2020). *Diktat Edisi Revisi: Struktur Data*. Medan: Universitas Islam Negeri Sumatera Utara Medan.
<br>[2] Indahyati, Uce., & Rahmawati, Yunianita. (2020). *Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++*. Sidoarjo: Umsida Press. https://doi.org/10.21070/2020/978-623-6833-67-4
<br>[3] Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). Cambridge, MA: MIT Press.
<br>[4] Goodrich, M. T., Tamassia, R., & Mount, D. M. (2011). *Data Structures and Algorithms in C++* (2nd ed.). Hoboken, NJ: John Wiley & Sons.
