// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>
#include <string.h>

string replace(string txt);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./no-vowels word\n");
        return 1;
    }

    string arg = argv[1];
    string txt = replace(arg);
    printf("%s\n", txt);
}

string replace(string txt)
{
    for (int i = 0, len = strlen(txt); i < len; i++)
    {
        switch (txt[i])
        {
            case 'a':
                txt[i] = (char) '6';
                break;
            case 'e':
                txt[i] = (char) '3';
                break;
            case 'i':
                txt[i] = (char) '1';
                break;
            case 'o':
                txt[i] = (char) '0';
                break;
        }
    }

    return txt;
}
