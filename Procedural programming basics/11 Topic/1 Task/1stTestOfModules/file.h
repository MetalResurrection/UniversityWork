#ifndef FILE_H
#define FILE_H

#include <stddef.h>

int saveToFile(const char *filename, const int *arr, size_t size);
int loadFromFile(const char *filename, int **arr, size_t *size);


#endif // FILE_H
