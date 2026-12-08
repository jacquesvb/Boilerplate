#include <memory>

#include "westworld/Common.h"
#include "westworld/EntityManager.h"
#include "westworld/MessageDispatcher.h"
#include "westworld/Miner.h"
#include "westworld/MinersWife.h"

int main()
{
    const int numUpdates = 100;
    const double timeStep = 0.8;

    std::unique_ptr<Miner> Bob = std::make_unique<Miner>(ent_Miner_Bob);
    std::unique_ptr<MinersWife> Elsa = std::make_unique<MinersWife>(ent_Elsa);

    EntityMgr->RegisterEntity(Bob.get());
    EntityMgr->RegisterEntity(Elsa.get());

    for (int i = 0; i < numUpdates; ++i)
    {
        AdvanceTime(timeStep);

        Bob->Update();
        Elsa->Update();

        Dispatch->DispatchDelayedMessages();
    }

    return 0;
}
