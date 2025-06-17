#include "helpers.h"
#include "math.h"

// Prototype
void swap_pixel(RGBTRIPLE *a, RGBTRIPLE *b);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int blue = image[i][j].rgbtBlue;
            int green = image[i][j].rgbtGreen;
            int red = image[i][j].rgbtRed;

            int avg = round((blue + green + red) / 3.0);

            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // Last pixel
            RGBTRIPLE *pixel_1 = &image[i][j];
            RGBTRIPLE *pixel_2 = &image[i][width - j - 1];
            swap_pixel(pixel_1, pixel_2);
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // Blur algorithm kernel 3x3
    // Inside Pixel by Pixel initialize
    int sum_B; // Sum Blue
    int sum_G; // Sum Green
    int sum_R; // Sum blue
    int sum_n; // Neighbors

    // Take each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sum_B = 0; // Reset to zero
            sum_G = 0; // Reset to zero
            sum_R = 0; // Reset to zero
            sum_n = 0; // Reset to zero

            // 1. Check grid 3x3 centered on (i, j)
            for (int a = i - 1; a <= i + 1; a++)
            {
                for (int b = j - 1; b <= j + 1; b++)
                {
                    // 2. Check boundaries
                    if (a < 0 || b < 0 || a >= height || b >= width)
                        continue; // Next iteration

                    // 3. Sum average
                    sum_B += copy[a][b].rgbtBlue;
                    sum_G += copy[a][b].rgbtGreen;
                    sum_R += copy[a][b].rgbtRed;
                    sum_n++;
                }
            }

            // 4. Average and set color to pixel
            image[i][j].rgbtBlue = round(sum_B / (float) sum_n);
            image[i][j].rgbtGreen = round(sum_G / (float) sum_n);
            image[i][j].rgbtRed = round(sum_R / (float) sum_n);
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // Sobel operator two kernels 3x3
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    // Inside Pixel by Pixel initialize
    int sum_Bx; // Sum Blue X
    int sum_Gx; // Sum Green X
    int sum_Rx; // Sum blue X

    int sum_By; // Sum Blue Y
    int sum_Gy; // Sum Green Y
    int sum_Ry; // Sum blue Y

    int blue;  // Blue edge
    int green; // Green edge
    int red;   // Red edge

    int x; // Converts (a,b) neighbors to 3x3 array (0,1,2)
    int y; // Converts (a,b) neighbors to 3x3 array (0,1,2)

    // Take each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sum_Bx = 0; // Reset to zero
            sum_Gx = 0; // Reset to zero
            sum_Rx = 0; // Reset to zero

            sum_By = 0; // Reset to zero
            sum_Gy = 0; // Reset to zero
            sum_Ry = 0; // Reset to zero

            // 1. Check grid 3x3 centered on (i, j)
            for (int a = i - 1; a <= i + 1; a++)
            {
                for (int b = j - 1; b <= j + 1; b++)
                {
                    // 2. Check boundaries
                    if (a < 0 || b < 0 || a >= height || b >= width)
                        continue; // Skips pixels (also treats as 0 since "0 * something == 0")

                    /* 2b. (x, y) array indices dependends of (a, b) neighbors

                       Each neighbor RGB needs to be multiplied by
                       corresponding number in
                       kernel:              modified neighbor: (a-i, b-j)
                       0, 1, 2 indices      -1, 0, 1

                       for kernel: (a-i+1, b-j+1)

                       It holds convention for 3x3 x 3x3 matrix
                       multiplication like system
                    */
                    x = a - i + 1;
                    y = b - j + 1;

                    // 3. Calculate kernel values
                    sum_Bx += Gx[x][y] * copy[a][b].rgbtBlue;
                    sum_Gx += Gx[x][y] * copy[a][b].rgbtGreen;
                    sum_Rx += Gx[x][y] * copy[a][b].rgbtRed;

                    sum_By += Gy[x][y] * copy[a][b].rgbtBlue;
                    sum_Gy += Gy[x][y] * copy[a][b].rgbtGreen;
                    sum_Ry += Gy[x][y] * copy[a][b].rgbtRed;

                    // End of 3x3 grid
                }
            }
            // For each pixel continuation...
            // 4. Merge Gx, Gy for each color channel
            blue = round(sqrt(pow(sum_Bx, 2) + pow(sum_By, 2)));
            green = round(sqrt(pow(sum_Gx, 2) + pow(sum_Gy, 2)));
            red = round(sqrt(pow(sum_Rx, 2) + pow(sum_Ry, 2)));

            // 5. Cap all colors
            if (blue > 255)
                blue = 255;
            if (green > 255)
                green = 255;
            if (red > 255)
                red = 255;

            // 6. Assign values
            image[i][j].rgbtBlue = blue;
            image[i][j].rgbtGreen = green;
            image[i][j].rgbtRed = red;
        }
    }
    return;
}

// Swap pixel
void swap_pixel(RGBTRIPLE *a, RGBTRIPLE *b)
{
    RGBTRIPLE tmp = *a;
    *a = *b;
    *b = tmp;
}
