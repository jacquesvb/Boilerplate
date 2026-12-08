#include "MinerStates.h"

#include <iostream>
#include "Common.h"
#include "MessageDispatcher.h"
#include "Miner.h"

using std::cout;

void EnterMineAndDigForNugget::Enter(Miner* pMiner)
{
    if (pMiner->Location() != goldmine)
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Walkin' to the gold mine";

        pMiner->ChangeLocation(goldmine);
    }
}

void EnterMineAndDigForNugget::Execute(Miner* pMiner)
{
    pMiner->AddToGoldCarried(1);

    pMiner->IncreaseFatigue();

    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Pickin' up a nugget";

    if (pMiner->PocketsFull())
    {
        pMiner->GetFSM()->ChangeState(VisitBankAndDepositGold::Instance());
    }
    else if (pMiner->Thirsty())
    {
        pMiner->GetFSM()->ChangeState(QuenchThirst::Instance());
    }
}

void EnterMineAndDigForNugget::Exit(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID())
         << ": Ah'm leavin' the gold mine with mah pockets full o' sweet gold";
}

bool EnterMineAndDigForNugget::OnMessage(Miner*, const Telegram&)
{
    return false;
}

void VisitBankAndDepositGold::Enter(Miner* pMiner)
{
    if (pMiner->Location() != bank)
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Goin' to the bank. Yes siree";

        pMiner->ChangeLocation(bank);
    }
}

void VisitBankAndDepositGold::Execute(Miner* pMiner)
{
    pMiner->DepositGold();

    cout << "\n" << GetNameOfEntity(pMiner->ID())
         << ": Depositin' gold. Total savings now: " << pMiner->MoneyInBank();

    if (pMiner->Rich())
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID())
             << ": Woohoo! Rich enough for now. Back home to mah li'l lady";

        pMiner->GetFSM()->ChangeState(GoHomeAndSleepTilRested::Instance());
    }
    else
    {
        pMiner->GetFSM()->ChangeState(EnterMineAndDigForNugget::Instance());
    }
}

void VisitBankAndDepositGold::Exit(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Leavin' the bank";
}

bool VisitBankAndDepositGold::OnMessage(Miner*, const Telegram&)
{
    return false;
}

void GoHomeAndSleepTilRested::Enter(Miner* pMiner)
{
    if (pMiner->Location() != shack)
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Walkin' home";

        pMiner->ChangeLocation(shack);

        Dispatch->DispatchMessage(SEND_MSG_IMMEDIATELY,
                                  pMiner->ID(),
                                  ent_Elsa,
                                  Msg_HiHoneyImHome,
                                  NO_ADDITIONAL_INFO);
    }
}

void GoHomeAndSleepTilRested::Execute(Miner* pMiner)
{
    if (pMiner->Fatigued())
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": ZZZZ...";

        pMiner->DecreaseFatigue();
    }
    else
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID())
             << ": All mah fatigue has drained away. Time to find more gold!";

        pMiner->GetFSM()->ChangeState(EnterMineAndDigForNugget::Instance());
    }
}

void GoHomeAndSleepTilRested::Exit(Miner*)
{
}

bool GoHomeAndSleepTilRested::OnMessage(Miner* pMiner, const Telegram& msg)
{
    switch (msg.Msg)
    {
    case Msg_StewReady:
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Okay hun, ahm a-comin'!";

        pMiner->GetFSM()->ChangeState(EatStew::Instance());

        return true;
    }

    return false;
}

void QuenchThirst::Enter(Miner* pMiner)
{
    if (pMiner->Location() != saloon)
    {
        cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Boy, ah sure is thusty! Walkin' to the saloon";

        pMiner->ChangeLocation(saloon);
    }
}

void QuenchThirst::Execute(Miner* pMiner)
{
    pMiner->BuyAndDrinkAWhiskey();

    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": That's mighty fine sippin' liquor";

    pMiner->GetFSM()->ChangeState(EnterMineAndDigForNugget::Instance());
}

void QuenchThirst::Exit(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Leavin' the saloon, feelin' good";
}

bool QuenchThirst::OnMessage(Miner*, const Telegram&)
{
    return false;
}

void EatStew::Enter(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Smells reaaal goood, Elsa!";
}

void EatStew::Execute(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID()) << ": Tastes real good too!";

    pMiner->GetFSM()->RevertToPreviousState();
}

void EatStew::Exit(Miner* pMiner)
{
    cout << "\n" << GetNameOfEntity(pMiner->ID())
         << ": Thank ya li'l lady. Ah better get back to whatever ah wuz doin'";
}

bool EatStew::OnMessage(Miner*, const Telegram&)
{
    return false;
}
