#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .jpeg header
const int BLOCK_SIZE = 512;
// Bytes allocated for name of output image.
const int IMG_NAME = 8;

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover infile\n");
        return 1;
    }
    FILE *infile = fopen(argv[1], "r");
    if (infile == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 1;
    }

    uint8_t buffer[BLOCK_SIZE];
    // Allocate storage for filename string.
    char *filename = malloc(IMG_NAME);

    // For counting name that will appear in output images.
    int img_count = 0;
    FILE *img = NULL;
    while (fread(buffer, BLOCK_SIZE, 1, infile))
    {
        // Copy image name to file name with current count.
        sprintf(filename, "%03d.jpg", img_count);

        // If we find a new jpg(these are the first few bytes of a jpg always).
        //  if previous image is open, close it and write new image data.
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            if (img != NULL)
            {
                fclose(img);
            }
            img = fopen(filename, "w");
            if (img == NULL)
            {
                printf("Could not create output file %s\n", filename);
                free(filename);
                fclose(infile);
                return 1;
            }
            img_count++;
        }
        // If a file is already open, continue writing data to it.
        if (img != NULL)
        {
            fwrite(buffer, BLOCK_SIZE, 1, img);
        }
    }

    // Close files and free memory.
    fclose(img);
    fclose(infile);
    free(filename);
    return 0;
}
