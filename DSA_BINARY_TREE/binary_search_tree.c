#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

// Create Node
Node *newNode(int value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL)
        exit(EXIT_FAILURE);

    node->data = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

// Insert
Node *insert(Node *root, int value) {
    if (root == NULL)
        return newNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Search
Node *search(Node *root, int value) {
    if (root == NULL || root->data == value)
        return root;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

// Delete
Node *deleteNode(Node *root, int value) {
    if (root == NULL)
        return NULL;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {
        // No child or right child only
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        }

        // Left child only
        if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        // Two children
        Node *temp = root->right;

        while (temp->left != NULL)
            temp = temp->left;

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Display
void inorder(Node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// Free Memory
void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    Node *root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    inorder(root);
    printf("\n");

    if (search(root, 40) != NULL)
        printf("Found\n");
    else
        printf("Not Found\n");

    root = deleteNode(root, 50);

    inorder(root);
    printf("\n");

    freeTree(root);

    return 0;
}