#ifndef WESTWORLD_MESSAGE_DISPATCHER_H
#define WESTWORLD_MESSAGE_DISPATCHER_H

#include <set>
#include "Telegram.h"

class BaseGameEntity;

class MessageDispatcher
{
private:
    std::set<Telegram> PriorityQ;

    void Discharge(BaseGameEntity* pReceiver, const Telegram& msg);

    MessageDispatcher() {}
    MessageDispatcher(const MessageDispatcher&) = delete;
    MessageDispatcher& operator=(const MessageDispatcher&) = delete;

public:
    static MessageDispatcher* Instance();

    void DispatchMessage(double delay, int sender, int receiver, int msg, void* ExtraInfo);

    void DispatchDelayedMessages();
};

#define Dispatch MessageDispatcher::Instance()

#endif
