#ifndef WESTWORLD_BASE_GAME_ENTITY_H
#define WESTWORLD_BASE_GAME_ENTITY_H

#include "Telegram.h"

class BaseGameEntity
{
private:
    int m_ID;

    static int m_iNextValidID;

    void SetID(int val);

public:
    BaseGameEntity(int id)
    {
        SetID(id);
    }

    virtual ~BaseGameEntity() {}

    virtual void Update() = 0;

    virtual bool HandleMessage(const Telegram& msg) = 0;

    int ID() const { return m_ID; }
};

#endif
