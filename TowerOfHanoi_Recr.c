#include <stdio.h>
#include <time.h>

// Tower Of Hanoi
void towerOfHanoi(int n, char source, char helper, char destination)
{
    if (n == 1)
    {
        printf("Move %d from %c to %c\n", n, source, destination);
        return;
    }
    towerOfHanoi(n - 1, source, destination, helper);
    printf("Move %d from %c to %c\n", n, source, destination);
    towerOfHanoi(n - 1, helper, source, destination);
}

int main()
{
    int n;
    printf("Enter the number of rings : ");
    scanf("%d", &n);

    char source = 'A';
    char helper = 'B';
    char destination = 'C';

    // Count starts
    clock_t startTime = clock();

    towerOfHanoi(n, source, helper, destination);

    // Count ends
    clock_t endTime = clock();

    double reqTime = ((double)(endTime - startTime)) / CLOCKS_PER_SEC; // Calculation for running time of the algorithm

    printf("\nTower Of Hanoi ( Recursive ) takes %f seconds to execute\n\n", reqTime);

    return 0;
}