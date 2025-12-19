/*
    length, checksum, identifying digits of credit cards using Luhn's algorithm.
*/

#include <cs50.h>
#include <stdio.h>

int checksum(long q);
int accessdigit_l(long q, int length);
void card_type(long n, int card_length);
void print_invalid(void);

int main(void)
{
    long n;
    n = get_long("Number: ");
    card_type(n, checksum(n));
}

/*
======================================================================
checksum

  Uses Luhn’s Algorithm to verify card and returns length of card.
======================================================================
*/
int checksum(long q)
{
    // sum of even digits.
    int sumE = 0;
    // sum of odd digits.
    int sumO = 0;
    // i will be length of card.
    int i;
    // A loop to seperate digits, where number is divided by 10 till quotient becomes zero
    //   and each remainder gives us the subsequent digit starting from last.
    // Quotient removes removes one digits from number every iteration.
    for (i = 0; q; i++)
    {
        // r is the remainder.
        int r = q % 10;
        // We take even digits of number here.
        if (!(i % 2))
        {
            sumE += (r);
        }
        // We take odd digits of number here.
        if (i % 2)
        {
            // For: Now let’s add those products’ digits (i.e., not the products themselves)
            // together. By divding by 10, we find out if it is a two digit number.
            if ((r * 2) / 10)
            {
                // Twice r for adding individual digits to sum.
                int t = r * 2;
                // A loop to get individual digits of sum.
                while (t)
                {
                    sumO += t % 10;
                    t = t / 10;
                }
            }
            else
            {
                sumO += (r * 2);
            }
        }
        q = q / 10;
    }
    if ((sumE + sumO) % 10)
    {
        print_invalid();
        return 0;
    }

    return i;
}

/*
====================
card_type

    American Express uses 15-digit numbers,
    MasterCard uses 16-digit numbers,
    Visa uses 13- and 16-digit numbers.

    All American Express numbers start with 34 or 37.
    Most MasterCard numbers start with 51, 52, 53, 54, or 55.
    Visa numbers start with 4.
====================
*/

void card_type(long n, int card_length)
{
    // For invalid card length, we don't bother checking any conditions.
    if (card_length == 0)
    {
        return;
    }
    else if (card_length == 15)
    {
        if (accessdigit_l(n, 15) == 3 && (accessdigit_l(n, 14) == 4 || accessdigit_l(n, 14) == 7))
        {
            printf("AMEX\n");
        }
        else
        {
            print_invalid();
        }
    }
    // else if(card_length == 16)
    else if (card_length >= 13 && card_length <= 16)
    {
        if (accessdigit_l(n, 16) == 5 &&
            (accessdigit_l(n, 15) == 1 || accessdigit_l(n, 15) == 2 || accessdigit_l(n, 15) == 3 ||
             accessdigit_l(n, 15) == 4 || accessdigit_l(n, 15) == 5))
        {
            printf("MASTERCARD\n");
        }
        else
        {
            // q or quotient is divided by 10 till it becomes zero.
            long q = n;
            // We divide r by 10 and obtain the remainder till we get our number.
            int r;
            while (q)
            {
                r = q % 10;
                q = q / 10;
            }
            if (r == 4)
            {
                printf("VISA\n");
            }
            else
            {
                print_invalid();
            }
        }
    }
    else
    {
        print_invalid();
    }
}

/*
====================================================
accessdigit_l

  Returns certain digit of a number based on input.
====================================================
*/
int accessdigit_l(long q, int length)
{
    // r is used as the remainder of last digit(based on length).
    int r;
    for (int i = 0; i < length; i++)
    {
        r = q % 10;
        q = q / 10;
    }
    return r;
}

/*
============================
print_invalid

  Prints INVALID on screen.
============================
*/
void print_invalid(void)
{
    printf("INVALID\n");
}
