/* Program 8: Binary search tree - construct, inorder / preorder / postorder traversal, search */
#include <stdio.h>
#include <stdlib.h>

typedef struct TNode { int key; struct TNode *left, *right; } TNode;

static TNode *insert(TNode *root, int k) {
    if (!root) {
        TNode *n = malloc(sizeof *n);
        n->key = k; n->left = n->right = NULL;
        return n;
    }
    if (k < root->key) root->left = insert(root->left, k);
    else if (k > root->key) root->right = insert(root->right, k);
    else printf("Duplicate %d ignored.\n", k);
    return root;
}

static void inorder(TNode *r)   { if (r) { inorder(r->left);  printf("%d ", r->key); inorder(r->right); } }
static void preorder(TNode *r)  { if (r) { printf("%d ", r->key); preorder(r->left); preorder(r->right); } }
static void postorder(TNode *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->key); } }

static int contains(TNode *r, int k) {
    while (r) {
        if (k == r->key) return 1;
        r = (k < r->key) ? r->left : r->right;
    }
    return 0;
}

int main(void) {
    TNode *root = NULL;
    int c, n, v;
    for (;;) {
        printf("\n[BST] 1.Construct 2.Inorder 3.Preorder 4.Postorder 5.Search 6.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1:
                printf("How many keys? "); scanf("%d", &n);
                for (int i = 0; i < n; i++) { printf("Key %d: ", i + 1); scanf("%d", &v); root = insert(root, v); }
                break;
            case 2: printf("Inorder:   "); inorder(root);   printf("\n"); break;
            case 3: printf("Preorder:  "); preorder(root);  printf("\n"); break;
            case 4: printf("Postorder: "); postorder(root); printf("\n"); break;
            case 5: printf("Key: "); scanf("%d", &v); printf(contains(root, v) ? "Found.\n" : "Not found.\n"); break;
            case 6: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
