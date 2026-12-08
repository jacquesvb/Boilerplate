#ifndef WESTWORLD_MINER_STATES_H
#define WESTWORLD_MINER_STATES_H

#include "State.h"

class Miner;

class EnterMineAndDigForNugget : public State<Miner>
{
private:
    EnterMineAndDigForNugget() {}
    EnterMineAndDigForNugget(const EnterMineAndDigForNugget&) = delete;
    EnterMineAndDigForNugget& operator=(const EnterMineAndDigForNugget&) = delete;

public:
    static EnterMineAndDigForNugget* Instance()
    {
        static EnterMineAndDigForNugget instance;
        return &instance;
    }

    void Enter(Miner* pMiner) override;
    void Execute(Miner* pMiner) override;
    void Exit(Miner* pMiner) override;
    bool OnMessage(Miner* pMiner, const Telegram& msg) override;
};

class VisitBankAndDepositGold : public State<Miner>
{
private:
    VisitBankAndDepositGold() {}
    VisitBankAndDepositGold(const VisitBankAndDepositGold&) = delete;
    VisitBankAndDepositGold& operator=(const VisitBankAndDepositGold&) = delete;

public:
    static VisitBankAndDepositGold* Instance()
    {
        static VisitBankAndDepositGold instance;
        return &instance;
    }

    void Enter(Miner* pMiner) override;
    void Execute(Miner* pMiner) override;
    void Exit(Miner* pMiner) override;
    bool OnMessage(Miner* pMiner, const Telegram& msg) override;
};

class GoHomeAndSleepTilRested : public State<Miner>
{
private:
    GoHomeAndSleepTilRested() {}
    GoHomeAndSleepTilRested(const GoHomeAndSleepTilRested&) = delete;
    GoHomeAndSleepTilRested& operator=(const GoHomeAndSleepTilRested&) = delete;

public:
    static GoHomeAndSleepTilRested* Instance()
    {
        static GoHomeAndSleepTilRested instance;
        return &instance;
    }

    void Enter(Miner* pMiner) override;
    void Execute(Miner* pMiner) override;
    void Exit(Miner* pMiner) override;
    bool OnMessage(Miner* pMiner, const Telegram& msg) override;
};

class QuenchThirst : public State<Miner>
{
private:
    QuenchThirst() {}
    QuenchThirst(const QuenchThirst&) = delete;
    QuenchThirst& operator=(const QuenchThirst&) = delete;

public:
    static QuenchThirst* Instance()
    {
        static QuenchThirst instance;
        return &instance;
    }

    void Enter(Miner* pMiner) override;
    void Execute(Miner* pMiner) override;
    void Exit(Miner* pMiner) override;
    bool OnMessage(Miner* pMiner, const Telegram& msg) override;
};

class EatStew : public State<Miner>
{
private:
    EatStew() {}
    EatStew(const EatStew&) = delete;
    EatStew& operator=(const EatStew&) = delete;

public:
    static EatStew* Instance()
    {
        static EatStew instance;
        return &instance;
    }

    void Enter(Miner* pMiner) override;
    void Execute(Miner* pMiner) override;
    void Exit(Miner* pMiner) override;
    bool OnMessage(Miner* pMiner, const Telegram& msg) override;
};

#endif
