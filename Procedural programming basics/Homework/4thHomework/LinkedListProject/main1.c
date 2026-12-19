#include <stdio.h>
#include "List.h"

int main(void)
{
    List *myList = ListCreate(sizeof(int));

    int a = 10;
    int b = 20;
    int c = 15;

    printf("Number of elements: %zu\n", ListCount(myList));

    ListInsert(myList, 0, &a);
    ListInsert(myList, 1, &b);
    ListInsert(myList, 1, &c);

    Node *current = myList->head;

    while (current != NULL) {
        printf("%d ", *(int *)current->data);
        current = current->next;

    }
    printf("\n");

    printf("Number of elements: %zu\n", ListCount(myList));

    int result = 0;

    if (ListGet(myList, 1, &result)) {
        printf("Retrieved value: %d\n", result);
    }
    else {
        printf("Could not retrieve value.\n");
    }

    ListDelete(myList, 0);

    printf("After deleting position 1: ");

    current = myList->head;

       while (current != NULL) {
        printf("%d ", *(int *)current->data);
        current = current->next;
    }

    printf("\n");

    printf("Number of elements: %zu\n", ListCount(myList));

    ListDelete(myList, 1);

printf("After deleting position 0: ");

current = myList->head;

while (current != NULL) {
    printf("%d ", *(int *)current->data);
    current = current->next;
}

printf("\n");

    printf("\n");

    ListDelete(myList, 0);

printf("After deleting position 0: ");

current = myList->head;

while (current != NULL) {
    printf("%d ", *(int *)current->data);
    current = current->next;
}

printf("\n");

printf("Number of elements: %zu\n", ListCount(myList));

ListDestroy(myList);
myList = NULL;

printf("List destroyed successfully.\n");


}
