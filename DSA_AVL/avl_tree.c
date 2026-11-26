#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

int max(int a, int b) {
    if (a > b)
        return a;

    return b;
}

int height(Node *root) {
    if (root == NULL)
        return 0;

    return root->height;
}

int balance(Node *root) {
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

void updateHeight(Node *root) {
    root->height = 1 + max(height(root->left), height(root->right));
}

Node *newNode(int value) {
    Node *root = malloc(sizeof(Node));

    if (root == NULL)
        exit(EXIT_FAILURE);

    root->data = value;
    root->height = 1;
    root->left = NULL;
    root->right = NULL;

    return root;
}

Node *rotateRight(Node *root) {
    Node *temp = root->left;

    root->left = temp->right;
    temp->right = root;

    updateHeight(root);
    updateHeight(temp);

    return temp;
}

Node *rotateLeft(Node *root) {
    Node *temp = root->right;

    root->right = temp->left;
    temp->left = root;

    updateHeight(root);
    updateHeight(temp);

    return temp;
}

Node *rebalance(Node *root) {

    updateHeight(root);

    int b = balance(root);

    // Left Heavy
    if (b > 1) {
        if (balance(root->left) < 0)
            root->left = rotateLeft(root->left);

        return rotateRight(root);
    }

    // Right Heavy
    if (b < -1) {
        if (balance(root->right) > 0)
            root->right = rotateRight(root->right);

        return rotateLeft(root);
    }

    return root;
}

Node *insert(Node *root, int value) {

    if (root == NULL)
        return newNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    return rebalance(root);
}

Node *search(Node *root, int value) {

    if (root == NULL || root->data == value)
        return root;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

Node *deleteNode(Node *root, int value) {

    if (root == NULL)
        return NULL;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {

        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        Node *temp = root->right;

        while (temp->left != NULL)
            temp = temp->left;

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return rebalance(root);
}

void inorder(Node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {

    Node *root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 25);
    root = insert(root, 40);

    inorder(root);
    printf("\n");

    if (search(root, 25) != NULL)
        printf("Found\n");
    else
        printf("Not Found\n");

    root = deleteNode(root, 20);

    inorder(root);
    printf("\n");

    freeTree(root);

    return 0;
}