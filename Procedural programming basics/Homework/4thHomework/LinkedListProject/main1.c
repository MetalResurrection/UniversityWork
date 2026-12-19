#include <stdio.h>
#include "List.h"

int main(void)
{
    List *myList = ListCreate(sizeof(int));

    if (myList == NULL) {
    printf("Failed to create list.\n");
    return 1;
    }

    int a = 10;
    int b = 20;
    int c = 15;

    if (!ListInsert(myList, 0, &a)) {
    printf("First insertion failed.\n");
    ListDestroy(myList);
    return 1;
    }

    if (!ListInsert(myList, 1, &b)) {
    printf("Second insertion failed.\n");
    ListDestroy(myList);
    return 1;
    }

    if (!ListInsert(myList, 1, &c)) {
    printf("Third insertion failed.\n");
    ListDestroy(myList);
    return 1;
    }

    printf("Number of elements: %zu\n", ListCount(myList));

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

    printf("After deleting position 0: ");

    current = myList->head;

       while (current != NULL) {
        printf("%d ", *(int *)current->data);
        current = current->next;
    }

    printf("\n");

    printf("Number of elements: %zu\n", ListCount(myList));

    ListDelete(myList, 1);

    printf("After deleting position 1: ");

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

    printf("\nTesting invalid positions:\n");

    if (!ListGet(myList, 100, &result)) {
    printf("Invalid position rejected by ListGet.\n");
    }

    if (!ListDelete(myList, 100)) {
    printf("Invalid position rejected by ListDelete.\n");
    }

    if (!ListInsert(myList, 100, &a)) {
    printf("Invalid position rejected by ListInsert.\n");
    }

    ListDestroy(myList);
    myList = NULL;

    printf("List destroyed successfully.\n");

    return 0;


}
