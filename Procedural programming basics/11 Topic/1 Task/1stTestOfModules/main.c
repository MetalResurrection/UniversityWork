#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

    void fillArray(int *arr, size_t size, int minVal, int maxVal) {
    if (arr == NULL) {
        return;
    }
    for (size_t i = 0; i < size; i++) {
        arr[i] = minVal + rand() % (maxVal - minVal +1);
    }
}

void printArray(const int *arr, size_t size) {
    if (arr == NULL) {
        return;
    }
    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

static int arraysEqual(const int *a, size_t sizeA, const int *b, size_t sizeB) {
    if(sizeA != sizeB) {
        return 0;
    }
    for (size_t i = 0; i < sizeA; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    srand((unsigned int)time(NULL));

    const size_t n1 = 10;
    int *m1 = (int *)malloc(n1 * sizeof(int));
    if (m1 == NULL) {
        printf("Something's wrong\n");
        return 1;
    }

    fillArray(m1, n1, -50, 50);

    printArray(m1, n1);

    const char *filename = "array_data.bin";
    if (!saveToFile(filename, m1, n1)) {
        printf("Something's wrong\n");
        free(m1);
        return 1;
    }

    int *m2 = NULL;
    size_t n2 = 0;
    if (!loadFromFile(filename, &m2, &n2)) {
        printf("Something's wrong\n");
        free(m1);
        return 1;
    }

    printArray(m2, n2);

    if (arraysEqual(m1, n1, m2, n2)) {
        printf("All good!\n");
    } else {
    printf("Something's wrong\n");
    }

    free(m1);
    free(m2);
    return 0;
}
