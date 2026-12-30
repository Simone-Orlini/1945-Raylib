#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "list.h"

/// @brief Creates a new list
/// @param newList New list to initialize
void NewList(List* newList, size_t itemSize)
{
    newList->items = NULL;
    newList->capacity = 0;
    newList->length = 0;
    newList->itemSize = itemSize;
}

/// @brief Gets the item at the specified index
/// @param list List that contains the item
/// @param index Index at which the items is stored
/// @return The item stored at that index
void* GetListItem(List* list, unsigned int index)
{
    if(index < 0 || index >= list->length) return NULL;
    return (uint8_t*)list->items + index * list->itemSize;
}

/// @brief Adds a new item to the list
/// @param list List to which the item is added
/// @param item Item to add to the list
void AddListItem(List* list, void* item)
{
    if(list->capacity == list->length)
    {
        list->capacity = list->capacity == 0 ? 8 : list->capacity * 2;
        list->items = realloc(list->items, list->capacity * list->itemSize);
    }
    uint8_t* destination = (uint8_t*)list->items + (list->length * list->itemSize);
    memcpy(destination, item, list->itemSize);
    ++list->length;
}

/// @brief Sets a new value on that specific index.
/// @param list Affected list
/// @param index Index on which the value will be replaced
/// @param item Item to insert on the list
/// @return 
void SetListItem(List* list, unsigned int index, void* item)
{
    if(index < 0 || index > list->length - 1) return;
    uint8_t* destination = (uint8_t*)list->items + (index * list->itemSize);
    memcpy(destination, item, list->itemSize);
}

/// @brief Removes the item at the specified index on the list. All the items after the deletion will be moved one left
/// @param list Affected list
/// @param index Index at which to remove the item
void RemoveListItem(List* list, unsigned int index)
{
    if(index < 0 || index > list->length - 1) return;

    // Shifts every item to the left, and replaces the one to remove.
    for(int i = index; i < list->length - 1; ++i)
    {
        SetListItem(list, i, GetListItem(list, i + 1));
    }

    --list->length;
}

void DestroyList(List* list)
{
    free(list->items);
    printf("Freed %zu elements from memory\n", list->capacity);
    list->capacity = 0;
    list->length = 0;
    list->itemSize = 0;
    list->items = NULL;
}