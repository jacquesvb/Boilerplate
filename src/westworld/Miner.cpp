#include "Miner.h"

#include "MinerStates.h"

Miner::Miner(int id)
    : BaseGameEntity(id),
      m_pStateMachine(std::make_unique<StateMachine<Miner>>(this)),
      m_Location(shack),
      m_iGoldCarried(0),
      m_iMoneyInBank(0),
      m_iThirst(0),
      m_iFatigue(0)
{
    m_pStateMachine->SetCurrentState(GoHomeAndSleepTilRested::Instance());
}

void Miner::Update()
{
    ++m_iThirst;

    m_pStateMachine->Update();
}

bool Miner::HandleMessage(const Telegram& msg)
{
    return m_pStateMachine->HandleMessage(msg);
}
