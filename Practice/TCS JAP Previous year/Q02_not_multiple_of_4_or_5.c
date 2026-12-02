#include <stdio.h>
int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i)
        if (i % 4 != 0 && i % 5 != 0) printf("%d ", i);
    putchar('\n');
    return 0;
}
