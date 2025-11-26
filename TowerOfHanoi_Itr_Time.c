#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <math.h>

long long int count = 0;
#define MAX_SIZE 64

// Stack for representing the bars
typedef struct
{
    int arr[MAX_SIZE]; // the collection of rings - static allocation
    int top;           // the uppermost ring
} Stack;

Stack SRC, HELP, DEST; // The 3 bars

// Conditions for permitted moves between two bars
void permittedMove(Stack *s1, Stack *s2)
{
    int ring1 = (s1->top == -1) ? INT_MAX : s1->arr[s1->top]; // The ring at the top in s1
    int ring2 = (s2->top == -1) ? INT_MAX : s2->arr[s2->top]; // The ring at the top in s2

    if (ring1 < ring2) // or ( s2 is empty )
    {
        count++;                      // ring1 : s1 -> s2
        s2->arr[++(s2->top)] = ring1; // push(s2, ring1);
        (s1->top)--;                  // pop(s1);
    }
    else // ( ring2 < ring1 ) or ( s1 is empty )
    {
        count++;                      // ring2 : s1 -> s2
        s1->arr[++(s1->top)] = ring2; // push(s1, ring2);
        (s2->top)--;                  // pop(s2);
    }
}

void towerOfHanoi(int n)
{
    SRC.top = -1;
    HELP.top = -1;
    DEST.top = -1;

    for (int i = n; i >= 1; i--)
    {
        SRC.arr[++(SRC.top)] = i; // Pushing all the rings in larger to smaller order into the source
    }

    long long int moves = (long long int)pow(2, n) - 1;

    char src = 'A', help = 'B', dest = 'C';

    if (n % 2 == 0) // n is even
    {
        // Swapping helper and destination
        char temp = help;
        help = dest;
        dest = temp;
    }

    // Count starts
    clock_t startTime = clock();

    int modulo3 = 1;

    for (long long int i = 1; i <= moves; i++)
    {
        if (modulo3 == 1)
        {
            permittedMove(&SRC, &DEST);
            modulo3 = 2;
        }
        else if (modulo3 == 2)
        {
            permittedMove(&SRC, &HELP);
            modulo3 = 0;
        }
        else
        {
            permittedMove(&DEST, &HELP);
        }
    }

    // Count ends
    clock_t endTime = clock();

    double reqTime = ((double)(endTime - startTime)) / CLOCKS_PER_SEC; // Calculation for running time of the algorithm

    printf("\nTower Of Hanoi ( Iterative ) takes %f seconds for %d rings to execute\n\n", reqTime, n);
}

int main()
{
    int n;

    printf("Enter the number of rings : ");
    scanf("%d", &n);

    towerOfHanoi(n);

    return 0;
}

/*

If n is odd,
Ring 1 moves : SRC -> DEST -> HELP -> SRC -> in cycles
Ring 2 moves : SRC -> HELP -> DEST -> SRC -> in cycles
Ring 3 moves : SRC -> DEST -> HELP -> SRC -> in cycles
and so on...

If n is even,
Ring 1 moves : SRC -> HELP -> DEST -> SRC -> in cycles
Ring 2 moves : SRC -> DEST -> HELP -> SRC -> in cycles
Ring 3 moves : SRC -> HELP -> DEST -> SRC -> in cycles
and so on...

*/