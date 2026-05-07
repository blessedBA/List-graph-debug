#include "errors.h"
#include "listFuncs.h"
#include "safetyOfList.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>


#define FIRST_SIZE_LIST 20
#define VALUE_CANARY_DATA 6664
#define VALUE_CANARY_NEXT 4095
#define VALUE_CANARY_PREV 16383
#define END_OF_LIST       0
#define EMPTY_CELL        -1


void fillList (list_t* list, index_t number_elems)
{
    #ifndef NDEBUG
    assert(list);
    #endif

    data_t value = 0;
    for (index_t index = 0; index < number_elems; index++)
    {
        value = (index + 1) * 10;
        listInsert(list, index, value);
    }

    #ifndef NDEBUG
    assert(list);
    #endif

    return;
}
isError_t listInit (list_t* list)
{
    #ifndef NDEBUG
    assert(list);
    #endif
    list->data = (data_t*)calloc(FIRST_SIZE_LIST, sizeof(data_t));
    list->next = (next_t*)calloc(FIRST_SIZE_LIST, sizeof(next_t));
    list->prev = (prev_t*)calloc(FIRST_SIZE_LIST, sizeof(prev_t));

    if (list->data == nullptr ||  list->next == nullptr || list->prev == nullptr)
    {
        setError(ERR_FAIL_INIT);
        return HAVE_ERROR;
    }

    if (setCanary(list))
    {
        setError(ERR_FAIL_CREAT_CANARY);
    }

    list->capacity = FIRST_SIZE_LIST; // capasity consider index of canary
    list->head = 0;
    list->next[list->capacity - 1] = END_OF_LIST;
    list->next[1] = END_OF_LIST;
    list->free = 1;
    list->tail = 1;

    for (int index = 2; index < list->capacity - 1; index++)
    {
        list->next[index] = index + 1;
    }


    for (int index = 1; index < list->capacity - 1; index++)
    {
        list->prev[index] = EMPTY_CELL;
    }

    #ifndef NDEBUG
    assert(list);
    #endif

    return NO_ERRORS;
}

isError_t setCanary (list_t* list)
{
    #ifndef NDEBUG
    assert(list);
    #endif

    list->data[0] = VALUE_CANARY_DATA;
    list->next[0] = VALUE_CANARY_NEXT;
    list->prev[0] = VALUE_CANARY_PREV;

    #ifndef NDEBUG
    assert(list);
    #endif

    return NO_ERRORS;
}

isError_t listInsert (list_t* list, index_t index, data_t value)
{
    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif

    if (list->free == list->capacity - 1)
    {
        if (resizeList(list))
        {
            return HAVE_ERROR;
        }
    }

    if (index == 0)
    {
        if (list->head == 0) // adding the first elem in the whole list
        {
            list->data[list->free] = value;
            list->head = 1;
            list->free = 2;
            list->tail = list->free - 1;
            return NO_ERRORS;
        }
        else
        {
            assert(0 && "invalid operation!!!\n");
        }
    }

    if (index + 1 == list->free)
    {
        insertNearToFreeElement(list, index, value);
        return NO_ERRORS;
    }
    if (list->next[index] == END_OF_LIST) // if add after the last element
    {
        insertAfterLastElement(list, index, value);
        return NO_ERRORS;
    }
    standardInsert(list, index, value);

    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif

    return NO_ERRORS;
}

isError_t listDelete (list_t* list, index_t index)
{
    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif

    if (index == 0)
    {
        setError(ERR_DEL_FIRST_ELEM);
        return HAVE_ERROR;
    }
    if (index == list->tail)
    {
        deleteLastElement(list, index);
        return NO_ERRORS;
    }
    if (list->prev[index] == END_OF_LIST) // if delete the first element
    {
        deleteFirstElement(list, index);
        return NO_ERRORS;
    }
    standardDelete(list, index); // usual way

    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif

    return NO_ERRORS;

}
isError_t listDestroy (list_t* list)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    free(list->data);
    free(list->next);
    free(list->prev);
    list->capacity = BAD_VALUE;
    list->free     = BAD_VALUE;
    list->tail     = BAD_VALUE;
    list->head     = BAD_VALUE;

    return NO_ERRORS;
}

