#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // rgbtRed, rgbtGreen, and rgbtBlue
            // avg stores average color of all 3 colors;
            int avg =
                (round) ((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) /
                         3.0f);
            // each color is assigned the same value;
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // tmp for swapping only current column with last column in the same row.
            // We can image[i][width - j - 1] to image[height - i - 1][width - j - 1] to swap both
            // row and column vertically.
            int tmp = image[i][width - j - 1].rgbtRed;
            image[i][width - j - 1].rgbtRed = image[i][j].rgbtRed;
            image[i][j].rgbtRed = tmp;
            tmp = image[i][width - j - 1].rgbtGreen;
            image[i][width - j - 1].rgbtGreen = image[i][j].rgbtGreen;
            image[i][j].rgbtGreen = tmp;
            tmp = image[i][width - j - 1].rgbtBlue;
            image[i][width - j - 1].rgbtBlue = image[i][j].rgbtBlue;
            image[i][j].rgbtBlue = tmp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Make a copy of original data so we don't calculate average using modified values.
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sumRed = 0, sumGreen = 0, sumBlue = 0;
            int count = 0;
            // The below loops are creating a 3x3 grid.
            // Visualization:
            //    (i-1, j-1), (i-1, j), (i-1, j+1)
            //    (i, j-1), (i, j), (i, j+1)
            //    (i+1, j-1), (i+1, j), (i+1, j+1)
            // This forms a 3x3 grid around the pixel at (i, j).
            for (int k = (i - 1 < 0 ? 0 : i - 1); k <= (i + 1 >= height ? height - 1 : i + 1); k++)
            {
                for (int l = (j - 1 < 0 ? 0 : j - 1); l <= (j + 1 >= width ? width - 1 : j + 1);
                     l++)
                {
                    sumRed += image[k][l].rgbtRed;
                    sumGreen += image[k][l].rgbtGreen;
                    sumBlue += image[k][l].rgbtBlue;
                    count++;
                }
            }
            copy[i][j].rgbtRed = (round) ((float) sumRed / count);
            copy[i][j].rgbtGreen = (round) ((float) sumGreen / count);
            copy[i][j].rgbtBlue = (round) ((float) sumBlue / count);
        }
    }

    // Copy modified data back to original array.
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = copy[i][j];
        }
    }
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Sobel Operator.
            int GxRed = 0, GyRed = 0;
            int GxGreen = 0, GyGreen = 0;
            int GxBlue = 0, GyBlue = 0;
            for (int k = (i - 1 < 0 ? 0 : i - 1); k <= (i + 1 >= height ? height - 1 : i + 1); k++)
            {
                for (int l = (j - 1 < 0 ? 0 : j - 1); l <= (j + 1 >= width ? width - 1 : j + 1);
                     l++)
                {
                    // Define all cases for the sobel operator.
                    if (k == i - 1 && l == j - 1)
                    { // Top-left corner
                        GxRed += (image[k][l].rgbtRed * -1);
                        GxGreen += (image[k][l].rgbtGreen * -1);
                        GxBlue += (image[k][l].rgbtBlue * -1);
                        GyRed += (image[k][l].rgbtRed * -1);
                        GyGreen += (image[k][l].rgbtGreen * -1);
                        GyBlue += (image[k][l].rgbtBlue * -1);
                    }
                    else if (k == i - 1 && l == j)
                    { // Top-center
                        GxRed += (image[k][l].rgbtRed * 0);
                        GxGreen += (image[k][l].rgbtGreen * 0);
                        GxBlue += (image[k][l].rgbtBlue * 0);
                        GyRed += (image[k][l].rgbtRed * -2);
                        GyGreen += (image[k][l].rgbtGreen * -2);
                        GyBlue += (image[k][l].rgbtBlue * -2);
                    }
                    else if (k == i - 1 && l == j + 1)
                    { // Top-right corner
                        GxRed += (image[k][l].rgbtRed * 1);
                        GxGreen += (image[k][l].rgbtGreen * 1);
                        GxBlue += (image[k][l].rgbtBlue * 1);
                        GyRed += (image[k][l].rgbtRed * -1);
                        GyGreen += (image[k][l].rgbtGreen * -1);
                        GyBlue += (image[k][l].rgbtBlue * -1);
                    }
                    else if (k == i && l == j - 1)
                    { // Middle-left
                        GxRed += (image[k][l].rgbtRed * -2);
                        GxGreen += (image[k][l].rgbtGreen * -2);
                        GxBlue += (image[k][l].rgbtBlue * -2);
                        GyRed += (image[k][l].rgbtRed * 0);
                        GyGreen += (image[k][l].rgbtGreen * 0);
                        GyBlue += (image[k][l].rgbtBlue * 0);
                    }
                    else if (k == i && l == j)
                    { // Center pixel
                        GxRed += (image[k][l].rgbtRed * 0);
                        GxGreen += (image[k][l].rgbtGreen * 0);
                        GxBlue += (image[k][l].rgbtBlue * 0);
                        GyRed += (image[k][l].rgbtRed * 0);
                        GyGreen += (image[k][l].rgbtGreen * 0);
                        GyBlue += (image[k][l].rgbtBlue * 0);
                    }
                    else if (k == i && l == j + 1)
                    { // Middle-right
                        GxRed += (image[k][l].rgbtRed * 2);
                        GxGreen += (image[k][l].rgbtGreen * 2);
                        GxBlue += (image[k][l].rgbtBlue * 2);
                        GyRed += (image[k][l].rgbtRed * 0);
                        GyGreen += (image[k][l].rgbtGreen * 0);
                        GyBlue += (image[k][l].rgbtBlue * 0);
                    }
                    else if (k == i + 1 && l == j - 1)
                    { // Bottom-left corner
                        GxRed += (image[k][l].rgbtRed * -1);
                        GxGreen += (image[k][l].rgbtGreen * -1);
                        GxBlue += (image[k][l].rgbtBlue * -1);
                        GyRed += (image[k][l].rgbtRed * 1);
                        GyGreen += (image[k][l].rgbtGreen * 1);
                        GyBlue += (image[k][l].rgbtBlue * 1);
                    }
                    else if (k == i + 1 && l == j)
                    { // Bottom-center
                        GxRed += (image[k][l].rgbtRed * 0);
                        GxGreen += (image[k][l].rgbtGreen * 0);
                        GxBlue += (image[k][l].rgbtBlue * 0);
                        GyRed += (image[k][l].rgbtRed * 2);
                        GyGreen += (image[k][l].rgbtGreen * 2);
                        GyBlue += (image[k][l].rgbtBlue * 2);
                    }
                    else if (k == i + 1 && l == j + 1)
                    { // Bottom-right corner
                        GxRed += (image[k][l].rgbtRed * 1);
                        GxGreen += (image[k][l].rgbtGreen * 1);
                        GxBlue += (image[k][l].rgbtBlue * 1);
                        GyRed += (image[k][l].rgbtRed * 1);
                        GyGreen += (image[k][l].rgbtGreen * 1);
                        GyBlue += (image[k][l].rgbtBlue * 1);
                    }
                }
            }
            // Combine Gx and Gy into a single value using square root and round.
            int red = round(sqrt(GxRed * GxRed + GyRed * GyRed));
            int green = round(sqrt(GxGreen * GxGreen + GyGreen * GyGreen));
            int blue = round(sqrt(GxBlue * GxBlue + GyBlue * GyBlue));

            // Clamp values and copy them.
            copy[i][j].rgbtRed = red > 255 ? 255 : red < 0 ? 0 : red;
            copy[i][j].rgbtGreen = green > 255 ? 255 : green < 0 ? 0 : green;
            copy[i][j].rgbtBlue = blue > 255 ? 255 : blue < 0 ? 0 : blue;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = copy[i][j];
        }
    }
}
