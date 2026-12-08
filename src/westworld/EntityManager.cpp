#include "EntityManager.h"

#include "BaseGameEntity.h"

EntityManager* EntityManager::Instance()
{
    static EntityManager instance;
    return &instance;
}

void EntityManager::RegisterEntity(BaseGameEntity* NewEntity)
{
    m_EntityMap.insert(std::make_pair(NewEntity->ID(), NewEntity));
}

BaseGameEntity* EntityManager::GetEntityFromID(int id) const
{
    EntityMap::const_iterator ent = m_EntityMap.find(id);

    return ent != m_EntityMap.end() ? ent->second : nullptr;
}

void EntityManager::RemoveEntity(BaseGameEntity* pEntity)
{
    m_EntityMap.erase(pEntity->ID());
}
