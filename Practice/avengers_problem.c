
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    long long *a = malloc((size_t)n * sizeof(long long));
    long long *dp = malloc((size_t)n * sizeof(long long));

    if (a == NULL || dp == NULL) {
        free(a);
        free(dp);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        dp[i] = a[i];
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;

            long long takeLeft = a[i] - dp[i + 1];
            long long takeRight = a[j] - dp[i];

            dp[i] = (takeLeft > takeRight)
                    ? takeLeft : takeRight;
        }
    }

    printf("%lld\n", dp[0]);

    free(a);
    free(dp);

    return 0;
}
