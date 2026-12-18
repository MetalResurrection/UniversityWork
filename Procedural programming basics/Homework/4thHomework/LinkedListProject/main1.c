#include <stdio.h>
#include "List.h"

int main(void)
{
    List *myList = ListCreate(sizeof(int));

    int a = 10;
    int b = 20;
    int c = 15;

    ListInsert(myList, 0, &a);
    ListInsert(myList, 1, &b);
    ListInsert(myList, 1, &c);

    Node *current = myList->head;

    while (current != NULL) {
        printf("%d ", *(int *)current->data);
        current = current->next;
    }

    printf("\n");

    int result = 0;

    if (ListGet(myList, 1, &result)) {
        printf("Retrieved value: %d\n", result);
    }
    else {
        printf("Could not retrieve value.\n");
    }

    ListDelete(myList, 1);

    printf("After deleting position 1: ");

    current = myList->head;

       while (current != NULL) {
        printf("%d ", *(int *)current->data);
        current = current->next;
    }

    printf("\n");


}
