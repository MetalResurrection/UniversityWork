
#include <stdlib.h>
#include <string.h>
#include "List.h"

/* Creates an empty list */
List *ListCreate(size_t dataSize)
{
    if (dataSize == 0) {
        return NULL;
    }

    List *list = malloc(sizeof(List));

    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->size = 0;
    list->dataSize = dataSize;

    return list;
}

/* Inserts a copy of a value at the specified position */
int ListInsert(List *list, size_t position, const void *value)
{
    if (list == NULL || value == NULL) {
        return 0;
    }

    if (position > list->size) {
        return 0;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->data = malloc(list->dataSize);

    if (newNode->data == NULL) {
        free(newNode);
        return 0;
    }

    memcpy(newNode->data, value, list->dataSize);

    if (position == 0) {
        newNode->next = list->head;
        list->head = newNode;
    }
    else {
        Node *current = list->head;

        for (size_t i = 0; i < position - 1; i++) {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;
    }

    list->size++;

    return 1;
}

/* Retrieves the value at the specified position */
int ListGet(const List *list, size_t position, void *output)
{
    if (list == NULL || output == NULL) {
        return 0;
    }

    if (position >= list->size) {
        return 0;
    }

    const Node *current = list->head;

    for (size_t i = 0; i < position; i++) {
        current = current->next;
    }

    memcpy(output, current->data, list->dataSize);

    return 1;
}

/* Deletes the element at the specified position */
int ListDelete(List *list, size_t position)
{
    if (list == NULL) {
        return 0;
    }

    if (position >= list->size) {
        return 0;
    }

    if (position == 0) {
        Node *nodeToDelete = list->head;
        list->head = nodeToDelete->next;

        free(nodeToDelete->data);
        free(nodeToDelete);
    }
    else {
        Node *current = list->head;

        for (size_t i = 0; i < position - 1; i++) {
            current = current->next;
        }

        Node *nodeToDelete = current->next;
        current->next = nodeToDelete->next;

        free(nodeToDelete->data);
        free(nodeToDelete);
    }

    list->size--;

    return 1;
}

/* Returns the number of elements in the list */
size_t ListCount(const List *list)
{
    if (list == NULL) {
        return 0;
    }

    return list->size;
}

/* Frees all memory used by the list */
void ListDestroy(List *list)
{
    if (list == NULL) {
        return;
    }

    Node *current = list->head;

    while (current != NULL) {
        Node *next = current->next;

        free(current->data);
        free(current);

        current = next;
    }

    free(list);
}
