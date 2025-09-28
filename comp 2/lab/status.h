#ifndef STATUS_H
#define STATUS_H

typedef enum
  {
    GAME_IN_PROGRESS,
    GAME_WON,
    GAME_LOST
} GameStatus;


typedef enum
  {
    GAME_FALSE,
    GAME_TRUE
} GameBoolean;


typedef struct
{
    int remaining_guesses;
    int word_length;
    char *current_word;
    char *guessed_letters;
    char **word_list;
    GameStatus status;
} GameState;


void initialize_game(GameState *game, int word_length, int max_guesses);


void update_status(GameState *game, int found_letter);

void print_game_status(GameState *game);


GameBoolean is_game_over(GameState *game);

#endif

