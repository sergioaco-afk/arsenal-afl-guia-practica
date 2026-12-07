
#include <stdio.h>
#include <unistd.h>

int main(void) {
    char buffer[32];

    printf("Introduce una entrada:\n");

    ssize_t n = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);

    if (n < 0) {
        return 1;
    }

    buffer[n] = '\0';

    printf("Entrada recibida correctamente.\n");

    return 0;
}
