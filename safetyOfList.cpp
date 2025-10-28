#include "errors.h"
#include "listFuncs.h"
#include "safetyOfList.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define NUMBER_ERRORS 4
#define VALUE_CANARY_DATA 6664
#define VALUE_CANARY_NEXT 4095
#define VALUE_CANARY_PREV 16383
storageListErrors errors[NUMBER_ERRORS] = { {HAVE_N0_ERRORS,             code_HAVE_N0_ERRORS,             "you have no any error!!!!",      true },
                                            {ERR_FAIL_INIT,              code_ERR_FAIL_INIT,              "failed to initialisate list",    false},
                                            {ERR_FAIL_CREAT_CANARY,      code_ERR_FAIL_CREAT_CANARY,      "failed to creat canary in list", false},
                                            {ERR_INV_VALUE_FREE,         code_ERR_INV_VALUE_FREE,         "invalid value of free",          false} };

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

void listDump (list_t* list, func_data* f_data, int global_code_error)
{
    FILE* text_log_file = fopen("textLogFile.txt", "a");

    #ifndef NDEBUG
    assert(text_log_file && f_data);
    #endif

    fprintf(text_log_file, "-----------------------------------listDump------------------------\n\n");
    fprintf(text_log_file, "listDump was called from %s %s:%d\n", f_data->func_name, f_data->file_name, f_data->line);
    if (global_code_error)
    {
        fprintf(text_log_file, "error code:\t%d\n", global_code_error);
        fprintf(text_log_file, "ERRORS:\n");
        for (index_t index = 0; index < NUMBER_ERRORS; index++)
        {
            if (errors[index].isError)
            {
                fprintf(text_log_file, "error%d: %s\n", index, errors[index].decsription);
            }
        }
    }
    if (list == nullptr)
    {
        fprintf(text_log_file, "list [%p]\n", list);
        fprintf(text_log_file, "FATAL ERROR\n\n");

        return;
    }
    if (list->data != nullptr && list->next != nullptr && list->prev != nullptr)
    {
        if (list->capasity > 0)
        {
            fprintf(text_log_file, "data [%p]:\n", &list->data);
            fprintf(text_log_file, "canary in data = %lf (should be %d)\n", list->data[0], VALUE_CANARY_DATA);
            fprintf(text_log_file,"{\n");
            for (index_t index = 0; index < list->capasity; index++)
            {
                fprintf(text_log_file, "\t[%d] = %lf", index, list->data[index]);
                if (list->prev[index] == -1)
                {
                    fprintf(text_log_file, "<------- FREE");
                }
                fprintf(text_log_file, "\n");
            }
            fprintf(text_log_file,"}\n");
            fprintf(text_log_file, "next [%p]:\n", &list->next);
            fprintf(text_log_file, "canary in next = %d (should be %d)\n", list->next[0], VALUE_CANARY_NEXT);
            fprintf(text_log_file, "{\n");
            for (index_t index = 0; index < list->capasity; index++)
            {
                fprintf(text_log_file, "\t[%d] = %d", index, list->next[index]);
                if (list->prev[index] == -1)
                {
                    fprintf(text_log_file, "<------- NEXT FREE");
                }
                if (list->next[index] == 0)
                {
                    fprintf(text_log_file, "<------- END OF LIST");
                }
                fprintf(text_log_file, "\n");
            }
            fprintf(text_log_file, "}\n");
            fprintf(text_log_file, "prev [%p]:\n", &list->prev);
            fprintf(text_log_file, "canary in prev = %d (should be %d)\n", list->prev[0], VALUE_CANARY_PREV);
            fprintf(text_log_file,"{\n");
            for (index_t index = 0; index < list->capasity; index++)
            {
                fprintf(text_log_file, "\t[%d] = %d", index, list->prev[index]);
                if (index == list->tail)
                {
                    fprintf(text_log_file, "<------- TAIL");
                }
                fprintf(text_log_file, "\n");
            }
            fprintf(text_log_file,"}\n");
        }
    }
    fprintf(text_log_file, "-----------------------------------END-listDump------------------------\n\n");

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
    for (index_t index = 0; index < list->capasity; index++)
    {
        fprintf(output_file, "[%d] %lf ", index, list->data[index]);
        if (index % 10 == 0 && index != 0) fprintf(output_file, "\n\t");
    }
    printf("\n\n");

    fprintf(output_file, "next: ");
    for (index_t index = 0; index < list->capasity; index++)
    {
        fprintf(output_file, "[%d] %d ", index, list->next[index]);
    }
    printf("\n\n");

    fprintf(output_file, "prev: ");
    for (index_t index = 0; index < list->capasity; index++)
    {
        fprintf(output_file, "[%d] %d ", index, list->prev[index]);
    }
    printf("\n---------------------------------------------End-printList------------------------\n\n");

    return;
}

