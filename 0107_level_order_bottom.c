// LeetCode 107. Binary Tree Level Order Traversal II
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int countNodes(struct TreeNode* root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}


int** levelOrderBottom(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (root == NULL)
        return NULL;

    int n = countNodes(root);

    struct TreeNode** queue = malloc(n * sizeof(struct TreeNode*));
    int** result = malloc(n * sizeof(int*));
    int* cols = malloc(n * sizeof(int));

    int front = 0, rear = 0, levels = 0;

    queue[rear++] = root;

    while (front < rear) {
        int count = rear - front;

        result[levels] = malloc(count * sizeof(int));
        cols[levels] = count;

        for (int i = 0; i < count; i++) {
            struct TreeNode* node = queue[front++];
            result[levels][i] = node->val;

            if (node->left)
                queue[rear++] = node->left;

            if (node->right)
                queue[rear++] = node->right;
        }

        levels++;
    }


    for (int i = 0; i < levels / 2; i++) {
        int* temp = result[i];
        result[i] = result[levels - 1 - i];
        result[levels - 1 - i] = temp;

        int t = cols[i];
        cols[i] = cols[levels - 1 - i];
        cols[levels - 1 - i] = t;
    }

    free(queue);

    *returnSize = levels;
    *returnColumnSizes = cols;

    return result;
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
        node(3, node(9, NULL, NULL),
                node(20, node(15, NULL, NULL), node(7, NULL, NULL)));

    int size, *cols;
    int **res = levelOrderBottom(root, &size, &cols);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < cols[i]; j++)
            printf("%d ", res[i][j]);
        printf("\n");
        free(res[i]);
    }  
    free(res);
    free(cols);
    freeTree(root);
    return 0;
}
