/*
In a file called substitution.c in a folder called substitution, create a program that enables you
to encrypt messages using a substitution cipher. At the time the user executes the program, they
should decide, by providing a command-line argument, on what the key should be in the secret message
they’ll provide at runtime.
*/

// For get_string.
#include <cs50.h>
// For isspace, isaplha.
#include <ctype.h>
// For round.
#include <math.h>
// For printf, etc.
#include <stdio.h>

int validate_key(string argv[]);
void encipher(string s, string argv[]);

int main(int argc, string argv[])
{
    // If arguments are less than 2, 0 is filename, 1 is argument, 2 is NULL.
    if (argc != 2)
    {
        printf("Usage: %s key\n", argv[0]);
        return 1;
    }
    // If validate_key fails, exit program with code: 0.
    else if (validate_key(argv))
    {
        return 1;
    }

    // Input string.
    string s = get_string("plaintext: ");

    printf("ciphertext: ");
    // Encipher/ Convert string to encrypted.
    encipher(s, argv);
    // Output string.
    printf("%s", s);
    printf("\n");

    return 0;
}

/*
====================
validate_key

  While being case-insensitive, if the key is invalid (as by not containing 26 characters,
containing any character that is not an alphabetic character, or not containing each letter exactly
once), prints an error message and returns 1.
====================
*/
int validate_key(string argv[])
{
    int i = 0;
    // j is 1 because first is not a duplicate of 1 or itself.
    int j = 1;
    while (argv[1][i])
    {
        // If key is not alphabetical.
        if (!isalpha(argv[1][i]))
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        int k = j;
        while (argv[1][k])
        {
            // Ignoring case, check for repeated characters by comparing characters.
            if (toupper(argv[1][i]) == toupper(argv[1][k]))
            {
                printf("Key must not contain repeated characters.\n");
                return 1;
            }
            ++k;
        }
        ++i;
        j++;
    }
    // Key length should be 26.
    if (i < 26 || i > 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    return 0;
}

/*
====================
encipher

  Each alphabetical character in the plaintext(input string) is substituted for the corresponding
character in the ciphertext. Case is also preserved.
====================
*/
void encipher(string s, string argv[])
{
    // An uppercase alphabet array, its index is useful.
    char alphabet_upper[26] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
                               'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
    int i = 0;
    // Traverse through string;
    while (s[i])
    {
        int j = 0;
        // Traverse through argument or key.
        while (argv[1][j])
        {
            // if (isalpha(s[i]))
            // Using alphabet_upper index for replacement from key, So indices fit perfectly.
            if (toupper(s[i]) == alphabet_upper[j])
            {
                // Correctly replace lowercase with lowercase and uppercase with uppercase.
                if (islower(s[i]))
                {
                    s[i] = tolower(argv[1][j]);
                }
                else
                {
                    s[i] = toupper(argv[1][j]);
                }
                break;
            }
            j++;
        }
        ++i;
    }
}
