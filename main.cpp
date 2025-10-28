#include "listFuncs.h"
#include "safetyOfList.h"

#include <stdio.h>


int main()
{
    list_t list1 = {};

    if (listInit(&list1))
    {
        fprintf(stderr, "something with listInit went wrong!\n");
        printErrors();
        return 1;
    }

    data_t value = 0;
    for (int index = 0; index < 6; index++)
    {
        value = (index + 1) * 10;
        listInsert(&list1, index, value);
    }
    printList(&list1);
    listInsert(&list1, 3, 299);
    listInsert(&list1, 6, 377);
    printList(&list1);
    creatLogFile(&list1);

    listDestroy(&list1);

    return 0;
}


