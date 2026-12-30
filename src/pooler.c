#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "pooler.h"

void InitPooler(Pooler* p, int poolSize, size_t elSize)
{
    p->Elements = calloc(poolSize, elSize);
    p->TotalElements = poolSize;
    p->AvailableElements = 0;
    p->ItemSize = elSize;
}

static void* getElement(Pooler* p, int index)
{
    if(index < 0 || index > p->TotalElements - 1) return NULL;
    return (uint8_t*)p->Elements + index * p->ItemSize;
}

static void setElement(Pooler* p, void* item, int index)
{
    if(index < 0 || index > p->TotalElements - 1) return;
    uint8_t* destination = (uint8_t*)p->Elements + (index * p->ItemSize);
    memcpy(destination, item, p->ItemSize);
}

void* PopPoolElement(Pooler* p)
{
    if(p->AvailableElements <= 0) return NULL;

    int index = p->AvailableElements - 1;
    
    void* result = getElement(p, index);
    --p->AvailableElements;

    return result;
}

bool PushPoolElement(Pooler* p, void* el)
{
    if(p->AvailableElements == p->TotalElements || el == NULL) return false;

    setElement(p, el, p->AvailableElements);
    ++p->AvailableElements;

    return true;
}

void DestroyPool(Pooler* p)
{
    free(p->Elements);
    p->Elements = NULL;
    p->AvailableElements = 0;
    p->TotalElements = 0;
}