isError_t resizeList(list_t* list)
{
    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__))
    {
        return HAVE_ERROR;
    }
    #endif

    list->data = (data_t*)realloc(list->data, sizeof(data_t) * (size_t)list->capacity * 2);
    list->next = (next_t*)realloc(list->next, sizeof(next_t) * (size_t)list->capacity * 2);
    list->prev = (prev_t*)realloc(list->prev, sizeof(prev_t) * (size_t)list->capacity * 2);

    if (list->data == nullptr ||  list->next == nullptr || list->prev == nullptr)
    {
        setError(ERR_FAIL_INIT);
        return HAVE_ERROR;
    }

    int newCapasity = list->capacity * 2;

    for (index_t index = list->capacity - 1; index < newCapasity; index++)
    {
        list->next[index] = index + 1;
    }
    for (index_t index = list->capacity - 1; index < newCapasity; index++)
    {
        list->prev[index] = EMPTY_CELL;
    }

    list->capacity = newCapasity;
    list->next[list->capacity - 1] = END_OF_LIST;
    list->prev[list->capacity - 1] = EMPTY_CELL;

    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__))
    {
        return HAVE_ERROR;
    }
    #endif

    return NO_ERRORS;
}

index_t listHead (list_t* list)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return list->next[0];
}

index_t listTail (list_t* list)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return list->prev[0];
}

void standardDelete (list_t* list, index_t index)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree = 0;
    index_t nextElement = 0;

    list->data[index] = 0;
    newFree = index;
    nextElement = list->next[index];
    list->next[list->prev[index]] = list->next[index];
    list->next[index] = list->free;
    list->free = newFree;
    list->prev[nextElement] = list->prev[index];
    list->prev[index] = EMPTY_CELL;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}

void deleteFirstElement (list_t* list, index_t index)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree = 0;
    index_t nextElement = 0;

    list->data[index] = 0;
    newFree = index;
    nextElement = list->next[index];
    list->head = list->next[index]; // instead of list->next[list->prev[index]] = list->next[index];
    list->next[index] = list->free;
    list->free = newFree;
    list->prev[nextElement] = list->prev[index];
    list->prev[index] = EMPTY_CELL;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}

void deleteLastElement (list_t* list, index_t index)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree     = 0;

    list->data[index] = 0;
    newFree = index;
    list->next[list->prev[index]] = list->next[index];
    list->next[index] = list->free;
    list->free = newFree;
                                    // delete line list->prev[nextElement] = list->prev[index];
    list->tail = list->prev[index]; // redefine tail
    list->prev[index] = EMPTY_CELL;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}

void standardInsert (list_t* list, index_t index, data_t value)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree = 0;

    newFree = list->next[list->free]; // usual way
    list->data[list->free] = value;
    list->next[list->free] = list->next[index];
    list->prev[list->free] = list->prev[list->next[index]];
    list->prev[list->next[index]] = list->free;
    list->next[index] = list->free;
    list->free = newFree;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}

void insertNearToFreeElement (list_t* list, index_t index, data_t value)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree = 0;

    newFree = list->next[list->free];
    list->next[list->free] = END_OF_LIST;
    list->next[index] = list->free;
    list->data[list->free] = value;
    list->tail = list->free;
    list->prev[list->tail] = index;
    list->prev[index] = index - 1;
    list->free = newFree;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}

void insertAfterLastElement (list_t* list, index_t index, data_t value)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    index_t newFree = 0;

    newFree = list->next[list->free];
    list->next[list->free] = END_OF_LIST;
    list->next[index] = list->free;
    list->data[list->free] = value;
    list->prev[list->free] = index;
    list->tail = list->free;
    list->free = newFree;

    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    return;
}
