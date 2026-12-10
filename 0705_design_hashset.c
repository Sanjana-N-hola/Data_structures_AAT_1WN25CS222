// LeetCode 705. Design HashSet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    bool *set;
} MyHashSet;

MyHashSet* myHashSetCreate() {
    MyHashSet* obj = malloc(sizeof(MyHashSet));

    obj->set = calloc(1000001, sizeof(bool));

    return obj;
}

void myHashSetAdd(MyHashSet* obj, int key) {
    obj->set[key] = true;
}

void myHashSetRemove(MyHashSet* obj, int key) {
    obj->set[key] = false;
}

bool myHashSetContains(MyHashSet* obj, int key) {
    return obj->set[key];
}

void myHashSetFree(MyHashSet* obj) {
    free(obj->set);
    free(obj);
}

int main(void) {
    MyHashSet* obj = myHashSetCreate();

    myHashSetAdd(obj, 1);
    myHashSetAdd(obj, 2);
    printf("%d\n", myHashSetContains(obj, 1));  // 1
    printf("%d\n", myHashSetContains(obj, 3));  // 0
    myHashSetAdd(obj, 2);
    printf("%d\n", myHashSetContains(obj, 2));  // 1
    myHashSetRemove(obj, 2);
    printf("%d\n", myHashSetContains(obj, 2));  // 0

    myHashSetFree(obj);
    return 0;
}
