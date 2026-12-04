#include <stdlib.h>
#include <string.h>
#include "list.h"

List* NewList()
{
    List* newList;
    newList->items = NULL;
    newList->capacity = 0;
    newList->length = 0;
    newList->elementSize = 0;
    
    return newList;
}

void AddListItem(List* list, void* item)
{
    if(list->capacity == list->length)
    {
        list->capacity += 10;
        list->items = realloc(list->items, list->capacity * sizeof(void*));
    }

    list->items[list->length] = item;
    ++list->length;
}