#include <cs50.h>
#include <stdio.h>

void print_hashes(int n);

int main(void)
{
    // Handle input.
    int n;
    do
    {
        n = get_int("Height: ");
    }
    while (n < 1 || n > 8);

    // Display pattern using loops.
    for (int i = 0; i < n; i++)
    {
        // Add spaces before to align towards right.
        for (int k = n - 1; k > i; k--)
        {
            printf(" ");
        }

        // Display first triangle.
        print_hashes(i);

        // Two spaces.
        printf("  ");

        // Display second triangle.
        print_hashes(i);

        printf("\n");
    }
}

//====================
// Prints triangle.
//=====================
void print_hashes(int n)
{
    for (int j = 0; j <= n; j++)
    {
        printf("#");
    }
}
