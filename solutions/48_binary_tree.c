// 48 - Binary search tree
//
// Each node has a value and up to two children, with one rule: everything
// in the LEFT subtree is smaller than the node; everything on the RIGHT is larger. To
// search, compare with the node and go down one side only, discarding the other.
// In a balanced tree, finding 1 item among 1 million takes about 20 steps.
//
// Since a tree is made of smaller trees, the functions come out naturally
// recursive: solve for the current node and call yourself for the children.
// The base case is the empty tree (NULL).
//
// TASK: implement the five functions.
// HINT: insert: if root == NULL, create the node (children NULL) and return it. Otherwise: root->left = insert(root->left, value) or the same on the right; return root.
// HINT: height: 0 for NULL; otherwise 1 + the larger of height(left) and height(right).
// HINT: in_order: visit the left, then store the node (out[(*n)++] = root->value), then the right. The tree's rule makes the result come out sorted.
// HINT: tree_free: free both children BEFORE the node itself.
#include <assert.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *left, *right;
} Node;

// Inserts value and returns the root of the tree. A repeated value is ignored.
Node *insert(Node *root, int value) {
    if (root == NULL) {
        Node *new_node = malloc(sizeof *new_node);
        assert(new_node != NULL);
        new_node->value = value;
        new_node->left = new_node->right = NULL;
        return new_node;
    }
    if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);
    return root;
}

// 1 if the tree contains value, 0 if not.
int contains(const Node *root, int value) {
    if (root == NULL)
        return 0;
    if (value == root->value)
        return 1;
    return contains(value < root->value ? root->left : root->right, value);
}

// Number of levels: an empty tree has 0; just the root, 1.
int height(const Node *root) {
    if (root == NULL)
        return 0;
    int l = height(root->left), r = height(root->right);
    return 1 + (l > r ? l : r);
}

// Stores the values in ascending order in out, starting at position *n,
// and advances *n.
void in_order(const Node *root, int *out, int *n) {
    if (root == NULL)
        return;
    in_order(root->left, out, n);
    out[(*n)++] = root->value;
    in_order(root->right, out, n);
}

void tree_free(Node *root) {
    if (root == NULL)
        return;
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

int main(void) {
    int values[] = {50, 30, 70, 20, 40, 60, 80, 30};
    Node *root = NULL;
    assert(height(root) == 0);

    for (int i = 0; i < 8; i++)
        root = insert(root, values[i]);

    assert(root != NULL && root->value == 50);
    assert(contains(root, 60) && contains(root, 20) && contains(root, 50));
    assert(!contains(root, 65) && !contains(root, 0));
    assert(height(root) == 3);

    int out[16];
    int n = 0;
    in_order(root, out, &n);
    assert(n == 7); // the repeated 30 did not get in
    for (int i = 0; i < 7; i++)
        assert(out[i] == 20 + 10 * i);

    tree_free(root);
    return 0;
}
