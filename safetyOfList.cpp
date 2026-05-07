#include "creatLogFile.h"
#include "errors.h"
#include "listFuncs.h"
#include "safetyOfList.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define NUMBER_ERRORS 6
#define VALUE_CANARY_DATA 6664
#define VALUE_CANARY_NEXT 4095
#define VALUE_CANARY_PREV 16383
storageListErrors errors[NUMBER_ERRORS] = { {HAVE_N0_ERRORS,             code_HAVE_N0_ERRORS,             "you have no any error!!!!",      true },
                                            {ERR_FAIL_INIT,              code_ERR_FAIL_INIT,              "failed to initialisate list",    false},
                                            {ERR_FAIL_CREAT_CANARY,      code_ERR_FAIL_CREAT_CANARY,      "failed to creat canary in list", false},
                                            {ERR_INV_VALUE_FREE,         code_ERR_INV_VALUE_FREE,         "invalid value of free",          false},
                                            {ERR_DEL_FIRST_ELEM,         code_ERR_DEL_FIRST_ELEM,         "you can't delete 0 element!",    false},
                                            {ERR_FAIL_CLEAR_LOG_FILE,    code_ERR_FAIL_CLEAR_LOG_FILE,    "failed to clear html log file",  false} };

int count_log_files = 0;

void setError (error_t error)
{

    errors[0].isError = false;
    for (int index = 1; index < NUMBER_ERRORS; index++)
    {
        if (errors[index].error == error)
        {
            errors[index].isError = true;
        }
    }

    return;
}

void printErrors()
{
    for (int index = 1; index < NUMBER_ERRORS; index++)
    {
        if (errors[index].isError)
        {
            fprintf(stderr, "ERROR: %s\n", errors[index].decsription);
        }
    }

    return;
}

void listDump (list_t* list, func_data* f_data, int global_code_error, int count_log_files)
{
    FILE* log_file_html = fopen("logList.html", "a");
    #ifndef NDEBUG
    assert(log_file_html && f_data);
    #endif

    FILE* log_file = creatLogFile(list, count_log_files);
    creatDotFile(log_file, list, count_log_files);

    printStartDump(log_file_html, f_data, count_log_files);
    printErrorsInLog(log_file_html, global_code_error);

    if (list == nullptr)
    {
        fprintf(log_file_html, "list [%p]\n", list);
        fprintf(log_file_html, "FATAL ERROR\n\n");

        return;
    }
    if (list->data != nullptr && list->next != nullptr && list->prev != nullptr)
    {
        if (list->capacity > 0)
        {
            printMainInfoList(log_file_html, list);
        }
    }
    fprintf(log_file_html, "IMAGE\n");
    fprintf(log_file_html, "<img src=\"./images/logFile_%d.png\" width=\"%d\" alt=\"DUMP %d\"/>\n\n", count_log_files, 2000, count_log_files);

    fprintf(log_file_html, "-----------------------------------END-listDump------------------------\n\n");
    fprintf(log_file_html, "</pre>\n");

    fclose(log_file_html);

    return;
}

void printList (list_t* list)
{
    FILE* output_file = stdout;

    #ifndef NDEBUG
    assert(output_file);
    #endif

    fprintf(output_file, "-----------------------------------printList------------------------\n\n");
    fprintf(output_file, "data: ");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(output_file, "[%d] %lf ", index, list->data[index]);
        if (index % 10 == 0 && index != 0) fprintf(output_file, "\n\t");
    }
    printf("\n\n");

    fprintf(output_file, "next: ");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(output_file, "[%d] %d ", index, list->next[index]);
    }
    printf("\n\n");

    fprintf(output_file, "prev: ");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(output_file, "[%d] %d ", index, list->prev[index]);
    }
    fprintf(output_file, "\nHEAD = %d TAIL = %d FREE = %d\n", list->head, list->tail, list->free);
    printf("\n---------------------------------------------End-printList------------------------\n\n");

    return;
}

