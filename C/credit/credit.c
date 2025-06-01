#include <cs50.h>
#include <math.h>
#include <stdio.h>

// Prototypes
long get_positive_long(void);
int get_int_len (int value);
double pow(double x, double y);


// Main function
int main(void)
{
    long card = get_positive_long(); // Only positive non zero number
    int len_card = get_int_len(card); // Length of a card number

    for (int i = 0; i < len_card; i++)
    {
        printf("wynik: %ld\n", (card % (int) pow(10, i + 1)) / (int) pow(10, i));
    }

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


int get_int_len (int value)
{
  int l = 1;
    while(value > 9) // Checks if only one digit left
    {
        l++;
        value /= 10; // Takes left of a number ex. 352.5 --> 352
    }
  return l;
}



