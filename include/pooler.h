#ifndef POOLER_H
#define POOLER_H

#include "stdbool.h"

typedef struct
{
    void* Elements;
    int AvailableElements;
    int TotalElements;
    size_t ItemSize;
} Pooler;

void InitPooler(Pooler* p, int poolSize, size_t elSize);
void* PopPoolElement(Pooler* p);
bool PushPoolElement(Pooler* p, void* el);
void DestroyPool(Pooler* p);

#endif // POOLER_H