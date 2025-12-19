// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// for strcasecmp
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
// const unsigned int N = 26;
const unsigned int N = 49991;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    /*   int index = hash(word);
        // TODO
        int len = strlen(word);
        char s[len + 1];
        int i;
        for (i = 0; word[i]; i++)
        {
            s[i] = toupper(word[i]);
        }
        s[i] = '\0';

        //    for (node *cur = table[hash(word)]; cur != NULL; cur = cur->next)
        for (node *cur = table[index]; cur != NULL; cur = cur->next)
        {
            int l = strlen(cur->word);
            char t[l + 1];
            int j;
            for (j = 0; cur->word[j]; j++)
            {
                t[j] = toupper(cur->word[j]);
            }
            t[j] = '\0';
            if (!(strcmp(s, t)))
            {
                return true;
            }
        }

        return false;
    */
    for (node *cur = table[hash(word)]; cur != NULL; cur = cur->next)
    {
        if (!(strcasecmp(word, cur->word)))
        {
            return true;
        }
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    // return toupper(word[0]) - 'A';
    /*
        unsigned int sum = 0;
        for (unsigned int i = 0; word[i] != '\0'; i++)
        {
            sum += word[i];
        }
        if (sum < N)
        {
            return sum;
        }
        else
        {
            return sum % N;
        }
    */
    /*for (unsigned int i = 0, j = 0; word[i]; i++) {
        hash = (word[i] % N) + (j * word[i] % N - (N * 0.2f));
        }
        return hash % N;
     */
    // I have read somewhere, prime numbers lead to a more even distribution.
    unsigned int sum = 0;
    unsigned int mul = 1;
    unsigned int prime[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
    for (unsigned int i = 0; word[i]; i++)
    {
        sum += tolower(word[i]);
        mul *= tolower(word[i]) * prime[i < 11 ? i : 10];
    }
    return (sum % N + mul % N + strlen(word) % N) % N;
}

// unsigned int count = 0;
// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO

    // Open dictionary
    FILE *source = fopen(dictionary, "r");
    if (!source)
    {
        printf("Could not open %s.\n", dictionary);
        return false;
    }

    // Array to hold each word.
    char s[LENGTH + 1];

    while (fscanf(source, "%s", s) == 1)
    {
        node *n = malloc(sizeof(node));
        if (!n)
        {
            printf("Could not allocate memory for node.\n");
            fclose(source);
            return false;
        }

        // Copy each read word to node's word.
        strcpy(n->word, s);

        //        count++;

        // n->next = NULL;

        // index = hash(s);
        // Update linked list with head as array of nodes(table).
        n->next = table[hash(s)];
        table[hash(s)] = n;
    }

    // Close text
    fclose(source);

    return true;
    // return false;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    unsigned int count = 0;
    for (int i = 0; i < N; i++)
    {
        // Apparently, table being a global variable result it automatically being initialized to
        // NULL.
        if (table[i] != NULL)
        { // && table[i]->word != NULL) {
            for (node *cur = table[i]; cur != NULL; cur = cur->next)
            {
                count++;
            }
        }
    }

    // return 0;
    return count;

    // I can do the other implementaion by declaring a global count and
    // incrementing it in load function and just return count here.
    //   return count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int i = 0; i < N; i++)
    {
        if (table[i] != NULL)
        {
            node *cur = table[i];
            while (cur != NULL)
            {
                node *p = cur;
                cur = cur->next;
                free(p);
            }
        }
    }

    // return false;
    return true;
}
