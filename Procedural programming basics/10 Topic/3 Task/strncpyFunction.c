
#include <assert.h>

void stringNCopy(char destination[], char source[], int n, int destinationSize);

int main() {

    char destination1[20];
    char destination2[20];
    char destination3[20];
    char destination4[10];

    // Test 1: Copy the entire string
    stringNCopy(destination1, "Hello", 5, sizeof(destination1));

    assert(destination1[0] == 'H');
    assert(destination1[4] == 'o');
    assert(destination1[5] == '\0');

    // Test 2: Copy only the first 3 characters
    stringNCopy(destination2, "Hello", 3, sizeof(destination2));

    assert(destination2[0] == 'H');
    assert(destination2[1] == 'e');
    assert(destination2[2] == 'l');
    assert(destination2[3] == '\0');

    // Test 3: Source is shorter than n
    stringNCopy(destination3, "Hi", 5, sizeof(destination3));

    assert(destination3[0] == 'H');
    assert(destination3[1] == 'i');
    assert(destination3[2] == '\0');
    assert(destination3[4] == '\0');

    // Test 4: Source is longer than destination
    stringNCopy(destination4, "This is a very long string", 25, sizeof(destination4));

    assert(destination4[0] == 'T');
    assert(destination4[8] == 'a');
    assert(destination4[9] == '\0');

    // Test 5: Copy zero characters
    stringNCopy(destination1, "Hello", 0, sizeof(destination1));

    assert(destination1[0] == '\0');

    return 0;
}

void stringNCopy(char destination[], char source[], int n, int destinationSize) {

    int i = 0;

    while (i < n && i < destinationSize - 1 && source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    while (i < n && i < destinationSize - 1) {
        destination[i] = '\0';
        i++;
    }

    destination[i] = '\0';
}
