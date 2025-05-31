#include <cs50.h>
#include <stdio.h>

// Placeholders
long get_positive_long(void);

// Main function
int main(void)
{
    long card = get_positive_long();

    printf("%li\n", (card % 100) / 10);

    printf("AMEX\n");
    printf("MASTERCARD\n");
    printf("VISA\n");
    printf("INVALID\n");
}


// Ask for proper input
long get_positive_long(void)
{
    long i;
    do
    {
        i = get_long("Card number: ");
        if (i < 0)
        {
            printf("Check card number in input!\n\n");
        }
    }
    while (i < 0);
    return i;
}
