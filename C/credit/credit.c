#include <cs50.h>
#include <math.h>
#include <stdio.h>

// Prototypes
long get_positive_long(void);                 // Only positive non zero number
int get_int_len(long value);                  // Length of a card number
double pow(double x, double y);               // Power of a number ^
int first_2_numbers(long number, int length); // Get 2 first numbers

// Main function
int main(void)
{
    long card = get_positive_long();
    int len_card = get_int_len(card);

    int sum_numbers_second = 0; // Initialize sum to 0
    int sum_numbers_first = 0;  // Initialize sum_all to 0

    for (int i = 0; i < len_card;
         i++) // Takes number one by one (let's say "i" is a reverse index of a number)
    {
        double number =
            (card % (long) pow(10, i + 1)) / (long) pow(10, i); // Math takes corresponding number

        if (i % 2 == 0) // Checks parity of this number (by reverse index)
        {
            sum_numbers_first += number;
        }
        else
        {
            if (number >= 5)   // If number will make it 2 digit number after multiply by 2, then I
                               // know exactly what to change it for ex. 7 -> 14 -> 1+4 = 5
            {                  // All of them are BEFORE MULTIPLICATION!!!
                number -= 4.5; // ex. 5 -> 0.5 (4.5 difference) and SO ON!!
            }
            sum_numbers_second += number * 2; // Sum products of numbers second-to-last digit
        }
    }

    if ((sum_numbers_first + sum_numbers_second) % 10 == 0) // If it is divisible by 10, then
    {
        int f2n = first_2_numbers(card, len_card);
        if ((f2n == 34 || f2n == 37) && len_card == 15)
        {
            printf("AMEX\n");
        }
        else if (51 <= f2n && f2n <= 55 && len_card == 16)
        {
            printf("MASTERCARD\n");
        }
        else if ((f2n / 10) == 4 && (len_card == 13 || len_card == 16))
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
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

// Returns length of a number
int get_int_len(long value)
{
    int i = 1;
    while (value > 9) // Checks if only one digit left
    {
        i++;
        value /= 10; // Takes left of a number ex. 352.5 --> 352
    }
    return i;
}

// I know 2 first numbers
int first_2_numbers(long number, int length)
{
    return (number / (long) pow(10, length - 2));
}
