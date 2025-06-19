#include <cs50.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK 512

int main(int argc, char *argv[])
{
    // 1. Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover [file]\n");
        return 1;
    }

    // 2. Open the memory card
    FILE *card = fopen(argv[1], "r");

    if (card == NULL)
    {
        printf("Could not open file\n");
        return 1;
    }

    // 3. Create buffer for 512 bytes with unsigned integer for size of byte
    uint8_t buffer[BLOCK];

    // 4. Find memory for files names
    char *file_name = malloc(8);
    if (file_name == NULL)
    {
        printf("Can't allocate memory\n");
        return 1;
    }

    // JPEG helper variables
    int number = 0;
    bool first_jpeg = true;
    bool next_block = false;
    FILE *jpeg;

    // 5. While there's still data left to read from the memory card
    while (fread(buffer, sizeof(uint8_t), BLOCK, card) == BLOCK)
    {
        // 6. Find JPEG file by finding first 4 bytes in total
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {

            // If this new file is initialized at first
            if (first_jpeg)
            {
                // Put file name to buffer (file_name)
                sprintf(file_name, "%03i.jpg", number);

                // 7. Create JPEGs from the data
                jpeg = fopen(file_name, "w");
                if (jpeg == NULL)
                {
                    printf("New jpeg %03i cannot be created\n", number);
                    return 1;
                }
                fwrite(buffer, sizeof(uint8_t), BLOCK, jpeg);
                first_jpeg = false; // Deinitialize header signatures
                next_block = true;  // Tell to search new blocks
            }
            else
            {
                fclose(jpeg);
                first_jpeg = false;
                next_block = true;
                number++;

                // Put next file name to buffer (file_name)
                sprintf(file_name, "%03i.jpg", number);

                // 7. Create next JPEGs from the data
                jpeg = fopen(file_name, "w");
                if (jpeg == NULL)
                {
                    printf("New jpeg %03i cannot be created\n", number);
                    return 1;
                }
                fwrite(buffer, sizeof(uint8_t), BLOCK, jpeg);
            }
        }
        else
        {
            if (next_block)
            {
                fwrite(buffer, sizeof(uint8_t), BLOCK, jpeg);
            }
        }
    }

    // 8. Close all
    free(file_name);
    fclose(jpeg);
    fclose(card);
    return 0;
}
