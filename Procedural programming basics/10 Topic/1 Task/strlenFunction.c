
#include <assert.h>

int strlength(char word[]);

int main() {

    assert(strlength("LongWord") == 8);
    assert(strlength("LongWorder") == 10);
    assert(strlength("Short") == 5);
    assert(strlength("Long") == 4);
    assert(strlength("") == 0);

return 0;
}

int strlength(char word[]){

    int length = 0;

    while(word[length] != '\0') {
        length++;
    }
    return length;
}
