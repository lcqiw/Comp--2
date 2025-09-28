#ifndef MY_STRING_H
#define MY_STRING_H

#include <stdio.h>
#include "status.h"

#define MY_STRING void*
 struct my_string
{
  int size;
  int capacity;
  char* data;
 };

typedef struct my_string My_string;

/*num status {SUCCESS, FAILURE};
typedef enum status Status;

enum boolean { FALSE, TRUE};
typedef enum boolean Boolean;*/

MY_STRING my_string_init_c_string(const char* c_string);
int my_string_get_capacity(MY_STRING hMy_string);
int my_string_get_size(MY_STRING hMy_string);
int my_string_compare(MY_STRING hLeft_string, MY_STRING hRight_string);


//Precondition: None                                                                                                                                                                                                                                                                       
//Postcondition: Allocate space for a string object that represents the empty                                                                                                                                                                                                              
// string. The string will have capacity 7 and size 0 by default. A copy of                                                                                                                                                                                                                
// the address of the opaque object will be returned on success and NULL on// failure.                                                                                                                                                                                                     
MY_STRING my_string_init_default(void);
//Precondition: phMy_string holds the address of a valid handle to a MY_STRING // object.                                                                                                                                                                                                  
//Postcondition: The memory used for the MY_STRING object has be reclaimed by                                                                                                                                                                                                              
// the system and the handle referred to by the pointer phMy_string has been                                                                                                                                                                                                               
// set to NULL                                                                                                                                                                                                                                                                             
void my_string_destroy(MY_STRING* hMy_string);
Status my_string_extraction(MY_STRING hMy_string, FILE* fp);
Status  my_string_insertion(MY_STRING hMy_string, FILE* fp);
Status my_string_push_back(MY_STRING hMy_string, char item);

#endif

