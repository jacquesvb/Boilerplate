#include "MinersWife.h"

#include "WifeStates.h"

MinersWife::MinersWife(int id)
    : BaseGameEntity(id),
      m_pStateMachine(std::make_unique<StateMachine<MinersWife>>(this)),
      m_bCooking(false)
{
    m_pStateMachine->SetCurrentState(DoHouseWork::Instance());
    m_pStateMachine->SetGlobalState(WifesGlobalState::Instance());
}

void MinersWife::Update()
{
    m_pStateMachine->Update();
}

bool MinersWife::HandleMessage(const Telegram& msg)
{
    return m_pStateMachine->HandleMessage(msg);
}
