#include "MessageDispatcher.h"

#include <iostream>
#include "BaseGameEntity.h"
#include "Common.h"
#include "EntityManager.h"

using std::cout;

MessageDispatcher* MessageDispatcher::Instance()
{
    static MessageDispatcher instance;
    return &instance;
}

void MessageDispatcher::Discharge(BaseGameEntity* pReceiver, const Telegram& telegram)
{
    cout << "\nMessage received by " << GetNameOfEntity(pReceiver->ID())
         << " at time: " << CurrentTime();

    if (!pReceiver->HandleMessage(telegram))
    {
        cout << "\nMessage not handled by " << GetNameOfEntity(pReceiver->ID());
    }
}

void MessageDispatcher::DispatchMessage(double delay, int sender, int receiver, int msg, void* ExtraInfo)
{
    BaseGameEntity* pReceiver = EntityMgr->GetEntityFromID(receiver);

    if (!pReceiver)
    {
        cout << "\nWarning: no entity with ID " << receiver << " to receive message";
        return;
    }

    Telegram telegram(0.0, sender, receiver, msg, ExtraInfo);

    if (delay <= 0.0)
    {
        cout << "\nInstant telegram dispatched at time: " << CurrentTime()
             << " by " << GetNameOfEntity(sender)
             << " for " << GetNameOfEntity(receiver)
             << ". Msg is " << GetNameOfMessage(msg);

        Discharge(pReceiver, telegram);
    }
    else
    {
        telegram.DispatchTime = CurrentTime() + delay;

        cout << "\nDelayed telegram from " << GetNameOfEntity(sender)
             << " recorded at time " << CurrentTime()
             << " for " << GetNameOfEntity(receiver)
             << ". Msg is " << GetNameOfMessage(msg);

        PriorityQ.insert(telegram);
    }
}

void MessageDispatcher::DispatchDelayedMessages()
{
    double now = CurrentTime();

    while (!PriorityQ.empty() && PriorityQ.begin()->DispatchTime < now)
    {
        Telegram telegram = *PriorityQ.begin();

        PriorityQ.erase(PriorityQ.begin());

        BaseGameEntity* pReceiver = EntityMgr->GetEntityFromID(telegram.Receiver);

        cout << "\nQueued telegram ready for dispatch: Sent to "
             << GetNameOfEntity(telegram.Receiver)
             << ". Msg is " << GetNameOfMessage(telegram.Msg);

        if (pReceiver)
        {
            Discharge(pReceiver, telegram);
        }
    }
}
