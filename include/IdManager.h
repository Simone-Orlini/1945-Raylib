#ifndef IDMNGR_H
#define IDMNGR_H

int currentId = 0;

int GetEntityId()
{
    return currentId++;
}

#endif // IDMNGR_H