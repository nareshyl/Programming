#include <stdio.h>
int main(void) {
    int n, k, a[100000], dq[100000];
    if (scanf("%d", &n) != 1 || n < 1 || n > 100000) 
    return 0;
    for (int i = 0; i < n; ++i) 
    scanf("%d", &a[i]);
    scanf("%d", &k);
    if (k < 1 || k > n) 
    return 0;
    int h = 0, t = 0;
    for (int i = 0; i < n; ++i) {
        while (h < t && dq[h] <= i-k) ++h;
        while (h < t && a[dq[t-1]] <= a[i]) --t;
        dq[t++] = i;
        if (i >= k-1) 
        printf("%d ", a[dq[h]]);
    }
    putchar('\n');
    return 0;
}
