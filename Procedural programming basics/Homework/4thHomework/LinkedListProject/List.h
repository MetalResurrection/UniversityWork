#ifndef LIST_H_INCLUDED
#define LIST_H_INCLUDED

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

List *ListCreate(size_t dataSize);

int ListInsert(List *list, size_t position, const void *value);

int ListGet(const List *list, size_t position, void *output);

int ListDelete(List *list, size_t position);

size_t ListCount(const List *list);

void ListDestroy(List *list);
#endif // FILE_H_INCLUDED
