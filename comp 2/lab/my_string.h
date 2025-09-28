#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdio.h>
#include "generic.h"
#include "status.h"
typedef void* MY_STRING;

MY_STRING my_string_init_default(void);//                                                                                                                                                                                                                                                                                                                                  

MY_STRING my_string_init_c_string(const char* str);//                                                                                                                                                                                                                                                                                                                      

int my_string_get_size(MY_STRING hMy_string);//                                                                                                                                                                                                                                                                                                                            

int my_string_get_capacity(MY_STRING hMy_string);//                                                                                                                                                                                                                                                                                                                        

int my_string_compare(MY_STRING hLeft_string, MY_STRING hRight_string);//                                                                                                                                                                                                                                                                                                  
//void my_string_swap(MY_STRING hLeft_string, MY_STRING hRight_string);                                                                                                                                                                                                                                                                                                    

//void my_string_empty(Item* pLeft, Item Right);

void my_string_destroy(Item* pItem);//                                                                                                                                                                                                                                                                                                                                     
void  my_string_assignment(Item* pLeft, Item Right);

GameStatus my_string_extraction(MY_STRING hMy_string, FILE* fp);//                                                                                                                                                                                                                                                                                                         
GameStatus my_string_insertion(MY_STRING hMy_string, FILE* fp);//                                                                                                                                                                                                                                                                                                          

GameStatus my_string_push_back(MY_STRING hMy_string, char item);//                                                                                                                                                                                                                                                                                                         
GameStatus my_string_pop_back(MY_STRING hMy_string);//                                                                                                                                                                                                                                                                                                                     
char* my_string_at(MY_STRING hMy_string, int index);//                                                                                                                                                                                                                                                                                                                     
char* my_string_c_str(MY_STRING hMy_string);//                                                                                                                                                                                                                                                                                                                             

GameStatus my_string_concat(MY_STRING hResult, MY_STRING hAppend);//                                                                                                                                                                                                                                                                                                       
GameBoolean my_string_empty(MY_STRING hMy_string);//                                                                                                                                                                                                                                                                                                                       

GameBoolean check_if_used( MY_STRING guess_list, char c );

GameStatus get_word_key_value( MY_STRING current_word_family, MY_STRING new_key, MY_STRING word, char guess );
const char* my_string_get_data(MY_STRING hMy_string);
#endif

