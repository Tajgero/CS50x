#include <cs50.h>
#include <math.h>
#include <stdio.h>

// Prototypes
long get_positive_long(void);
double pow(double x, double y);

// Main function
int main(void)
{
    long card = get_positive_long();

    for (int i = 0; i < card; i++)
    {
        printf("wynik: %ld\n", (card % (int) pow(10, i + 1)) / (int) pow(10, i));
    }

    printf("%li\n", (card % 1000) / 100);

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
