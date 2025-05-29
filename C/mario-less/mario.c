#include <cs50.h>
#include <stdio.h>

int get_positive_int(void);

int main(void)
{
    int height = get_positive_int();


    for (int i = 0; i < height; i++)
    {
        printf("#");
    }
    printf("\n");
}

// Ask for proper input
int get_positive_int(void)
{
    int height;
    do
    {
        height = get_int("Insert height of a Pyramid: \n");
        if (height < 1)
        {
            printf("Improper height of a Pyramid in input\n\n");
        }
    }
    while (height < 1);
    return height;
}
