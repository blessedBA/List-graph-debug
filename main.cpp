#include "listFuncs.h"
#include "safetyOfList.h"
#include "creatLogFile.h"

#include <stdio.h>


extern int count_log_files;

int main()
{
    list_t list1 = {};
    if (clearFile("logList.html"))
    {
        setError(ERR_FAIL_CLEAR_LOG_FILE);
    }
    if (listInit(&list1))
    {
        fprintf(stderr, "something with listInit went wrong!\n");
        printErrors();
        return 1;
    }

    fillList(&list1, 6);

    printList(&list1);

    listInsert(&list1, 3, 299);
    listInsert(&list1, 6, 377);
    listDelete(&list1, 6);
    listDelete(&list1, 1);

    printList(&list1);

    printErrors();
    listDestroy(&list1);

    return 0;
}


