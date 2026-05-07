#ifndef SAFETY_OF_LIST_H
#define SAFETY_OF_LIST_H

#include "errors.h"

#include <stdio.h>

typedef struct
{
    const char* file_name;
    const char* func_name;
    int line;
} func_data;

void printErrors();
void setError  (error_t error);
void printList (list_t* list);
void listDump  (list_t* list, func_data* f_data, int global_code_error);
isError_t listVerify (list_t* list, const char* file_name, const char* func_name, int line);
void printMainInfoList (FILE* log_file_html, list_t* list);
void printErrorsInLog  (FILE* log_file_html, int global_code_error);
void printStartDump    (FILE* log_file_html, func_data* f_data, int count_log_files);


#endif // SAFETY_OF_LIST_H
