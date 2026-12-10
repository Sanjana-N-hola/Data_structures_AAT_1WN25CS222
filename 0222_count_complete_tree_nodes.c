// LeetCode 222. Count Complete Tree Nodes
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int leftHeight(struct TreeNode* root) {
    int h = 0;

    while (root != NULL) {
        h++;
        root = root->left;
    }

    return h;
}

int rightHeight(struct TreeNode* root) {
    int h = 0;

    while (root != NULL) {
        h++;
        root = root->right;
    }

    return h;
}

int countNodes(struct TreeNode* root) {
    if (root == NULL)
        return 0;

    int lh = leftHeight(root);
    int rh = rightHeight(root);

    if (lh == rh)
        return (int)((1LL << lh) - 1);

    return 1 + countNodes(root->left) + countNodes(root->right);
}

static struct TreeNode* node(int v, struct TreeNode *l, struct TreeNode *r) {
    struct TreeNode *n = malloc(sizeof(struct TreeNode));
    n->val = v; n->left = l; n->right = r;
    return n;
}

static void freeTree(struct TreeNode *r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    free(r);
}

int main(void) {
    
    struct TreeNode *root =
        node(1, node(2, node(4, NULL, NULL), node(5, NULL, NULL)),
                node(3, node(6, NULL, NULL), NULL));

    printf("Node count: %d\n", countNodes(root));  
    freeTree(root);
    return 0;
}
