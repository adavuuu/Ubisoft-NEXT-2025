//-----------------------------------------------------------------------------
// Collider.h
// Collider class that entities can optionally use to become collision aware.
//-----------------------------------------------------------------------------

#pragma once

#include "../../../ContestAPI/app.h"

// Allows us to determine what two entity types are colliding
enum class CollisionLayer
{
    Player,
    Enemy,
    Pickup,
    World,
};

// We use a simple bounding box represented as min/max points to detect collisions
// Bottom left coordinate is min and top right coordinate is max
struct BoundingBox
{
    float minX;
    float maxX;
    float minY;
    float maxY;
};

// Collider is stored on any entity that requires collisions
class Collider
{
public:
    void UpdateBoundsFromCSimpleSprite(const CSimpleSprite& sprite);
    void DebugDraw() const;

    CollisionLayer layer;
    BoundingBox bounds;
};