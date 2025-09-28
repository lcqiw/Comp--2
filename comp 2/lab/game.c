#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generic_vector.h"
#include "my_string.h"
#define MAX_WORD_LENGTH 30
#define NUM_VECTORS 30
#define DICTIONARY_FILE "dictionary.txt"

GENERIC_VECTOR dictionary[NUM_VECTORS];

void load_dictionary(const char *filename, GENERIC_VECTOR dictionary[MAX_WORD_LENGTH])
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Failed to open dictionary file\n");
        return;
    }
    for (int i = 0; i < NUM_VECTORS; i++)
    {
        dictionary[i] = generic_vector_init_default(my_string_empty, my_string_destroy);
    }
    char word[100];
    while (fscanf(file, "%s", word) != EOF)
    {
        int word_length = strlen(word);
        if (word_length >= 1 && word_length <= 29)
        {
            MY_STRING myStr = my_string_init_c_string(word);
            generic_vector_push_back(dictionary[word_length - 1], myStr);
        }
    }
    fclose(file);
}

void print_word_families(GENERIC_VECTOR words)
{
    for (int i = 0; i < generic_vector_get_size(words); i++)
    {
        MY_STRING word = *(MY_STRING*)generic_vector_at(words, i);
        printf("%s\n", my_string_get_data(word));
    }
}

void play_hangman()
{
    int word_length;
    printf("Enter word length (1-29): ");
    scanf("%d", &word_length);
    if (word_length < 1 || word_length > 29 || generic_vector_get_size(dictionary[word_length - 1]) == 0)
    {
        printf("Invalid word length or no words of that length.\n");
        return;
    }
    GENERIC_VECTOR possible_words = dictionary[word_length - 1];
    int remaining_guesses = 6;
    char guessed_letters[26] = {0};
    char current_guess[word_length + 1];
    memset(current_guess, '_', word_length);
    current_guess[word_length] = '\0';
    printf("Welcome to Evil Hangman!\n");
    while (remaining_guesses > 0)
    {
        printf("\nCurrent word: %s\n", current_guess);
        printf("Guessed letters: ");
        for (int i = 0; i < 26; i++)
        {
            if (guessed_letters[i])
            {
                printf("%c ", 'a' + i);
            }
        }
        printf("\nRemaining guesses: %d\n", remaining_guesses);
        printf("Enter your guess (a single letter): ");
        char guess;
        scanf(" %c", &guess);
        if (guess < 'a' || guess > 'z')
        {
            printf("Invalid input! Please enter a letter.\n");
            continue;
        }
        if (guessed_letters[guess - 'a'])
        {
            printf("You already guessed this letter.\n");
            continue;
        }
        guessed_letters[guess - 'a'] = 1;
        GENERIC_VECTOR new_possible_words = generic_vector_init_default(my_string_empty, my_string_destroy);
        int found = 0;
        for (int i = 0; i < generic_vector_get_size(possible_words); i++)
        {
            MY_STRING word = *(MY_STRING*)generic_vector_at(possible_words, i);
            char family[word_length + 1];
            memset(family, '_', word_length);
            family[word_length] = '\0';
            for (int j = 0; j < word_length; j++)
            {
                if (my_string_get_data(word)[j] == guess)
                {
                    family[j] = guess;
                }
            }
            if (strcmp(family, current_guess) == 0)
            {
                found = 1;
                generic_vector_push_back(new_possible_words, word);
            }
        }
        if (!found)
        {
            remaining_guesses--;
            printf("Incorrect guess! You lost a guess.\n");
        }
        else
        {
            possible_words = new_possible_words;
            memcpy(current_guess, new_possible_words, word_length);
        }
        if (strcmp(current_guess, my_string_get_data(possible_words)) == 0)
        {
            printf("\nCongratulations! You've guessed the word: %s\n", current_guess);
            break;
        }
    }
    if (remaining_guesses == 0)
    {
        printf("\nYou've run out of guesses.\n");
    }
}

/*int main(int argc, char* argv[])
{
    load_dictionary(DICTIONARY_FILE);
    play_hangman();
    return 0;
}*/


