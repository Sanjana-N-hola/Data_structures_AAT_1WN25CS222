// LeetCode 895. Maximum Frequency Stack
#include <stdio.h>
#include <stdlib.h>

#define SIZE 65536
#define MAX 20001

typedef struct Node {
    int val;
    struct Node *next;
} Node;

typedef struct {
    int key;
    int freq;
} Entry;

typedef struct {
    Entry *map;      
    Node **group;    
    int maxFreq;
} FreqStack;

int hash(int key) {
    unsigned int x = (unsigned int)key;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = (x >> 16) ^ x;
    return x % SIZE;
}

int find(Entry *map, int key) {
    int i = hash(key);

    while (map[i].key != -1 && map[i].key != key)
        i = (i + 1) % SIZE;

    return i;
}

FreqStack* freqStackCreate() {
    FreqStack *obj = malloc(sizeof(FreqStack));

    obj->map = malloc(SIZE * sizeof(Entry));
    obj->group = calloc(MAX, sizeof(Node *));
    obj->maxFreq = 0;

    for (int i = 0; i < SIZE; i++)
        obj->map[i].key = -1;

    return obj;
}

void freqStackPush(FreqStack* obj, int val) {
    int i = find(obj->map, val);

    if (obj->map[i].key == -1) {
        obj->map[i].key = val;
        obj->map[i].freq = 0;
    }

    int f = ++obj->map[i].freq;

    if (f > obj->maxFreq)
        obj->maxFreq = f;

    Node *node = malloc(sizeof(Node));
    node->val = val;
    node->next = obj->group[f];
    obj->group[f] = node;
}

int freqStackPop(FreqStack* obj) {
    if (obj->maxFreq == 0)
        return -1;

    Node *node = obj->group[obj->maxFreq];

    int val = node->val;

    obj->group[obj->maxFreq] = node->next;

    int i = find(obj->map, val);
    obj->map[i].freq--;

    free(node);

    if (obj->group[obj->maxFreq] == NULL)
        obj->maxFreq--;

    return val;
}

void freqStackFree(FreqStack* obj) {
    for (int i = 0; i < MAX; i++) {
        Node *curr = obj->group[i];

        while (curr != NULL) {
            Node *temp = curr;
            curr = curr->next;
            free(temp);
        }
    }

    free(obj->group);
    free(obj->map);
    free(obj);
}

int main(void) {
    FreqStack* obj = freqStackCreate();
    int pushes[] = {5, 7, 5, 7, 4, 5};

    for (int i = 0; i < 6; i++)
        freqStackPush(obj, pushes[i]);

    for (int i = 0; i < 4; i++)
        printf("%d ", freqStackPop(obj));   // 5 7 5 4
    printf("\n");

    freqStackFree(obj);
    return 0;
}
