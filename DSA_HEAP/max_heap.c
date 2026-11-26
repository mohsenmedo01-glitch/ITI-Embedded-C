#include <stdio.h>

int arr[101] = {0, 10, 20, 30, 25, 5, 40, 35};
int n = 7;

void swap(int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

void insert(int i) {
    while (i > 1 && arr[i] > arr[i / 2]) {
        swap(i, i / 2);
        i = i / 2;
    }
}

void createHeap() {
    for (int i = 2; i <= n; i++) {
        insert(i);
    }
}

void addValue(int value) {
    if (n == 100)
        return;

    n++;
    arr[n] = value;
    insert(n);
}

int search(int value) {
    for (int i = 1; i <= n; i++) {
        if (arr[i] == value)
            return i;
    }

    return -1;
}

void siftDown(int i) {
    while (2 * i <= n) {

        int child = 2 * i;

        if (child < n && arr[child + 1] > arr[child])
            child++;

        if (arr[i] >= arr[child])
            break;

        swap(i, child);
        i = child;
    }
}

void deleteValue(int value) {
    int i = search(value);

    if (i == -1)
        return;

    arr[i] = arr[n];
    n--;

    if (i <= n) {
        if (i > 1 && arr[i] > arr[i / 2])
            insert(i);
        else
            siftDown(i);
    }
}

void deleteMax() {
    if (n > 0)
        deleteValue(arr[1]);
}

void display() {
    for (int i = 1; i <= n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {

    createHeap();
    display();

    addValue(50);
    display();

    deleteValue(25);
    display();

    deleteMax();
    display();

    return 0;
}