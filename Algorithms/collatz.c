#include <cs50.h>
#include <stdio.h>

int collatz(int n);

int main(void)
{
    int steps = get_int("Insert number of steps: ");
    printf("Steps: %i\n", collatz(steps));
    return 0;
}

int collatz(int n)
{
    if (n == 1)
        return 0;
    else if (n % 2 == 0)
        return 1 + collatz(n / 2);
    else
        return 1 + collatz(3 * n + 1);
}
