#include "GameController.h"
#include "InputController.h"
#include "AudioController.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
#include "Level.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "Gamepad.h"
#include "SoundEffect.h"
#include "Song.h"
#include "WavDraw.h"
#include "PhysicsController.h"
#include "SpriteSheet.h"
#include "SpriteAnim.h"
#include "RigidBody.h"
#include "Hero.h"
#include "MainMenu.h"


GameController::GameController()
{
	m_sdlEvent = { };
	m_renderer = nullptr;
	m_fArial20 = nullptr;
	m_input = nullptr;
	m_quit = false;
	m_audio = nullptr;
	m_zoomY = 5;
	m_main = nullptr;
	m_level = nullptr;
	m_t = nullptr;
	m_zoomY = 5;
	m_rt = nullptr;
	m_physics = nullptr;
	m_fire = nullptr;
	m_smoke = nullptr;
	m_hero = nullptr;
	m_levelState = 0;

}

GameController::~GameController()
{
	ShutDown();
}

void GameController::Initialize()
{
	AssetController::Instance().Initialize(100000000);

	m_renderer = &Renderer::Instance();
	m_renderer->Initialize();

	srand(time(NULL)); //Set random seed for rand funciton to change
	m_t = &Timing::Instance();

	m_input = &InputController::Instance();
	m_renderer = &Renderer::Instance();
	m_renderer->Initialize(); //primary resolution already here with initialization
	m_input->Initialize(m_renderer->GetWindow());
	m_fArial20 = new TTFont();
	m_fArial20->Initialize(20);

	m_inputText = " ";
	m_audio = &AudioController::Instance();
	SpriteSheet::Pool = new ObjectPool<SpriteSheet>();
	SpriteAnim::Pool = new ObjectPool<SpriteAnim>();
	Level::Pool = new ObjectPool<Level>();
	MainMenu::Pool = new ObjectPool<MainMenu>();
	m_level = Level::Pool->GetResource();
	m_main = MainMenu::Pool->GetResource(); //Wondering if I should have coupled the menu class into level or leave it separated
	m_physics = &PhysicsController::Instance();

}

void GameController::HandleInput(SDL_Event _event)
{
	m_input->Process();

	string temp;
	if ((m_sdlEvent.type == SDL_EVENT_QUIT) ||
		(m_input->KB()->KeyUp(m_sdlEvent, SDLK_ESCAPE)))
	{
		m_quit = true;
	}

	if (m_levelState >= 1)
	{
		m_level->HandleInput(_event, this);
	}
	else
	{
		m_main->HandleInput(_event, this);
	}

}

void GameController::ShutDown()
{
	if (m_fArial20 != nullptr)
	{
		delete m_fArial20;
		m_fArial20 = nullptr;
	}
	if (m_hero != nullptr)
	{
		delete m_hero;
		m_hero = nullptr;
	}
	delete SpriteSheet::Pool;
	delete SpriteAnim::Pool;
	delete Hero::Pool;
	delete MainMenu::Pool;
	delete Level::Pool;
}
void GameController::RunGame()
{
	Initialize();
	m_input->GP()->Detect();
	m_gpInfo = m_input->GP()->ToString();

	m_main->Initialize(m_renderer, m_t, m_fArial20, m_input);
	m_level->Initialize(m_renderer, m_t, m_fArial20, m_input);
	m_t->SetFPS(60);
	
	while (!m_quit)
	{
		m_t->Tick();

		m_renderer->SetDrawColor({ 255, 255, 255, 255 });
		m_renderer->ClearScreen();

		while (SDL_PollEvent(&m_sdlEvent))
		{
			HandleInput(m_sdlEvent);
		}


		m_physics->Update(m_t->GetDeltaTime());
		if (m_levelState >= 1)
		{
			m_level->Update();
		}
		else
		{
			m_main->Update();
		
		}
		
		m_t->CapFPS();

		SDL_RenderPresent(m_renderer->GetRenderer());
	}
}