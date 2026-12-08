#ifndef LIST_H
#define LIST_H

typedef struct List
{
    void* items;
    size_t capacity;
    size_t length;
    size_t itemSize;
} List;

void NewList(List* newList, size_t itemSize);
void AddListItem(List* list, void* newElement);
void* GetListItem(List* list, unsigned int index);
void SetListItem(List* list, unsigned int index, void* item);
void RemoveListItem(List* list, unsigned int index);
void DestroyList(List* list);

#endif // LIST_H