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
