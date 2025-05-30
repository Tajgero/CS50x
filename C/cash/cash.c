#include <cs50.h>
#include <stdio.h>

// Placeholders
int get_positive_int(void);

// Main function
int main(void)
{
    int q = 0; // Coins counter
    int d = 0; // Coins counter
    int n = 0; // Coins counter
    int p = 0; // Coins counter
    int change = get_positive_int();

    q += change / 25;
    change -= q * 25;
    d += change / 10;
    change -= d * 10;
    n += change / 5;
    change -= n * 5;
    // No need for pennies, when p = change

    q += d + n + change;

    printf("Least amount of coins: %i\n", q);
}

// Ask for proper input
int get_positive_int(void)
{
    int change;
    do
    {
        change = get_int("Change owed: \n");
        if (change < 0)
        {
            printf("Improper amount of change owed in input\n\n");
        }
    }
    while (change < 0);
    return change;
}
