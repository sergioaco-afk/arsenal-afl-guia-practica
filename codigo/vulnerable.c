#include <stdio.h>
#include <unistd.h>

int main(void) {
    char buffer[32];

    printf("Introduce una entrada:\n");

    ssize_t n = read(STDIN_FILENO, buffer, 128);

    if (n < 0) {
        return 1;
    }

    buffer[31] = '\0';

    printf("Entrada recibida.\n");

    return 0;
}
