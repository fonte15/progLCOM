#include <stdio.h>
#include <errno.h>
#include <limits.h>

void print_bits(int num) {
    int bits = sizeof(num) * 8;
    printf("Representação em bits: ");
    for (int i = bits - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

int main() {
    int n;
    printf("Número: ");
    scanf("%i", &n);
    print_bits(n);
    if(n >= INT_MAX) {
        printf("[ERROR] MAX VALUE EXCEEDED\n");
        return 1;
    }
    return 0;
}