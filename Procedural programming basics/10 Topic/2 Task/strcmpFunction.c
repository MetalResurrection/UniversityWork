#include <assert.h>

int stringCompare(char wordOne[], char wordTwo[]);

int main(){

    assert(stringCompare("Longer", "Longer") == 0);
    assert(stringCompare("Longers", "Longer") > 0);
    assert(stringCompare("Longer", "Longers") < 0);
    assert(stringCompare(" ", "") > 0);
    assert(stringCompare("", "") == 0);
    assert(stringCompare("A", "B") < 0);
    assert(stringCompare("B", "A") > 0);
    assert(stringCompare("Hello", "Hell") > 0);


return 0;
}

int stringCompare(char wordOne[], char wordTwo[]) {

    int length = 0;

    while(1) {

        if(wordOne[length] == '\0' && wordTwo[length] == '\0') {
            return 0;
        }

        if(wordOne[length] != wordTwo[length]) {
    return (int)wordOne[length] - (int)wordTwo[length];
}

        length++;
    }


}




