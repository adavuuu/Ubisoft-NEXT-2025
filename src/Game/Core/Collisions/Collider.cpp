//-----------------------------------------------------------------------------
// Collider.cpp
// Collider class that entities can optionally use to become collision aware.
//-----------------------------------------------------------------------------

#include "Collider.h"

void Collider::UpdateBoundsFromCSimpleSprite(const CSimpleSprite& sprite)
{
    // Get sprite dimensions (width/height are calculated from texture)
    float halfWidth = sprite.GetWidth() / 2.0f;
    float halfHeight = sprite.GetHeight() / 2.0f;
    float x, y;
    sprite.GetPosition(x, y);
    float scale = sprite.GetScale();
    float angle = sprite.GetAngle();

    // Define the 4 corners centered at origin
    float corners[4][2] = {
        {-halfWidth, -halfHeight},
        { halfWidth, -halfHeight},
        { halfWidth,  halfHeight},
        {-halfWidth,  halfHeight}
    };

    float cos_a = cosf(angle);
    float sin_a = sinf(angle);

    // Transform each corner and find min/max
    for (int i = 0; i < 4; i++) {
        // Apply scale
        float px = corners[i][0] * scale;
        float py = corners[i][1] * scale;

        // Apply rotation
        float rotX = px * cos_a - py * sin_a;
        float rotY = px * sin_a + py * cos_a;

        // Apply translation
        float finalX = rotX + x;
        float finalY = rotY + y;

        if (i == 0) {
            bounds.minX = bounds.maxX = finalX;
            bounds.minY = bounds.maxY = finalY;
        } else {
            if (finalX < bounds.minX) bounds.minX = finalX;
            if (finalX > bounds.maxX) bounds.maxX = finalX;
            if (finalY < bounds.minY) bounds.minY = finalY;
            if (finalY > bounds.maxY) bounds.maxY = finalY;
        }
    }
}

void Collider::DebugDraw() const
{
    // Draw bounding box for debugging
    App::DrawLine(bounds.minX, bounds.minY, bounds.maxX, bounds.minY, 0, 255, 0); // Bottom
    App::DrawLine(bounds.maxX, bounds.minY, bounds.maxX, bounds.maxY, 255, 0, 0); // Right
    App::DrawLine(bounds.maxX, bounds.maxY, bounds.minX, bounds.maxY, 255, 0, 0); // Top
    App::DrawLine(bounds.minX, bounds.maxY, bounds.minX, bounds.minY, 0, 0, 255); // Left
}