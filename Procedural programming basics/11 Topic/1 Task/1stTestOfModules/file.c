#include "file.h"
#include <stdio.h>
#include <stdlib.h>

int saveToFile(const char *filename, const int *arr, size_t size) {
    if (filename == NULL || (size > 0 && arr == NULL)) {
        return 0;
    }
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return 0;
    }

    if (fwrite(&size, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (size > 0 && fwrite(arr, sizeof(int), size, fp) != size) {
        fclose(fp);
        return 0;
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}

int loadFromFile(const char *filename, int **arr, size_t *size) {
    if (filename == NULL || arr == NULL || size == NULL) {
        return 0;
    }


    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return 0;
    }

    size_t count = 0;
    if (fread(&count, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    int *buffer = NULL;
    if (count > 0) {
        buffer = (int *)malloc(count * sizeof(int));
        if (buffer == NULL) {
            fclose(fp);
            return 0;
        }

        if (fread(buffer, sizeof(int), count, fp) != count) {
            free(buffer);
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    *arr = buffer;
    *size = count;
    return 1;




}

