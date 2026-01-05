//-----------------------------------------------------------------------------
// Interactable.cpp
// An interactable object in the world (ie. pickup)
//-----------------------------------------------------------------------------

#include "Interactable.h"

#include "../../Core/Collisions/Collider.h"

void Interactable::Init()
{
	// Initialize Base Entity
	this->SetPosition(250.0f, 250.0f);

    //------------------------------------------------------------------------
	// Initialize Player Sprite
	constexpr float animationSpeed = 1.0f / 15.0f; // 15 frames per second
	m_sprite = App::CreateSprite("./data/TestData/Test.bmp", 8, 4);
	m_sprite->SetPosition(this->GetXPos(), this->GetYPos());
	m_sprite->SetScale(1.0f);
	//------------------------------------------------------------------------

	// Initialize collision properties
	m_collider = new Collider();
	m_collider->layer = CollisionLayer::Pickup;
	m_collider->UpdateBoundsFromCSimpleSprite(*m_sprite);
}

void Interactable::Update(const float deltaTime, InputManager& inputManager)
{}

void Interactable::Render()
{
    //------------------------------------------------------------------------
	// Example Sprite Code....
	m_sprite->Draw();
	//------------------------------------------------------------------------
}

void Interactable::Shutdown()
{
    //------------------------------------------------------------------------
	// Example Sprite Code....
	delete m_sprite;
	delete m_collider;
	//------------------------------------------------------------------------
}

void Interactable::OnCollision(Entity* other)
{
	// Get other collider. If no collider then do nothing here.
	const Collider* otherCollider = other->GetCollider();
	if (!otherCollider)
	{
		return;
	}

	// Check what the Player collided with and act accordingly
	switch (otherCollider->layer)
	{
		case CollisionLayer::Player:
			m_alive = false;
		default:
			break;
	}
}
