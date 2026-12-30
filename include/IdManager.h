#ifndef IDMNGR_H
#define IDMNGR_H

static int currentId = 0;

int GetEntityId()
{
    return currentId++;
}

#endif // IDMNGR_H