#ifndef MNGR_H
#define MNGR_H

#include "list.h"
#include "pooler.h"

typedef struct
{
    Pooler Items;
    int TotalItems;
    List ActiveItems;
} Manager;

void InitManager(Manager* manager, int itemsCount, size_t itemSize);
void* ManagerActivateItem(Manager* manager);
void* ManagerDeactivateItem(Manager* manager, int index);
void UpdateManager(Manager* manager, void (*UpdateItemCallback)(void*));
void DrawManager(Manager* manager, void (*DrawItemCallback)(void*));
void DestroyManager(Manager* manager, void (*DestroyItemCallback)(void*));

#endif // MNGR_H