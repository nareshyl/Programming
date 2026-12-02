
#include <stdio.h>

int n, L;
int cups[10];
int current[10];
int best[10];

int bestDistinct = -1;
int bestUses = 1000000;

// Sort cup sizes in ascending order
void sortCups() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (cups[i] > cups[j]) {
                int temp = cups[i];
                cups[i] = cups[j];
                cups[j] = temp;
            }
        }
    }
}

// Backtracking function
void solve(int index, int remaining,
           int distinct, int totalUses) {

    // Pruning: not enough cups remain to beat best solution
    if (distinct + (n - index) < bestDistinct) {
        return;
    }

    // If all cups have been considered
    if (index == n) {

        if (remaining == 0) {

            if (distinct > bestDistinct ||
                (distinct == bestDistinct &&
                 totalUses < bestUses)) {

                bestDistinct = distinct;
                bestUses = totalUses;

                for (int i = 0; i < n; i++) {
                    best[i] = current[i];
                }
            }
        }

        return;
    }

    // Maximum number of times this cup can be used
    int maxCount = remaining / cups[index];

    // Try using this cup one or more times
    for (int count = maxCount; count >= 1; count--) {

        current[index] = count;

        solve(index + 1,
              remaining - count * cups[index],
              distinct + 1,
              totalUses + count);
    }

    // Try not using this cup
    current[index] = 0;

    solve(index + 1, remaining, distinct, totalUses);
}

int main() {

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%d", &cups[i]);
    }

    scanf("%d", &L);

    sortCups();

    solve(0, L, 0, 0);

    if (bestDistinct == -1) {
        printf("No solution exists");
    }
    else {

        // Print selected cup sizes
        int first = 1;

        for (int i = 0; i < n; i++) {
            if (best[i] > 0) {
                if (!first) printf(" ");
                printf("%d", cups[i]);
                first = 0;
            }
        }

        printf("\n");

        // Print corresponding frequencies
        first = 1;

        for (int i = 0; i < n; i++) {
            if (best[i] > 0) {
                if (!first) printf(" ");
                printf("%d", best[i]);
                first = 0;
            }
        }
    }

    return 0;
}
