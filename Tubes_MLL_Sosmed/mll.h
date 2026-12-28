#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypePost {
    int idPost;
    string caption;
    int jumlahLikes;
};

struct infotypeKomentar {
    int idKomentar;
    string username;
    string isiKomentar;
    int likes;
};

typedef struct elmPost *adrPost;
typedef struct elmKomentar *adrKomentar;

struct elmKomentar {
    infotypeKomentar info;
    adrKomentar next;
};

struct elmPost {
    infotypePost info;
    adrPost next;
    adrPost prev;
    adrKomentar firstChild;
};

struct ListPost {
    adrPost first;
    adrPost last;
};

void createListPost(ListPost &L);
bool isEmptyPost(ListPost L);

adrPost createParent(int idPost, string caption, int jumlahLikes);
void insertParent(ListPost &L, adrPost P);
void deleteParent(ListPost &L, int idPost);
adrPost findParent(ListPost L, int idPost);
void printParent(ListPost L);

adrKomentar createChild(int idKomentar, string username, string isiKomentar, int likes);
void insertChild(adrPost P, adrKomentar C);
void deleteChild(adrPost P, int idKomentar);
adrKomentar findChild(adrPost P, int idKomentar);
void printChild(adrPost P);
void deleteAllChild(adrPost P);

void printAll(ListPost L);

int countComments(adrPost P);
adrPost findMostLikedPost(ListPost L);

void initDummyData(ListPost &L);

#endif
