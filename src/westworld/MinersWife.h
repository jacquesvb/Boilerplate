#ifndef WESTWORLD_MINERS_WIFE_H
#define WESTWORLD_MINERS_WIFE_H

#include <memory>
#include "BaseGameEntity.h"
#include "StateMachine.h"

class MinersWife : public BaseGameEntity
{
private:
    std::unique_ptr<StateMachine<MinersWife>> m_pStateMachine;

    bool m_bCooking;

public:
    MinersWife(int id);

    void Update() override;
    bool HandleMessage(const Telegram& msg) override;

    StateMachine<MinersWife>* GetFSM() const { return m_pStateMachine.get(); }

    bool Cooking() const { return m_bCooking; }
    void SetCooking(bool val) { m_bCooking = val; }
};

#endif
