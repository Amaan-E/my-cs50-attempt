/*
In a file called scrabble.c in a folder called scrabble, implement a program in C that determines
 the winner of a short Scrabble-like game. Your program should prompt for input twice:
 once for “Player 1” to input their word and once for “Player 2” to input their word.
 Then, depending on which player scores the most points, your program should either print
 “Player 1 wins!”, “Player 2 wins!”, or “Tie!” (in the event the two players score equal points).

 For example, if we wanted to score the word “CODE”, we would note that the ‘C’ is worth 3 points,
 the ‘O’ is worth 1 point, the ‘D’ is worth 2 points, and the ‘E’ is worth 1 point.
 Summing these, we get that “CODE” is worth 7 points.
*/

// For get_string.
#include <cs50.h>
// For toupper.
#include <ctype.h>
// For printf, etc.
#include <stdio.h>

int main(void)
{
    // Stores Player 1 and 2 words.
    string word[2];
    // Takes Player 1 and 2 words stores them.
    for (int i = 0; i < 2; i++)
    {
        word[i] = get_string("Player %d: ", i + 1);
    }

    // score[] stores the all the score values.
    int score[] = {1, 2, 3, 4, 5, 8, 10};
    // player_score[] stores the calculated scores of the players.
    int player_score[] = {0, 0};

    // Two loops step through the two dimensional array.
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; word[i][j]; j++)
        {
            // Convert lower case to upper case and compares and stores all score
            //  values for each letter.
            switch (toupper(word[i][j]))
            {
                case 'A':
                case 'E':
                case 'I':
                case 'L':
                case 'N':
                case 'O':
                case 'R':
                case 'S':
                case 'T':
                case 'U':
                    // Add score to already stored value;
                    player_score[i] += score[0];
                    break;
                case 'B':
                case 'C':
                case 'M':
                case 'P':
                    player_score[i] += score[2];
                    break;
                case 'D':
                case 'G':
                    player_score[i] += score[1];
                    break;
                case 'F':
                case 'H':
                case 'V':
                case 'W':
                case 'Y':
                    player_score[i] += score[3];
                    break;
                case 'J':
                case 'X':
                    player_score[i] += score[5];
                    break;
                case 'K':
                    player_score[i] += score[4];
                    break;
                case 'Q':
                case 'Z':
                    player_score[i] += score[6];
                    break;
                default:
                    break;
            }
        }
    }

    // Compares player scores and displays the winner or a tie.
    if (player_score[0] > player_score[1])
    {
        printf("Player 1 wins!\n");
    }
    else if (player_score[0] < player_score[1])
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }

    // Successful program execution.
    return 0;
}
