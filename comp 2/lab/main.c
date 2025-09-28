#include <string.h>
#include "my_string.h"
#include "generic_vector.h"
#include "avl_tree.h"
#include <ctype.h>
#include "game.h"

#define MAX_WORD_LENGTH 30

int main() {
    printf("Loading dictionary...\n");
    load_dictionary("dictionary.txt");

    printf("Welcome to Evil Hangman!\n");
    play_hangman();

    printf("Thanks for playing!\n");
    return 0;
}

/*void load_dictionary(const char *filename, GENERIC_VECTOR dictionary[MAX_WORD_LENGTH]);
void play_game(GENERIC_VECTOR dictionary[MAX_WORD_LENGTH]);

int main(int argc, char* argv[])
{
    GENERIC_VECTOR dictionary[MAX_WORD_LENGTH] = {0};
    load_dictionary("dictionary.txt", dictionary);
    play_game(dictionary);
    return 0;
}

void load_dictionary(const char *filename, GENERIC_VECTOR dictionary[MAX_WORD_LENGTH])
{
    FILE *file = fopen(filename, "r");
    if(file == NULL)
      {
        printf("Unable to open dictionary file");
        exit(1);
    }
    char word[100];
    while(fscanf(file, "%s", word) != EOF)
      {
        int length = strlen(word);
        if(length > 0 && length <= MAX_WORD_LENGTH)
          {
            MY_STRING myWord = my_string_init_c_string(word);
            generic_vector_push_back(&dictionary[length - 1], myWord);
        }
    }
    fclose(file);
    for(int i = 0; i < MAX_WORD_LENGTH; i++)
      {
        printf("Words of length %d: %d words\n", i + 1, generic_vector_get_size(&dictionary[i]));
    }
}

void play_game(GENERIC_VECTOR dictionary[MAX_WORD_LENGTH])
{
    int word_length, guesses;
    char display_word[100];
    int remaining_guesses;
    char guessed_letters[26] = {0};
    int num_guesses = 0;
    do{
        printf("Enter word length (1-29): ");
        scanf("%d", &word_length);
        if(word_length < 1 || word_length > 29 || generic_vector_get_size(&dictionary[word_length - 1]) == 0){
            printf("Invalid word length. Try again.\n");
        }
    }
    while(word_length < 1 || word_length > 29 || generic_vector_get_size(&dictionary[word_length - 1]) == 0);
    do
      {
        printf("Enter number of guesses: ");
        scanf("%d", &guesses);
        if(guesses <= 0)
          {
            printf("Number of guesses must be greater than zero. Try again.\n");
        }
    }
    while(guesses <= 0);
    remaining_guesses = guesses;
    memset(display_word, '_', word_length);
    display_word[word_length] = '\0';
    while(remaining_guesses > 0)
      {
        printf("\nCurrent word: %s\n", display_word);
        printf("Guessed letters: ");
        for(int i = 0; i < 26; i++)
          {
            if(guessed_letters[i])
              {
                printf("%c ", 'A' + i);
            }
        }
        printf("\nRemaining guesses: %d\n", remaining_guesses);
        char guess;
        do
          {
            printf("Enter a letter to guess: ");
            scanf(" %c", &guess);
            guess = tolower(guess);
        }
        while(guess < 'a' || guess > 'z' || guessed_letters[guess - 'a']);
        guessed_letters[guess - 'a'] = 1;
        GENERIC_VECTOR *word_family = &dictionary[word_length - 1];
        int letter_found = 0;
        for(int i = 0; i < generic_vector_get_size(word_family); i++)
          {
            MY_STRING current_word = generic_vector_at(word_family, i);
            for(int i = 0; i < word_length; i++)
              {
                if(my_string_c_str(current_word)[i] == guess)
                  {
                    display_word[i] = guess;
                    letter_found = 1;
                }
            }
        }
        if(!letter_found)
          {
            remaining_guesses--;
        }
        if(strcmp(display_word, my_string_c_str(word_family)) == 0)
          {
            printf("Congratulations! You guessed the word: %s\n", display_word);
            break;
        }
        if(remaining_guesses == 0)
         {
           printf("Sorry, you ran out of guesses. The word was: %s\n", display_word);
        }
    }
}
*/