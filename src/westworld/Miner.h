#ifndef WESTWORLD_MINER_H
#define WESTWORLD_MINER_H

#include <memory>
#include "BaseGameEntity.h"
#include "Common.h"
#include "StateMachine.h"

class Miner : public BaseGameEntity
{
public:
    static const int MaxNuggets = 2;
    static const int ThirstLevel = 5;
    static const int TirednessThreshold = 5;
    static const int ComfortLevel = 5;

private:
    std::unique_ptr<StateMachine<Miner>> m_pStateMachine;

    location_type m_Location;
    int           m_iGoldCarried;
    int           m_iMoneyInBank;
    int           m_iThirst;
    int           m_iFatigue;

public:
    Miner(int id);

    void Update() override;
    bool HandleMessage(const Telegram& msg) override;

    StateMachine<Miner>* GetFSM() const { return m_pStateMachine.get(); }

    location_type Location() const { return m_Location; }
    void ChangeLocation(location_type loc) { m_Location = loc; }

    void AddToGoldCarried(int amount) { m_iGoldCarried += amount; }
    bool PocketsFull() const { return m_iGoldCarried >= MaxNuggets; }
    void DepositGold()
    {
        m_iMoneyInBank += m_iGoldCarried;
        m_iGoldCarried = 0;
    }
    int MoneyInBank() const { return m_iMoneyInBank; }
    bool Rich() const { return m_iMoneyInBank >= ComfortLevel; }

    bool Thirsty() const { return m_iThirst >= ThirstLevel; }
    void BuyAndDrinkAWhiskey() { m_iThirst = 0; }

    void IncreaseFatigue() { ++m_iFatigue; }
    void DecreaseFatigue() { --m_iFatigue; }
    bool Fatigued() const { return m_iFatigue > TirednessThreshold; }
};

#endif
