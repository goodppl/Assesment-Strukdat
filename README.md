Praktikum Struktur Data - Implementasi Doubly Linked List untuk Sistem Postingan Sosial

Identitas Pengumpul

Nama: Jati Christanov Dite

NIM: 103122400032

Kelas: Struktur Data

1. Kode Program

Berikut adalah kode program untuk implementasi Doubly Linked List (DLL) dalam C++ yang mensimulasikan sistem postingan sosial sederhana, dengan fitur seperti insert sorted berdasarkan ID, display postingan berdasarkan username, menampilkan postingan paling populer, dan update likes.

(Silakan ganti bahasa dan kode di bawah ini sesuai tugas Anda)

```File: header.h
#ifndef HEADER_H
#define HEADER_H

#include <iostream>
using namespace std;

#define NIL NULL
#define info(P) (P)->info
#define next(P) (P)->next
#define prev(P) (P)->prev
#define first(L) (L).first
#define last(L) (L).last

struct infotype {
    int id;
    string content;
    int likes;
    string username;
};

struct elmlist {
    infotype info;
    elmlist *next;
    elmlist *prev;
};

typedef elmlist* address;

struct List {
    address first;
    address last;
};

// deklarasi fungsi-fungsi
void createNewList(List &a);
address newElement(infotype data);
bool isEmpty(List a);
void insertLast(List &a, address p);
void insertSorted(List &a, address p);
void printList(List a);
void displayByUsername(List a, string username);
void displayMostPopular(List a);
void updateLikes(List &a, int id, bool isLike);

#endif
```

```File: subprogram.cpp
#include "header.h"
#include <iostream>
using namespace std;

address newElement (infotype data){
    address p = new elmlist;
    if (p != NIL) {
        info(p) = data;
        next(p) = NIL;
        prev(p) = NIL;
    }
    return p;
}

void createNewList(List &a){
    first(a) = NIL;
    last(a) = NIL;
}

bool isEmpty (List a){
    return first(a) == NIL && last(a) == NIL;
}

void insertLast(List &a, address p){
    if (p != NIL) {
        if (isEmpty(a)) {
            first(a) = p;
            last(a) = p;
        } else {
            prev(p) = last(a);
            next(last(a)) = p;
            last(a) = p;
        }
    }
}

void insertAfter(List &a, infotype x, address p){
    if (p != NIL) {
        address q = newElement(x);
        if (q != NIL) {
            next(q) = next(p);
            prev(q) = p;
            if (next(p) != NIL) {
                prev(next(p)) = q;
            } else {
                last(a) = q;
            }
            next(p) = q;
        }
    }
}


void deleteFirst(List &a, address p){
    if (isEmpty(a)) {
        cout << "List kosong" << endl;
    } else if (first(a) != last(a)){
        p = first(a);
        first(a) = next(p);
        prev(first(a)) = NIL;
        next(p) = NIL;
    } else {
        p = first(a);
        first(a) = NIL;
        last(a) = NIL;
    }
}


void deleteLast(List &a, address p){
    if (isEmpty(a)) {
        cout << "List kosong" << endl;
    } else if (next(first(a)) == NIL){
        p = first(a);
        first(a) = NIL;
        last(a) = NIL;
    } else {
        p = last(a);
        last(a) = prev(p);
        next(last(a)) = NIL;
        prev(p) = NIL;
    }
}

int length(List a) {
    int jml = 0;
    address p = first(a);
    while (p != NIL) {
        jml++;
        p = next(p);
    }
    return jml;
}


address findElement (List a, infotype x) {
    address Q = first(a);
    while (Q != NIL && info(Q).id != x.id) {
        Q = next(Q);
    }
    return Q;
}

void printList(List a){
    if (isEmpty(a)) {
        cout << "List kosong" << endl;
        return;
    }
    address p = first(a);
    while (p != NIL) {
        cout << "ID: " << info(p).id 
            << ", Content: " << info(p).content 
            << ", Likes: " << info(p).likes 
            << ", Username: " << info(p).username 
            << endl;
        p = next(p);
    }
}


void splitList(List a, List &b, List &c, infotype x) {
    createNewList(b);
    createNewList(c);
    address p = first(a);
    while (p != NIL) {
        address temp = p;
        p = next(p);
        next(temp) = NIL;
        prev(temp) = NIL;
        if (info(temp).id < x.id) {
            insertLast(b, temp);
        } else {
            insertLast(c, temp);
        }
    }
    first(a) = NIL;
    last(a) = NIL;
}


void splitListAlternating(List a, List &b, List &c) {
    createNewList(b);
    createNewList(c);
    address p = first(a);
    bool toB = true;
    while (p != NIL) {
        address temp = p;
        p = next(p);
        next(temp) = NIL;
        prev(temp) = NIL;
        if (toB) insertLast(b, temp);
        else insertLast(c, temp);
        toB = !toB;
    }
    first(a) = NIL;
    last(a) = NIL;
}

void insertSorted(List &a, address p) {
    if (p == NIL) return;

    if (isEmpty(a)) {
        first(a) = p;
        last(a) = p;
    } else if (info(p).id < info(first(a)).id) {
        
        next(p) = first(a);
        prev(first(a)) = p;
        first(a) = p;
    } else if (info(p).id > info(last(a)).id) {
        
        prev(p) = last(a);
        next(last(a)) = p;
        last(a) = p;
    } else {
        
        address q = first(a);
        while (q != NIL && info(q).id < info(p).id) {
            q = next(q);
        }

        
        address before = prev(q);
        next(before) = p;
        prev(p) = before;
        next(p) = q;
        prev(q) = p;
    }
}



void displayByUsername(List a, string username) {
    address p = first(a);
    bool found = false;
    while (p != NIL) {
        if (info(p).username == username) {
            cout << "ID: " << info(p).id 
            << ", Content: " << info(p).content 
            << ", Likes: " << info(p).likes << endl;
            found = true;
        }
        p = next(p);
    }
    if (!found) cout << "No posts found for username: " << username << endl;
}


void displayMostPopular(List a) {
    if (isEmpty(a)) {
        cout << "List is empty" << endl;
        return;
    }

    address p = first(a);
    address maxLike = p;
    while (p != NIL) {
        if (info(p).likes > info(maxLike).likes) {
            maxLike = p;
        }
        p = next(p);
    }

    cout << "Most popular post:" << endl;
    cout << "ID: " << info(maxLike).id 
    << ", Content: " << info(maxLike).content 
    << ", Likes: " << info(maxLike).likes 
    << ", Username: " << info(maxLike).username << endl;
}


void updateLikes(List &a, int id, bool isLike) {
    address p = first(a);
    while (p != NIL) {
        if (info(p).id == id) {
            if (isLike) info(p).likes++;
            else if (info(p).likes > 0) info(p).likes--;
            cout << "Likes updated for post ID " << id 
            << ". New likes: " << info(p).likes << endl;
            return;
        }
        p = next(p);
    }
    cout << "Post with ID " << id << " not found." << endl;
}
```

