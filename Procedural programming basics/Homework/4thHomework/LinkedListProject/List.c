#include <stdlib.h>
#include <string.h>
#include "List.h"

List *ListCreate(size_t dataSize) {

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

int ListInsert(List *list, size_t position, const void *value) {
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