isError_t listVerify (list_t* list, const char* file_name, const char* func_name, int line)
{
    int global_code_error = 0;
    func_data f_data = {file_name, func_name, line};
    count_log_files++;
    listDump(list, &f_data, global_code_error, count_log_files);
    if (list == nullptr)
    {
        count_log_files++;
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_FAIL_INIT].isError = true;
        global_code_error |= code_ERR_FAIL_INIT;
        listDump(list, &f_data, global_code_error, count_log_files);
        return HAVE_ERROR;
    }
    if (list->data[0] != VALUE_CANARY_DATA)
    {
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_FAIL_CREAT_CANARY].isError = true;
        global_code_error |= ERR_FAIL_CREAT_CANARY;
    }
    if (list->next[0] != VALUE_CANARY_NEXT)
    {
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_FAIL_CREAT_CANARY].isError = true;
        global_code_error |= ERR_FAIL_CREAT_CANARY;
    }
    if (list->prev[0] != VALUE_CANARY_PREV)
    {
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_FAIL_CREAT_CANARY].isError = true;
        global_code_error |= ERR_FAIL_CREAT_CANARY;
    }
    if (list->free <= 0)
    {
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_INV_VALUE_FREE].isError = true;
        global_code_error |= ERR_INV_VALUE_FREE;
    }
    if (errors[HAVE_N0_ERRORS].isError == false)
    {
        count_log_files++;
        listDump(list, &f_data, global_code_error, count_log_files);
        return HAVE_ERROR;
    }


    return NO_ERRORS;
}

void printMainInfoList (FILE* log_file_html, list_t* list)
{
    fprintf(log_file_html, "data [%p]:\n", &list->data);
    fprintf(log_file_html, "canary in data = %lf (should be %d)\n", list->data[0], VALUE_CANARY_DATA);
    fprintf(log_file_html,"{\n");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(log_file_html, "\t[%d] = %lf", index, list->data[index]);
        if (list->prev[index] == -1)
        {
            fprintf(log_file_html, "<------- FREE");
        }
        fprintf(log_file_html, "\n");
    }
    fprintf(log_file_html,"}\n");
    fprintf(log_file_html, "next [%p]:\n", &list->next);
    fprintf(log_file_html, "canary in next = %d (should be %d)\n", list->next[0], VALUE_CANARY_NEXT);
    fprintf(log_file_html, "{\n");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(log_file_html, "\t[%d] = %d", index, list->next[index]);
        if (list->prev[index] == -1)
        {
            fprintf(log_file_html, "<------- NEXT FREE");
        }
        if (list->next[index] == 0)
        {
            fprintf(log_file_html, "<------- END OF LIST");
        }
        fprintf(log_file_html, "\n");
    }
    fprintf(log_file_html, "}\n");
    fprintf(log_file_html, "prev [%p]:\n", &list->prev);
    fprintf(log_file_html, "canary in prev = %d (should be %d)\n", list->prev[0], VALUE_CANARY_PREV);
    fprintf(log_file_html,"{\n");
    for (index_t index = 0; index < list->capacity; index++)
    {
        fprintf(log_file_html, "\t[%d] = %d", index, list->prev[index]);
        if (index == list->tail)
        {
            fprintf(log_file_html, "<------- TAIL");
        }
        fprintf(log_file_html, "\n");
    }
    fprintf(log_file_html,"}\n");

    return;
}

void printErrorsInLog (FILE* log_file_html, int global_code_error)
{
    #ifndef NDEBUG
    assert(log_file_html);
    #endif

    if (global_code_error)
    {
        fprintf(log_file_html, "error code:\t%d\n", global_code_error);
        fprintf(log_file_html, "ERRORS:\n");
        for (index_t index = 0; index < NUMBER_ERRORS; index++)
        {
            if (errors[index].isError)
            {
                fprintf(log_file_html, "error%d: %s\n", index, errors[index].decsription);
            }
        }
    }

    #ifndef NDEBUG
    assert(log_file_html);
    #endif

    return;
}

void printStartDump (FILE* log_file_html, func_data* f_data, int count_log_files)
{
    #ifndef NDEBUG
    assert(log_file_html && f_data);
    #endif

    fprintf(log_file_html, "<h3 align=\"center\"> ListDump called from %s:%d from func %s</h3>\n", f_data->file_name, f_data->line, f_data->func_name);
    fprintf(log_file_html, "<pre>\n");
    fprintf(log_file_html, "DUMP NUMBER %d\n", count_log_files);
    fprintf(log_file_html, "-----------------------------------listDump------------------------\n\n");

    #ifndef NDEBUG
    assert(log_file_html && f_data);
    #endif

    return;
}
