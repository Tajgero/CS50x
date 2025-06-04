// Check that a password has at least one lowercase letter, uppercase letter, number and symbol
// Practice iterating through a string
// Practice using the ctype library

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool valid(string password);

int main(void)
{
    string password = get_string("Enter your password: ");
    if (valid(password))
    {
        printf("Your password is valid!\n");
    }
    else
    {
        printf("Your password needs at least one uppercase letter, lowercase letter, number and "
               "symbol\n");
    }
}

// TODO: Complete the Boolean function below
bool valid(string password)
{
    bool upper = 0; // Uppercase letter
    bool lower = 0; // Lowercase letter
    bool n = 0;     // Number
    bool s = 0;     // Symbol

    for (int i = 0, len = strlen(password); i < len; i++)
    {
        char c = password[i]; // Initialize character

        if (isupper(c))
        {
            upper = 1;
        }
        else if (islower(c))
        {
            lower = 1;
        }
        else if (isdigit(c))
        {
            n = 1;
        }
        else if (ispunct(c))
        {
            s = 1;
        }
    }

    if (upper == 1 && lower == 1 && n == 1 && s == 1)
    {
        return true;
    }

    return false;
}
