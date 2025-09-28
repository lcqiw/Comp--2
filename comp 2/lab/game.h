#ifndef GAME_H
#define GAME_H
#define MAX_WORD_LENGTH 30

void load_dictionary(const char *filename, GENERIC_VECTOR dictionary[MAX_WORD_LENGTH]);
void play_hangman();

#endif
