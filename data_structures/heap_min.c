#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int arr[MAX];
    int size;
} MinHeap;

void initHeap(MinHeap *h) {
    h->size = 0;
}

void insert(MinHeap *h, int value) {
    int i = h->size++;
    while (i && value < h->arr[(i - 1) / 2]) {
        h->arr[i] = h->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    h->arr[i] = value;
}

int extractMin(MinHeap *h) {
    if (h->size <= 0) return -1;
    int min = h->arr[0];
    int last = h->arr[--h->size];
    int i = 0, child;
    while (i * 2 + 1 < h->size) {
        child = i * 2 + 1;
        if (child + 1 < h->size && h->arr[child + 1] < h->arr[child])
            child++;
        if (last <= h->arr[child])
            break;
        h->arr[i] = h->arr[child];
        i = child;
    }
    h->arr[i] = last;
    return min;
}

int main() {
    MinHeap h;
    initHeap(&h);
    insert(&h, 10);
    insert(&h, 5);
    insert(&h, 30);
    insert(&h, 2);

    printf("Extracted mins:\n");
    printf("%d ", extractMin(&h));
    printf("%d ", extractMin(&h));
    printf("%d ", extractMin(&h));
    printf("%d\n", extractMin(&h));

    return 0;
}
