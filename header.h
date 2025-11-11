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
