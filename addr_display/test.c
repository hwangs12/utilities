
#include <stdio.h>

int main(void) {
    unsigned int num = 42;

    // Prints only significant bits (101010)
    printf("%b\n", num);

    // Prints with a 0b prefix (0b101010)
    printf("%#b\n", num);

    // Prints all 32 bits with leading zeros
    printf("%032b\n", num);

    return 0;
}
