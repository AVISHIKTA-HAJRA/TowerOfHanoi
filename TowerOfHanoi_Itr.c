#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <math.h>

// Mapping the bars
typedef enum
{
    source,
    helper,
    destination
} Bar;

// Naming the bars from the values
const char *barName(Bar b)
{
    switch (b)
    {
    case source:
        return "A";
    case helper:
        return "B";
    case destination:
        return "C";
    default:
        return "";
    }
}

// Stack for representing the bars
typedef struct
{
    int *arr; // the collection of rings
    int top;  // the uppermost ring
} Stack;

// Creating each bar
Stack *createStack(int n)
{
    Stack *bar = (Stack *)malloc(sizeof(Stack));
    bar->arr = (int *)calloc(n, sizeof(int));
    bar->top = -1;
    return bar;
}

// Stack operations

int isFull(Stack *s, int n)
{
    if (s->top == n - 1)
        return 1;
    else
        return 0;
}
int isEmpty(Stack *s)
{
    if (s->top == -1)
        return 1;
    else
        return 0;
}

// Push
void push(Stack *s, int n, int data)
{
    if (isFull(s, n))
    {
        printf("Stack overflow\n");
    }
    else
    {
        s->top++;
        s->arr[s->top] = data;
    }
}
// Pop
int pop(Stack *s)
{
    if (isEmpty(s))
    {
        printf("Stack underflow\n");
        return INT_MIN;
    }
    else
    {
        int popped = s->arr[s->top];
        s->top--;
        return popped;
    }
}

// Peek
int peek(Stack *s)
{
    if (isEmpty(s))
    {
        return INT_MIN;
    }
    else
    {
        return s->arr[s->top];
    }
}
// Current Size
int stackSize(Stack *s)
{
    int size = 0;
    for (int i = 0; i <= s->top; i++)
    {
        size++;
    }
    return size;
}
// Print
void printStack(Stack *s)
{
    printf("The stack is :");
    for (int i = 0; i <= s->top; i++)
    {
        printf(" %d", s->arr[i]);
    }
    printf("\n");
}

// Conditions for permitted moves between two bars
void permittedMove(Stack *s1, Stack *s2, int n, Bar b1, Bar b2)
{
    int ring1 = peek(s1); // The ring at the top in s1
    int ring2 = peek(s2); // The ring at the top in s2

    if (ring1 == INT_MIN) // s1 is empty
    {
        printf("Move %d from %s to %s\n", ring2, barName(b2), barName(b1)); // ring2 : s1 -> s2
        push(s1, n, ring2);
        pop(s2);
    }
    else if (ring2 == INT_MIN) // s2 is empty
    {
        printf("Move %d from %s to %s\n", ring1, barName(b1), barName(b2)); // ring1 : s1 -> s2
        push(s2, n, ring1);
        pop(s1);
    }
    else if (ring1 < ring2)
    {
        printf("Move %d from %s to %s\n", ring1, barName(b1), barName(b2)); // ring1 : s1 -> s2
        push(s2, n, ring1);
        pop(s1);
    }
    else // ring2 < ring1
    {
        printf("Move %d from %s to %s\n", ring2, barName(b2), barName(b1)); // ring2 : s1 -> s2
        push(s1, n, ring2);
        pop(s2);
    }
}

void towerOfHanoi(int n)
{
    // The 3 bars
    Stack *SRC = createStack(n);
    Stack *HELP = createStack(n);
    Stack *DEST = createStack(n);

    for (int i = n; i >= 1; i--)
    {
        push(SRC, n, i); // Pushing all the rings in larger to smaller order into the source
    }

    int moves = pow(2, n) - 1;

    Bar src = source, help = helper, dest = destination;

    if (n % 2 == 0) // n is even
    {
        // Swapping helper and destination
        Bar temp = help;
        help = dest;
        dest = temp;
    }

    // Count starts
    clock_t startTime = clock();

    for (int i = 1; i <= moves; i++)
    {
        if (i % 3 == 1)
        {
            permittedMove(SRC, DEST, n, src, dest);
        }
        else if (i % 3 == 2)
        {
            permittedMove(SRC, HELP, n, src, help);
        }
        else
        {
            permittedMove(DEST, HELP, n, dest, help);
        }
    }

    // Count ends
    clock_t endTime = clock();

    double reqTime = ((double)(endTime - startTime)) / CLOCKS_PER_SEC; // Calculation for running time of the algorithm

    printf("\nTower Of Hanoi ( Iterative ) takes %f seconds to execute\n\n", reqTime);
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

/*

F

*/