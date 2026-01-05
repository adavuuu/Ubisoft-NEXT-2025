//-----------------------------------------------------------------------------
// CollisionManager.h
// Manages collision detection logic for all Entities that are collision aware.
//-----------------------------------------------------------------------------

#pragma once

#include <vector>

class BoundingBox;
class Entity;

class CollisionManager
{
public:
    static void Update(std::vector<std::unique_ptr<Entity>>& entities);
    static void DebugRender(const std::vector<std::unique_ptr<Entity>>& entities);

private:
    static bool checkCollision(const BoundingBox& a, const BoundingBox& b);
};
