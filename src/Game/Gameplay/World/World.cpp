#include <iostream>

#include "World.h"

#include "../Player/Player.h"
#include "../Interactable/Interactable.h"
#include "../../Core/UI/UIManager.h"
#include "../../Core/UI/UIText.h"
#include "../../Core/UI/UIButton.h"
#include "../../Core/UI/UIPanel.h"
#include "../../Core/UI/UIScreen.h"
#include "../../Core/Input/InputManager.h"
#include "../../Core/Collisions/CollisionManager.h"

#include "../../Screens/MainMenu.h"
#include "../../Screens/Options.h"

// Enable this if we want to draw collision bounding boxes
#define ENABLE_COLLISION_DEBUG_DRAW

void World::Init()
{
	// Create a new player (will call Init inside)
	player = spawnEntity<Player>();

	// Create an interactable object
	spawnEntity<Interactable>();

	//------------------------------------------------------------------------
	// EXAMPLE PANEL (TEXT & BUTTON)
	ui_manager = new UIManager();

	ui_manager->Init();

	auto mainMenu = std::make_shared<MainMenu>(ui_manager);
    ui_manager->AddScreen("MainMenu", mainMenu);
	ui_manager->SetActiveScreen("MainMenu");
	auto options = std::make_shared<Options>(ui_manager);
    ui_manager->AddScreen("Options", options);

	// m_uiScreen = std::make_shared<UIScreen>();

	// // Example panel
	// auto panel = std::make_shared<UIPanel>();
	// panel->SetPosition(0, 50);
	// panel->SetSize(500, 500);
	// ui_manager->AddElement(panel);

    // // Example text
    // auto title = std::make_shared<UIText>("Hello UI System!");
    // title->SetPosition(50, 50);
    // title->SetColor(255, 255, 0);
	// ui_manager->AddElement(title);
    // panel->AddChildElement(title);

    // // Example button
    // auto button = std::make_shared<UIButton>("Start Game");
    // button->SetPosition(50, 120);
    // button->SetSize(200, 200);
    // button->SetText("Start Game");
    // button->SetOnClickCallback([]() {
    //     std::cout << "Button pressed" << std::endl;
    // });
	// ui_manager->AddElement(button);
    // panel->AddChildElement(button);

	// m_uiScreen->AddPanel(panel);
	// m_uiScreen->Init();

	//------------------------------------------------------------------------
	input_manager = new InputManager();
	input_manager->Init();
}

void World::Update(const float deltaTime)
{
	// Update all entities
	for (auto& entity : m_entities)
	{
		if (entity->IsAlive())
		{
			entity->Update(deltaTime, *input_manager);
		}
	}

	// Handle collision entities after moved positions
	CollisionManager::Update(m_entities);

	// Clean up any dead entities
	m_entities.erase(
		std::remove_if(
			m_entities.begin(),
			m_entities.end(),
			[](const std::unique_ptr<Entity>& entity) { return !entity->IsAlive(); }
		),
		m_entities.end()
	);

	//------------------------------------------------------------------------
	// Sample Sound.
	//------------------------------------------------------------------------
	if (input_manager->IsActionInputted(ACTION_PLAY))
	{
		App::PlayAudio("./Data/TestData/Test.wav", true);
	}
	if (input_manager->IsActionInputted(ACTION_PAUSE))
	{
		App::StopAudio("./Data/TestData/Test.wav");
	}

	//------------------------------------------------------------------------
	// EXAMPLE TEXT & BUTTON
	float mouseX = input_manager->GetMousePosX();
	float mouseY = input_manager->GetMousePosY();

	ui_manager->HandleMouseMove(mouseX, mouseY);

	if (input_manager->IsActionInputted(ACTION_SELECT))
	{
		ui_manager->HandleMouseClick(mouseX, mouseY);
	}
	//------------------------------------------------------------------------

}

void World::Render()
{
	for (auto& entity : m_entities)
	{
		if (entity->IsAlive())
		{
			entity->Render();
		}
	}

	// //------------------------------------------------------------------------
	// // Example Line Drawing.
	// //------------------------------------------------------------------------
	// static float a = 0.0f;
	// const float r = 1.0f;
	// float g = 1.0f;
	// float b = 1.0f;
	// a += 0.1f;
	// for (int i = 0; i < 20; i++)
	// {

	// 	const float sx = 200 + sinf(a + i * 0.1f) * 60.0f;
	// 	const float sy = 200 + cosf(a + i * 0.1f) * 60.0f;
	// 	const float ex = 700 - sinf(a + i * 0.1f) * 60.0f;
	// 	const float ey = 700 - cosf(a + i * 0.1f) * 60.0f;
	// 	g = (float)i / 20.0f;
	// 	b = (float)i / 20.0f;
	// 	App::DrawLine(sx, sy, ex, ey, r, g, b);
	// }

	// //------------------------------------------------------------------------
	// // Example Triangle Drawing.
	// //------------------------------------------------------------------------
	// App::DrawTriangle(600.0f, 300.0f, 650.0f, 400.0f, 700.0f, 300.0f, 0.0f, 1.0f, 1.0f);
	// App::DrawTriangle(800.0f, 300.0f, 850.0f, 400.0f, 900.0f, 300.0f, 0.0f, 1.0f, 1.0f, true);

	ui_manager->Draw();

#ifdef ENABLE_COLLISION_DEBUG_DRAW
	CollisionManager::DebugRender(m_entities);
#endif
}

void World::Shutdown()
{
	ui_manager->Shutdown();
	input_manager->Shutdown();

	delete ui_manager;
	delete input_manager;

	// No need to delete/shutdown each entity manually, since they are stored as unique_ptrs
	for (auto& entity : m_entities)
	{
		entity->Shutdown();
	}
	m_entities.clear();
}