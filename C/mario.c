#include <cs50.h>
#include <stdio.h>

char make_block(char type, int size);

int main(void)
{
    char block = get_char("Specify type of block: ");
    int size = get_int("Size: ");
    printf("\n");
    make_block(block, size);
}

// Print type of block and it's size
char make_block(char type, int size)
{
    for (int row = 0; row < size; row++)
        {
            for (int col = 0; col < size; col++)
            {
                printf("%c", type);
            }
            printf("\n");
        }
    return type;
}

