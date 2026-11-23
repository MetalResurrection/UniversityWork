#include <stdio.h>
#include <assert.h>

int memoryCompare(const void *ptr1, const void *ptr2, size_t n);

int main()
{
    assert(memoryCompare("Labas", "Labas", 5) == 0);

    assert(memoryCompare("Labas", "Labax", 5) < 0);

    assert(memoryCompare("Labaz", "Labas", 5) > 0);

    assert(memoryCompare("Labas", "Labas", 0) == 0);

    assert(memoryCompare("Abc", "Bbc", 3) < 0);

    assert(memoryCompare("abc", "abd", 2) == 0);

    assert(memoryCompare((unsigned char[]){200, 10},
                     (unsigned char[]){100, 10}, 2) > 0);

    return 0;
}

int memoryCompare(const void *ptr1, const void *ptr2, size_t n)
{
    const unsigned char *a = (const unsigned char *)ptr1;
    const unsigned char *b = (const unsigned char *)ptr2;

    for (size_t i = 0; i < n; i++)
    {
        if (a[i] != b[i])
        {
            return a[i] - b[i];
        }
    }

    return 0;
}
