#include <stdio.h>

// C program to check whether a number
// can be expressed as sum of consecutive numbers
int isSumOfConsecutive(int n)
{
    // Try every starting number
    for (int i = 1; i < n; i++)
    {
        int sum = 0;

        // Generate consecutive sum
        for (int j = i; j < n; j++)
        {
            sum += j;

            // If sum becomes equal to n
            // and at least two numbers are used
            if (sum == n && j > i)
            {
                return 1;
            }

            // If sum exceeds n
            if (sum > n)
            {
                break;
            }
        }
    }

    return 0;
}

// Driver code
int main() {

    int n;
    scanf("%d", &n);


    if (isSumOfConsecutive(n)) {
        printf("true");
    }
    else {
        printf("false");
    }

    return 0;
}