/*
Rule interpretation: a player may remove any non-empty prefix or suffix
of the remaining line on each turn. Their score is the sum removed.
This interval minimax DP returns optimal score difference.

Complexity O(N^2) time, O(N) memory. The document says N <= 10^6;
therefore this exact algorithm is for small/moderate N only and cannot
meet that maximum. The statement/examples do not establish a validated
faster recurrence.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int64_t *a = malloc((size_t)n * sizeof(*a));
    int64_t *prev = malloc((size_t)n * sizeof(*prev));
    int64_t *cur = malloc((size_t)n * sizeof(*cur));
    if (!a || !prev || !cur) { free(a); free(prev); free(cur); return 1; }

    for (int i = 0; i < n; ++i) scanf("%" SCNd64, &a[i]);
    for (int i = 0; i < n; ++i) prev[i] = a[i];

    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            int64_t best = INT64_MIN, sum = 0;

            /* Take prefix [l..k]; remaining interval [k+1..r]. */
            for (int k = l; k <= r; ++k) {
                sum += a[k];
                int64_t opponent = (k == r) ? 0 : prev[k+1];
                int64_t candidate = sum - opponent;
                if (candidate > best) best = candidate;
            }

            /* Take suffix [k..r]; remaining interval [l..k-1]. */
            sum = 0;
            for (int k = r; k >= l; --k) {
                sum += a[k];
                int64_t opponent = (k == l) ? 0 : prev[l];
                int64_t candidate = sum - opponent;
                if (candidate > best) best = candidate;
            }
            cur[l] = best;
        }
        int64_t *tmp = prev; prev = cur; cur = tmp;
    }

    printf("%" PRId64 "\n", prev[0]);
    free(a); free(prev); free(cur);
    return 0;
}
