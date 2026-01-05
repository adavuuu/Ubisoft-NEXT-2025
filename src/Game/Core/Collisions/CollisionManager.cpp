//-----------------------------------------------------------------------------
// CollisionManager.cpp
// Manages collision detection logic for all Entities that are collision aware.
//-----------------------------------------------------------------------------

#include "CollisionManager.h"

#include "Collider.h"
#include "src/Game/Core/Entity/Entity.h"

void CollisionManager::Update(std::vector<std::unique_ptr<Entity>>& entities)
{
    for (int i = 0; i < entities.size(); i++)
    {
        if (!entities[i]->GetCollider())
        {
            continue;
        }

        for (int j = i + 1; j < entities.size(); j++)
        {
            if (!entities[j]->GetCollider())
            {
                continue;
            }

            if (
                checkCollision(
                    entities[i]->GetCollider()->bounds,
                    entities[j]->GetCollider()->bounds
                )
            ) {
                entities[i]->OnCollision(entities[j].get());
                entities[j]->OnCollision(entities[i].get());
            }
        }
    }
}

void CollisionManager::DebugRender(const std::vector<std::unique_ptr<Entity>>& entities)
{
    for (auto& entity : entities)
    {
       if (entity->GetCollider())
       {
           entity->GetCollider()->DebugDraw();
       }
    }
}

bool CollisionManager::checkCollision(const BoundingBox& a, const BoundingBox& b)
{
    if (!(a.maxX < b.minX || b.maxX < a.minX || a.maxY < b.minY || b.maxY < a.minY))
    {
        return true;
    }
    return false;
}
