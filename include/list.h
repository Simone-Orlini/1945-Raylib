#ifndef LIST_H
#define LIST_H

#include <stdbool.h>

typedef struct List
{
    void** items;
    int capacity;
    int length;
    size_t elementSize;
} List;

List* NewList();
bool ListAdd(List* list, void* newElement);
bool ListRemove(List* list, void* elementToRemove);

#endif // LIST_H