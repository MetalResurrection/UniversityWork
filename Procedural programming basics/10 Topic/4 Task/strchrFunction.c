
#include <assert.h>
#include <stdio.h>

int stringCharacter(const char *TheWord, char Symbol);

int main() {

    assert(stringCharacter("Hello", 'H') == 0);
    assert(stringCharacter("Hello", 'l') == 2);
    assert(stringCharacter("Hello", 'o') == 4);
    assert(stringCharacter("Hello", 'z') == -1);

    return 0;
}

int stringCharacter(const char *TheWord, char Symbol) {

    int position = 0;

    while (*TheWord != '\0') {

        if (*TheWord == Symbol) {
            return position;
        }

        TheWord++;
        position++;
    }

    return -1;
}
