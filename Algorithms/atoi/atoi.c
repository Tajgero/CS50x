#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int convert(string input);

int main(void)
{
    string input = get_string("Enter a positive integer: ");

    for (int i = 0, n = strlen(input); i < n; i++)
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid Input!\n");
            return 1;
        }
    }

    // Convert string to int
    printf("%i\n", convert(input));
}

int convert(string input)
{
    // Finds last index of this string
    int last_index = 0;
    while (input[last_index + 1] != '\0')
    {
        last_index++;
    }

    // convert last char to int
    int num = input[last_index] - '0'; // 0 -> 48 ex.['3'(51) - '0'(48) = 3(51 - 48)]

    // Remove the last char from the string by moving
    // the null terminator one position to the left
    input[last_index] = input[last_index + 1];

    // Base case (to stop recursive process)
    if (input[last_index] == '\0')
        return 0;

    // Return this value plus 10 times
    // the integer value of the new shortened string (recursively).
    return num + 10 * convert(input);
}