void creatLogFile (list_t* list)
{
    FILE* log_file = fopen("logFile.txt", "w");

    #ifndef NDEBUG
    assert(list && log_file);
    #endif

    fprintf(log_file, "digraph list {\n");
    fprintf(log_file, "\trankdir = LR;");
    fprintf(log_file, "\tsplines = true;\n");
    fprintf(log_file, "\tnodesep = 0.25; ranksep = 0.6;\n");
    fprintf(log_file, "\tnode [shape = Mrecord];\n");

    for (index_t index = 0; index < list->capasity - 1; index++)
    {
        if (list->prev[index] == -1)
        {
            fprintf(log_file,
                    "node%d [shape=Mrecord; style = filled; fillcolor = \"%s\"; color = \"%s\"; label = \"{ { EMPTY | index = %d } | { data = %.0lf | next = %d | prev = %d } }\"]\n",
                    index, "#e49217d0", "#5b919d78", index, list->data[index], list->next[index], list->prev[index]);
        }
        else if (list->prev[index] != VALUE_CANARY_PREV && list->prev[index] != -1)
        {
            if (list->next[index] == 0)
            {
                fprintf(log_file,
                    "node%d [shape=Mrecord; style = filled; fillcolor = \"%s\"; color = \"%s\"; label = \"{ { TAIL | tail = %d | index = %d } | { data = %.0lf | next = %d | prev = %d } }\"]\n",
                    index, "#e41717d0", "#233294d0", list->tail, index, list->data[index], list->next[index], list->prev[index]);
                continue;
            }
            fprintf(log_file,
                    "node%d [shape=Mrecord; style = filled; fillcolor = \"%s\"; color = \"%s\"; label = \"{ { USED | index = %d } | { data = %.0lf | next = %d | prev = %d } }\"]\n",
                    index, "#77e417d0", "#942323d0", index, list->data[index], list->next[index], list->prev[index]);
        }
        else
        {
            fprintf(log_file,
                    "node%d [shape=Mrecord; style = filled; fillcolor = \"%s\"; color = \"%s\"; label = \"{ { CANARY | index = %d } | { canary_data = %.0lf | canary_next = %d | canary_prev = %d } }\"]\n",
                    index, "#aeaeaef4", "#892394d0", index, list->data[0], list->next[0], list->prev[0]);
        }
    }
    fprintf(log_file, "FREE [shape = triangle; style = filled; fillcolor = \"%s\"; color = \"%s\"]\n", "#b40eacf4", "#16c627d0");
    fprintf(log_file, "HEAD [shape = triangle; style = filled; fillcolor = \"%s\"; color = \"%s\"]\n", "#3baca8f4", "#e0950ad0");
    for (index_t index = 0; index < list->capasity - 1; index++) // для ровной горизонтальной распечатки
    {
        fprintf(log_file, "node%d->node%d[color = \"transparent\"];\n", index, index + 1);
    }
    for (index_t index = 1; index != 0; index = list->next[index])
    {
        if (list->next[index] != 0)
        {
            fprintf(log_file, "node%d->node%d[label = \"next\", color = \"green\"];\n",             index, list->next[index]);
            fprintf(log_file, "node%d->node%d[label = \"prev\", style=dotted, color = \"red\"];\n", list->next[index], index);
        }
    }
    for (index_t index = list->free; index != 0; index = list->next[index])
    {
        if (list->next[index] != 0)
        {
            fprintf(log_file, "node%d->node%d[label = \"free\", color = \"lightgray\"];\n", index, list->next[index]);
        }
    }
    fprintf(log_file, "FREE->node%d[color = \"black\"];\n", list->free);
    fprintf(log_file, "HEAD->node%d[color = \"black\"];\n", list->head);
    fprintf(log_file, "}\n"); // end of graph

    #ifndef NDEBUG
    assert(list);
    #endif

    return;
}

isError_t listVerify (list_t* list, const char* file_name, const char* func_name, int line)
{
    int global_code_error = 0;
    func_data f_data = {file_name, func_name, line};

    if (list == nullptr)
    {
        errors[HAVE_N0_ERRORS].isError = false;
        errors[ERR_FAIL_INIT].isError = true;
        global_code_error |= ERR_FAIL_INIT;
        listDump(list, &f_data, global_code_error);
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
        listDump(list, &f_data, global_code_error);
        return HAVE_ERROR;
    }

    return NO_ERRORS;
}
