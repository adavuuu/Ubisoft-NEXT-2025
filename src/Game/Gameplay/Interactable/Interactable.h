//-----------------------------------------------------------------------------
// Interactable.h
// An interactable object in the world (ie. pickup)
//-----------------------------------------------------------------------------

#pragma once

#include "../Game/Core/Entity/Entity.h"

class CSimpleSprite;

class Interactable : public Entity
{
public:
    ~Interactable() override = default;

    void Init() override;
    void Update(float deltaTime, InputManager& inputManager) override;
    void Render() override;
    void Shutdown() override;

    Collider* GetCollider() override { return m_collider; }
    void OnCollision(Entity* other) override;

private:
    CSimpleSprite* m_sprite = nullptr;
    Collider* m_collider = nullptr;
};