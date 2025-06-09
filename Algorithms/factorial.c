#include <cs50.h>
#include <stdio.h>

int f(int n);

int main(void)
{
    // Get user's input
    int number;

    do
    {
        number = get_int("Number: ");
    }
    while (number < 0);

    // Call the factorial function
    int result = f(number);
    printf("Factorial of %i is %i.\n", number, result);
}

int f(int n)
{
    if (n == 1)
        return 1;

    return n * f(n - 1);
}
