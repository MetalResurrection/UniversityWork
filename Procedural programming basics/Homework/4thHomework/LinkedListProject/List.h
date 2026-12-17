#ifndef FILE_H_INCLUDED
#define FILE_H_INCLUDED

#include <stddef.h>

typedef struct Node {
void *data;
struct Node *next;
} Node;

typedef struct {
Node *head;
size_t size;
size_t dataSize;
} List;

List *Listcreate(size_t dataSize);

int ListInsert(List *list, size_t position, const void *value);

#endif // FILE_H_INCLUDED
