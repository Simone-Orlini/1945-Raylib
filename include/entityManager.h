#ifndef ENTITY_MNGR_H
#define ENTITY_MNGR_H

#include "list.h"

typedef struct EntityManager
{
    List* entities;
} EntityManager;

#endif // ENTITY_MNGR_H