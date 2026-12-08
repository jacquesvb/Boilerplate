#ifndef WESTWORLD_WIFE_STATES_H
#define WESTWORLD_WIFE_STATES_H

#include "State.h"

class MinersWife;

class WifesGlobalState : public State<MinersWife>
{
private:
    WifesGlobalState() {}
    WifesGlobalState(const WifesGlobalState&) = delete;
    WifesGlobalState& operator=(const WifesGlobalState&) = delete;

public:
    static WifesGlobalState* Instance()
    {
        static WifesGlobalState instance;
        return &instance;
    }

    void Enter(MinersWife*) override;
    void Execute(MinersWife* wife) override;
    void Exit(MinersWife*) override;
    bool OnMessage(MinersWife* wife, const Telegram& msg) override;
};

class VisitBathroom : public State<MinersWife>
{
private:
    VisitBathroom() {}
    VisitBathroom(const VisitBathroom&) = delete;
    VisitBathroom& operator=(const VisitBathroom&) = delete;

public:
    static VisitBathroom* Instance()
    {
        static VisitBathroom instance;
        return &instance;
    }

    void Enter(MinersWife* wife) override;
    void Execute(MinersWife* wife) override;
    void Exit(MinersWife* wife) override;
    bool OnMessage(MinersWife*, const Telegram&) override;
};

class DoHouseWork : public State<MinersWife>
{
private:
    DoHouseWork() {}
    DoHouseWork(const DoHouseWork&) = delete;
    DoHouseWork& operator=(const DoHouseWork&) = delete;

public:
    static DoHouseWork* Instance()
    {
        static DoHouseWork instance;
        return &instance;
    }

    void Enter(MinersWife*) override;
    void Execute(MinersWife* wife) override;
    void Exit(MinersWife*) override;
    bool OnMessage(MinersWife*, const Telegram&) override;
};

class CookStew : public State<MinersWife>
{
private:
    CookStew() {}
    CookStew(const CookStew&) = delete;
    CookStew& operator=(const CookStew&) = delete;

public:
    static CookStew* Instance()
    {
        static CookStew instance;
        return &instance;
    }

    void Enter(MinersWife* wife) override;
    void Execute(MinersWife* wife) override;
    void Exit(MinersWife*) override;
    bool OnMessage(MinersWife* wife, const Telegram& msg) override;
};

#endif
