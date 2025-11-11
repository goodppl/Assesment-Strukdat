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
