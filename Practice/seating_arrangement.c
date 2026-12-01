#include <stdio.h>

int main() {
    int n;
    char seats[100001];

    scanf("%d", &n);
    scanf("%s", seats);

    int k = 0;

    // Count occupied seats
    for (int i = 0; i < n; i++) {
        if (seats[i] == 'O') {
            k++;
        }
    }

    // If nobody is occupied
    if (k == 0) {
        printf("00");
        return 0;
    }

    // Count occupied seats in the first window
    int current = 0;

    for (int i = 0; i < k; i++) {
        if (seats[i] == 'O') {
            current++;
        }
    }

    int maxOccupied = current;
    int ways = 1;

    // Slide the window
    for (int i = k; i < n; i++) {

        // Remove the element leaving the window
        if (seats[i - k] == 'O') {
            current--;
        }

        // Add the new element
        if (seats[i] == 'O') {
            current++;
        }

        // Check maximum occupied seats
        if (current > maxOccupied) {
            maxOccupied = current;
            ways = 1;
        }
        else if (current == maxOccupied) {
            ways++;
        }
    }

    int moves = k - maxOccupied;

    // Already sitting together
    if (moves == 0) {
        printf("00");
    }
    else {
        printf("%d %d", moves, ways);
    }

    return 0;
}