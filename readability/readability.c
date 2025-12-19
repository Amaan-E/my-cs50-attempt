/*
In a file called readability.c in a folder called readability, you’ll implement a program that
calculates the approximate grade level needed to comprehend some text. Your program should print as
output “Grade X” where “X” is the grade level computed, rounded to the nearest integer. If the grade
level is 16 or higher (equivalent to or greater than a senior undergraduate reading level), your
program should output “Grade 16+” instead of giving the exact index number. If the grade level is
less than 1, your program should output “Before Grade 1”.
*/

// For get_string.
#include <cs50.h>
// For isspace, isaplha.
#include <ctype.h>
// For round.
#include <math.h>
// For printf, etc.
#include <stdio.h>

int main(void)
{
    // Input text.
    string text = get_string("Text: ");

    // A counter for letters.
    int letters = 0;
    // A counter for words. Last word is already counted.
    int words = 1;
    // A counter for sentences.
    int sentences = 0;

    // A loop that steps through each character in a string array.
    for (int i = 0; text[i]; ++i)
    {
        // Checks for an alphabet and increments letters.
        if (isalpha(text[i]))
        {
            ++letters;
        }
        // Checks for space.
        else if (isspace(text[i]))
        {
            // Checks if previous character is an alphabet or a punctuation then increments words.
            if (isalpha(text[i - 1]) || ispunct(text[i - 1]))
            {
                ++words;
            }
        }
        // Checks for '?', '.' & '!' characters to mark as sentences.
        else if (text[i] == '?' || text[i] == '.' || text[i] == '!')
        {
            // Checks if previous character is and alphabet and increments sentences.
            if (isalpha(text[i - 1]))
            {
                ++sentences;
            }
        }
    }

    printf("letters: %d, words: %d, sentences: %d\n", letters, words, sentences);

    // Coleman-Liau index
    // index = 0.0588 * L - 0.296 * S - 15.8
    //  where L is the average number of letters
    //  per 100 words in the text, and S is the average number
    //  of sentences per 100 words in the text.

    float index = 0.0588f * ((float) letters / words) * 100 -
                  0.296f * ((float) sentences / words) * 100 - 15.8f;
    printf("index: %f\n", index);

    // Checks for grade levels.
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 1 && index < 16)
    {
        // Rounds to nearest integer and display it.
        printf("Grade %i\n", (int) round(index));
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
}
