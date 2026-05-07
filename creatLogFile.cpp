#include "creatLogFile.h"
#include "listFuncs.h"
#include "safetyOfList.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>




FILE* creatLogFile (list_t* list, int count_log_files)
{
    //printf("count_log_files in creatLogFile = %d\n", count_log_files);
    FILE* log_file = openLogFile(count_log_files);
    #ifndef NDEBUG
    assert(list && log_file);
    #endif

    fprintf(log_file, "digraph list {\n");

    creatStartGraph(log_file);
    creatMainNodes(log_file, list);
    creatInvisibleRibs(log_file, list);
    creatRibs(log_file, list);

    fprintf(log_file, "}\n"); // end of graph
    fclose(log_file);

    #ifndef NDEBUG
    assert(list);
    #endif

    return log_file;
}

void creatStartGraph (FILE* log_file)
{
    #ifndef NDEBUG
    assert(log_file);
    #endif

    fprintf(log_file, "\trankdir = LR;\n");
    fprintf(log_file, "\tsplines = true;\n");
    fprintf(log_file, "\tnodesep = 0.25;\n");
    fprintf(log_file, "\tranksep = 0.6;\n");
    fprintf(log_file, "\tbgcolor = \"#001f29\"");
    fprintf(log_file, "\tnode [shape = Mrecord];\n");

    #ifndef NDEBUG
    assert(log_file);
    #endif

    return;
}

void creatMainNodes (FILE* log_file, list_t* list)
{
    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    const char* fill_color = "";
    const char* color      = "";
    const char* type_node  = "";
    for (index_t index = 0; index < list->capacity; index++)
    {
        if (list->next[index] == 0 && index == list->capacity - 1) // end of massive of list
        {
            fill_color = "#494747c6";
            color      = "#0cb40ed0";
            type_node  = "END";
        }
        else if (list->next[index] == 0) // tail
        {
            fill_color = "#e41717d0";
            color      = "#233294d0";
            type_node  = "TAIL";
        }
        else if (index == list->free && list->prev[index] == -1) // free node
        {
            fill_color = "#b40eacf4";
            color      = "#16c627d0";
            type_node  = "FREE";
        }
        else if (list->prev[index] == -1) // EMPTY element
        {
            fill_color = "#e49217d0";
            color      = "#5b919d78";
            type_node  = "EMPTY";
        }
        else if (index == 0) // canary
        {
            fill_color = "#aeaeaef4";
            color      = "#892394d0";
            type_node  = "CANARY";
        }
        else if (list->prev[index] == 0 && list->head == index) // head node
        {
            fill_color = "#3baca8f4";
            color      = "#e0950ad0";
            type_node  = "HEAD";
        }
        else
        {
            fill_color = "#77e417d0";
            color      = "#942323d0";
            type_node  = "USED";
        }

        fprintf(log_file,
                    "node%d [shape=Mrecord; style = filled; fillcolor = \"%s\"; color = \"%s\"; label = \"{ { %s | index = %d } | { data = %.0lf | next = %d | prev = %d } }\"]\n",
                    index, fill_color, color, type_node, index, list->data[index], list->next[index], list->prev[index]);

    }

    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    return;
}

void creatInvisibleRibs (FILE* log_file, list_t* list)
{
    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    for (index_t index = 0; index < list->capacity - 1; index++) // for even horizontal printing
    {
        fprintf(log_file, "node%d->node%d[color = \"transparent\", weight = 100];\n", index, index + 1);
    }

    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    return;
}

void creatRibs (FILE* log_file, list_t* list)
{
    #ifndef NDEBUG
    assert(log_file);
    #endif

    for (index_t index = list->head; index != 0; index = list->next[index])
    {
        if (list->next[index] != 0)
        {
            if (list->prev[list->next[index]] == index)
            {
                fprintf(log_file, "node%d->node%d[label = \"next\", color = \"blue\", dir = \"both\" weight = 0];\n", index, list->next[index]);
            }
        }
    }
    for (index_t index = list->free; index != 0; index = list->next[index])
    {
        if (list->next[index] != 0)
        {
            fprintf(log_file, "node%d->node%d[label = \"free\", color = \"lightgray\"];\n", index, list->next[index]);
        }
    }

    #ifndef NDEBUG
    assert(log_file);
    #endif

    return;
}


FILE* openLogFile (int count_log_files)
{
    char filename[50] = {};
    snprintf(filename, sizeof(filename), "text_dots/logFile_%d.txt", count_log_files);
    FILE* log_file = fopen(filename, "w");

    #ifndef NDEBUG
    assert(log_file);
    #endif

    return log_file;
}

isError_t clearFile (const char* file_name)
{
    #ifndef NDEBUG
    assert(file_name);
    #endif
    FILE* file = fopen(file_name, "w");
    if (file == nullptr)
    {
        return HAVE_ERROR;
    }
    fclose(file);

    #ifndef NDEBUG
    assert(file_name);
    #endif

    return NO_ERRORS;
}

void creatDotFile (FILE* log_file, list_t* list, int count_log_files)
{
    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    char command[150] = {};

    snprintf(command, sizeof(command), "dot text_dots/logFile_%d.txt -T png -o images/logFile_%d.png", count_log_files, count_log_files);
    if (system(command) != 0)
    {
        fprintf(stderr, "failed to creat dot pictures!!!\n");
    }

    #ifndef NDEBUG
    assert(log_file && list);
    #endif

    return;
}
