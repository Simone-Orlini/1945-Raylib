#include <stdio.h>
#include <stdlib.h>
#include "pooler.h"
#include "manager.h"

void InitManager(Manager* m, int itemsCount, size_t itemSize)
{
    InitPooler(&m->Items, itemsCount, itemSize);
    m->TotalItems = itemsCount;
    NewList(&m->ActiveItems, itemSize);
}

void* ManagerActivateItem(Manager* m)
{
    void* item = PopPoolElement(&m->Items);
    
    if(item == NULL) return NULL;

    AddListItem(&m->ActiveItems, item);
    // printf("Added new enemy, new list length: %zu\n", em->ActiveEnemies.length);
    return GetListItem(&m->ActiveItems, m->ActiveItems.length - 1);
}

void* ManagerDeactivateItem(Manager* m, int index)
{
    void* item = GetListItem(&m->ActiveItems, index);
    if(item == NULL) return NULL;
    PushPoolElement(&m->Items, item);
    RemoveListItem(&m->ActiveItems, index);
    return item;
}

void UpdateManager(Manager* m, void (*UpdateItemCallback)(void*))
{
    printf("Active elements: %zu\n", m->ActiveItems.length);
    for(int i = 0; i < m->ActiveItems.length; ++i)
    {
        UpdateItemCallback(GetListItem(&m->ActiveItems, i));
    }
}

void DrawManager(Manager* m, void (*DrawItemCallback)(void*))
{
    for(int i = 0; i < m->ActiveItems.length; ++i)
    {
        DrawItemCallback(GetListItem(&m->ActiveItems, i));
    }
}

void DestroyManager(Manager* m, void (*DestroyItemCallback)(void*))
{
    void* popElement;
    while((popElement = PopPoolElement(&m->Items)) != NULL)
    {
        DestroyItemCallback(popElement);
    }

    for(int i = m->ActiveItems.length - 1; i >= 0; --i)
    {
        void* item = GetListItem(&m->ActiveItems, i);

        if(item != NULL)
        {
            DestroyItemCallback(item);
        }
    }

    DestroyPool(&m->Items);
    DestroyList(&m->ActiveItems);
}