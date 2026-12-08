#include "WifeStates.h"

#include <iostream>
#include "Common.h"
#include "MessageDispatcher.h"
#include "MinersWife.h"

using std::cout;

void WifesGlobalState::Enter(MinersWife*)
{
}

void WifesGlobalState::Execute(MinersWife* wife)
{
    if (!wife->Cooking() &&
        wife->GetFSM()->CurrentState() != VisitBathroom::Instance() &&
        RandFloat() < 0.1)
    {
        wife->GetFSM()->ChangeState(VisitBathroom::Instance());
    }
}

void WifesGlobalState::Exit(MinersWife*)
{
}

bool WifesGlobalState::OnMessage(MinersWife* wife, const Telegram& msg)
{
    switch (msg.Msg)
    {
    case Msg_HiHoneyImHome:
        cout << "\n" << GetNameOfEntity(wife->ID())
             << ": Hi honey. Let me make you some of mah fine country stew";

        wife->GetFSM()->ChangeState(CookStew::Instance());

        return true;
    }

    return false;
}

void VisitBathroom::Enter(MinersWife* wife)
{
    cout << "\n" << GetNameOfEntity(wife->ID())
         << ": Walkin' to the can. Need to powda mah pretty li'l nose";
}

void VisitBathroom::Execute(MinersWife* wife)
{
    cout << "\n" << GetNameOfEntity(wife->ID()) << ": Ahhhhhh! Sweet relief!";

    wife->GetFSM()->RevertToPreviousState();
}

void VisitBathroom::Exit(MinersWife* wife)
{
    cout << "\n" << GetNameOfEntity(wife->ID()) << ": Leavin' the john";
}

bool VisitBathroom::OnMessage(MinersWife*, const Telegram&)
{
    return false;
}

void DoHouseWork::Enter(MinersWife*)
{
}

void DoHouseWork::Execute(MinersWife* wife)
{
    switch (RandInt(0, 2))
    {
    case 0:
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Moppin' the floor";
        break;

    case 1:
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Washin' the dishes";
        break;

    case 2:
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Makin' the bed";
        break;
    }
}

void DoHouseWork::Exit(MinersWife*)
{
}

bool DoHouseWork::OnMessage(MinersWife*, const Telegram&)
{
    return false;
}

void CookStew::Enter(MinersWife* wife)
{
    if (!wife->Cooking())
    {
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Puttin' the stew in the oven";

        Dispatch->DispatchMessage(1.5,
                                  wife->ID(),
                                  wife->ID(),
                                  Msg_StewReady,
                                  NO_ADDITIONAL_INFO);

        wife->SetCooking(true);
    }
}

void CookStew::Execute(MinersWife* wife)
{
    cout << "\n" << GetNameOfEntity(wife->ID()) << ": Fussin' over food";
}

void CookStew::Exit(MinersWife*)
{
}

bool CookStew::OnMessage(MinersWife* wife, const Telegram& msg)
{
    switch (msg.Msg)
    {
    case Msg_StewReady:
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Stew ready! Let's eat";

        Dispatch->DispatchMessage(SEND_MSG_IMMEDIATELY,
                                  wife->ID(),
                                  ent_Miner_Bob,
                                  Msg_StewReady,
                                  NO_ADDITIONAL_INFO);

        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Puttin' the stew on the table";
        cout << "\n" << GetNameOfEntity(wife->ID()) << ": Time to do some more housework!";

        wife->SetCooking(false);

        wife->GetFSM()->ChangeState(DoHouseWork::Instance());

        return true;
    }

    return false;
}
