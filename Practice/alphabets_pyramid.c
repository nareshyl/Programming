
#include <stdio.h>

int main(void) {
    int n;

    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {

        // Print spaces
        for (int j = 1; j <= n - i; j++) {
            printf(" ");
        }

        // Print alphabets
        for (int j = 1; j <= i; j++) {
            printf("%c ", 'A' + j - 1);
        }

        printf("\n");
    }

    return 0;

    
}

