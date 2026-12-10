// LeetCode 21. Merge Two Sorted Lists
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    struct ListNode dummy;
    struct ListNode *tail = &dummy;

    dummy.next = NULL;

    while (list1 != NULL && list2 != NULL) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }

    if (list1 != NULL)
        tail->next = list1;
    else
        tail->next = list2;

    return dummy.next;
}

static struct ListNode* build(const int *a, int n) {
    struct ListNode dummy, *t = &dummy;
    dummy.next = NULL;
    for (int i = 0; i < n; i++) {
        t->next = malloc(sizeof(struct ListNode));
        t = t->next;
        t->val = a[i];
        t->next = NULL;
    }
    return dummy.next;
}

static void printList(struct ListNode *h) {
    while (h) {
        printf("%d%s", h->val, h->next ? " -> " : "\n");
        h = h->next;
    }
}

int main(void) {
    int a[] = {1, 2, 4}, b[] = {1, 3, 4};
    struct ListNode *l1 = build(a, 3), *l2 = build(b, 3);
    struct ListNode *m = mergeTwoLists(l1, l2);
    printList(m);   

    while (m) { struct ListNode *t = m; m = m->next; free(t); }
    return 0;
}