```File: main.cpp
#include "header.h"
#include <iostream>
using namespace std;

int main() {
    List posts;
    createNewList(posts);

    infotype post1 = {1, "Hello World!", 10, "user1"};
    infotype post2 = {3, "Nice day!", 5, "user2"};
    infotype post3 = {2, "Coding is fun", 20, "user1"};

    address p1 = newElement(post1);
    address p2 = newElement(post2);
    address p3 = newElement(post3);

    insertSorted(posts, p1);
    insertSorted(posts, p2);
    insertSorted(posts, p3);

    cout << "All posts:" << endl;
    printList(posts);
    cout << endl;

    cout << "Posts by user1:" << endl;
    displayByUsername(posts, "user1");
    cout << endl;

    displayMostPopular(posts);
    cout << endl;

    updateLikes(posts, 2, true); 
    updateLikes(posts, 1, false); 

    cout << "Updated posts:" << endl;
    printList(posts);

    return 0;
}
```

2. Penjelasan Kode

Berikut adalah penjelasan alur logika dari kode program di atas:

Header & Namespace: Program mengimpor library iostream untuk operasi input/output dan menggunakan std namespace. Header.h mendefinisikan struktur data Doubly Linked List (DLL) dengan node yang memiliki pointer next dan prev, serta struct infotype untuk menyimpan data postingan (id, content, likes, username).

Struct infotype: Menyimpan informasi postingan seperti ID unik, konten, jumlah likes, dan username.

Struct elmlist: Node DLL dengan info (infotype), next, dan prev.

Struct List: Menyimpan pointer first dan last untuk list.

Fungsi Utama:

- createNewList: Menginisialisasi list kosong.

- newElement: Membuat node baru dengan data infotype.

- insertSorted: Memasukkan elemen secara terurut berdasarkan ID (ascending).

- printList: Mencetak semua postingan dalam list.

- displayByUsername: Menampilkan postingan berdasarkan username tertentu.

- displayMostPopular: Menampilkan postingan dengan likes terbanyak.

- updateLikes: Menambah atau mengurangi likes pada postingan berdasarkan ID.

Fungsi main(): Membuat list, menambahkan postingan contoh, menampilkan semua, filter by username, tampilkan populer, update likes, dan tampilkan lagi.

3. Output Program

Berikut adalah hasil eksekusi program (output) ketika dijalankan.

```
All posts:
ID: 1, Content: Hello World!, Likes: 10, Username: user1
ID: 2, Content: Coding is fun, Likes: 20, Username: user1
ID: 3, Content: Nice day!, Likes: 5, Username: user2

Posts by user1:
ID: 1, Content: Hello World!, Likes: 10
ID: 2, Content: Coding is fun, Likes: 20

Most popular post:
ID: 2, Content: Coding is fun, Likes: 20, Username: user1

Likes updated for post ID 2. New likes: 21
Likes updated for post ID 1. New likes: 9

Updated posts:
ID: 1, Content: Hello World!, Likes: 9, Username: user1
ID: 2, Content: Coding is fun, Likes: 21, Username: user1
ID: 3, Content: Nice day!, Likes: 5, Username: user2
```

4. Penjelasan Lanjutan (Analisis Output)

Analisis Output

Postingan dimasukkan secara sorted berdasarkan ID: post1 (ID 1), post3 (ID 2), post2 (ID 3), sehingga urutan adalah 1,2,3.

Display by user1: Hanya postingan dengan username "user1" yang ditampilkan, yaitu ID 1 dan 2.

Most popular: Postingan dengan likes terbanyak adalah ID 2 dengan 20 likes.

Update likes: ID 2 likes +1 menjadi 21, ID 1 likes -1 menjadi 9.

Output akhir menunjukkan perubahan likes yang benar.

5. Kesimpulan

Berdasarkan implementasi dan pengujian kode di atas, dapat disimpulkan bahwa:

Doubly Linked List (DLL) efektif untuk struktur data yang memerlukan traversal dua arah, seperti dalam sistem postingan sosial.

Fungsi insertSorted memastikan postingan tersimpan terurut berdasarkan ID, memudahkan pencarian dan display.

Fitur seperti displayByUsername dan displayMostPopular menunjukkan aplikasi praktis DLL dalam filtering dan analisis data.

Program telah berhasil mensimulasikan operasi dasar sistem postingan, termasuk insert, display, dan update likes.
