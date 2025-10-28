#ifndef SAFETY_OF_LIST_H
#define SAFETY_OF_LIST_H

#include "errors.h"

typedef struct
{
    const char* file_name;
    const char* func_name;
    int line;
} func_data;


void setError (error_t error);
void printErrors();
void printList (list_t* list);
void creatLogFile (list_t* list);
isError_t listVerify (list_t* list, const char* file_name, const char* func_name, int line);
void listDump (list_t* list, func_data* f_data, int global_code_error);

#endif // SAFETY_OF_LIST_H
