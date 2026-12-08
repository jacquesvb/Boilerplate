#ifndef WESTWORLD_ENTITY_MANAGER_H
#define WESTWORLD_ENTITY_MANAGER_H

#include <map>

class BaseGameEntity;

class EntityManager
{
private:
    typedef std::map<int, BaseGameEntity*> EntityMap;

    EntityMap m_EntityMap;

    EntityManager() {}
    EntityManager(const EntityManager&) = delete;
    EntityManager& operator=(const EntityManager&) = delete;

public:
    static EntityManager* Instance();

    void RegisterEntity(BaseGameEntity* NewEntity);

    BaseGameEntity* GetEntityFromID(int id) const;

    void RemoveEntity(BaseGameEntity* pEntity);
};

#define EntityMgr EntityManager::Instance()

#endif
