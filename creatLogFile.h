#ifndef CREAT_LOG_FILE_H
#define CREAT_LOG_FILE_H

#include "listFuncs.h"

#include <stdio.h>

void creatStartGraph (FILE* log_file);
void creatMainNodes  (FILE* log_file, list_t* list);
void creatInvisibleRibs (FILE* log_file, list_t* list);
void creatRibs (FILE* log_file, list_t* list);
FILE* creatLogFile (list_t* list, int count_log_files);
FILE* openLogFile (int count_log_files);
isError_t clearFile (const char* filename);
void creatDotFile (FILE* log_file, list_t* list, int count_log_files);




#endif // CREAT_LOG_FILE_H
