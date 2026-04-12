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
<<<<<<< Updated upstream
#include "AudioController.h"
#include "SoundEffect.h"
#include "Song.h"
#include "WavDraw.h"
=======
#include "PhysicsController.h"
#include "SpriteSheet.h"
#include "SpriteAnim.h"
#include "RigidBody.h"
#include "Hero.h"

int GameController::m_inputDir = 0;
>>>>>>> Stashed changes

GameController::GameController()
{
	m_sdlEvent = { };
	m_renderer = nullptr;
	m_fArial20 = nullptr;
	m_input = nullptr;
	m_quit = false;
	m_audio = nullptr;
<<<<<<< Updated upstream
	m_effect = nullptr;
	m_song = nullptr;
	m_wavDraw = nullptr;
	m_zoomY = 5;
=======
	m_t = nullptr;
	m_zoomY = 5;
	m_rt = nullptr;
	m_physics = nullptr;
	m_fire = nullptr;
	m_smoke = nullptr;
	m_hero = nullptr;
>>>>>>> Stashed changes
}

GameController::~GameController()
{
	ShutDown();
}

void GameController::Initialize()
{
	AssetController::Instance().Initialize(10000000);
<<<<<<< Updated upstream
	m_renderer = &Renderer::Instance();
	m_renderer->Initialize();
=======
	srand(time(NULL)); //Set random seed for rand funciton to change
	m_t = &Timing::Instance();
>>>>>>> Stashed changes
	m_input = &InputController::Instance();
	m_renderer = &Renderer::Instance();
	m_renderer->Initialize(); //primary resolution already here with initialization
	m_input->Initialize(m_renderer->GetWindow());
	m_fArial20 = new TTFont();
	m_fArial20->Initialize(20);
<<<<<<< Updated upstream
	m_inputText = " ";
	m_audio = &AudioController::Instance();
	m_effect = m_audio->LoadEffect("../Assets/Audio/Effects/Whoosh.wav");
	m_song = m_audio->LoadSong("../Assets/Audio/Music/Track1.mp3");
	m_wavDraw = new WAVDraw();
=======
	m_physics = &PhysicsController::Instance();

	SpriteSheet::Pool = new ObjectPool<SpriteSheet>();
	SpriteAnim::Pool = new ObjectPool<SpriteAnim>();

	m_fire = SpriteSheet::Pool->GetResource();
	m_fire->Load("../Assets/Textures/Fire.tga");
	m_fire->SetSize(6, 10, 64, 64);
	m_fire->AddAnimation(ANIM_IDLE, 0, 60, 20.0f);
	m_fire->SetBlendMode(SDL_BLENDMODE_BLEND);

	m_smoke = SpriteSheet::Pool->GetResource();
	m_smoke->Load("../Assets/Textures/Smoke.tga");
	m_smoke->SetSize(5, 6, 128, 128);
	m_smoke->AddAnimation(ANIM_SMOKE_RISE, 0, 30, 20.0f);
	m_smoke->SetBlendMode(SDL_BLENDMODE_BLEND);

	m_circle = SpriteSheet::Pool->GetResource();
	m_circle->Load("../Assets/Textures/Circle.tga");
	m_circle->SetSize(1, 1, 32, 32);
	m_circle->AddAnimation(ANIM_IDLE, 0, 1, 0);
	m_circle->SetBlendMode(SDL_BLENDMODE_BLEND);

	m_hero = new Hero();
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream

	if (m_input->KB()->KeyUp(_event, SDLK_P))
	{
		m_audio->Play(m_effect);
	}
	if (m_input->KB()->KeyUp(_event, SDLK_SPACE))
	{
		m_audio->Play(m_song);
	}
	if (m_input->KB()->KeyUp(_event, SDLK_S))
	{
		m_audio->StopMusic();
	}
	if (m_input->KB()->KeyUp(_event, SDLK_D))
	{
		m_audio->PauseMusic();
	}
	if (m_input->KB()->KeyUp(_event, SDLK_F))
	{
		m_audio->ResumeMusic();
	}
	if (m_input->KB()->KeyUp(_event, SDLK_Y))
	{
		m_zoomY += 0.5f;
	}
	if (m_input->KB()->KeyUp(_event, SDLK_U))
	{
		m_zoomY -= 0.5f;
	}
	/*
	else if ((temp = m_input->KB()->TextInput(_event)) != "")
	{
		m_inputText += temp;
	}
	else if (m_input->KB()->KeyUp(m_sdlEvent, SDLK_RETURN))
	{
		m_inputText = " ";
	}

	m_keyStates = "Current Keys Down : ";
	if (m_input->KB()->GetKeyStates()[SDL_SCANCODE_W])
	{
		m_keyStates += "W ";
	}
	if (m_input->KB()->GetKeyStates()[SDL_SCANCODE_S])
	{
		m_keyStates += "S ";
	}
	//mouse input
	if (m_input->MS()->LDown())
	{
		m_keyStates += "Left Mouse ";
	}
	if (m_input->MS()->RDown())
	{
		m_keyStates += "Right Mouse ";
	}
	if (m_input->MS()->MDown())
	{
		m_keyStates += "Middle Mouse ";
	}
	//gamepad info
	if ((m_input->GP()->Added(_event)) || (m_input->GP()->Removed(_event)))
	{
		m_gpInfo = m_input->GP()->ToString();
	}

	for (GamepadInfo* gp : m_input->GP()->GetGamepads())
	{
		if ((gp->ButtonDown(_event) != SDL_GAMEPAD_BUTTON_INVALID) ||
			(gp->ButtonUp(_event) != SDL_GAMEPAD_BUTTON_INVALID) || 
			(gp->ProcessMotion(_event)))
		{
			m_gpInfo = m_input->GP()->ToString();
		}
	}
*/

		
=======
	if (m_input->KB()->GetKeyStates()[SDL_SCANCODE_E])
	{
		m_physics->AddParticle(glm::vec2{ 300 + rand() % 400 ,250}, 3 + rand() % 5);
	}
	m_hero->HandleInput(_event, m_t->GetDeltaTime());
>>>>>>> Stashed changes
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
}
void GameController::RunGame()
{
	Initialize();
<<<<<<< Updated upstream
	m_input->GP()->Detect();
	m_gpInfo = m_input->GP()->ToString();
=======
>>>>>>> Stashed changes

	while (!m_quit)
	{
		m_t->Tick();

		m_renderer->SetDrawColor({ 255, 255, 255, 255 });
		m_renderer->ClearScreen();

		while (SDL_PollEvent(&m_sdlEvent))
		{
			HandleInput(m_sdlEvent);
		}
<<<<<<< Updated upstream
		
		m_wavDraw->DrawWave(m_effect->GetData(), m_renderer, m_zoomY);
=======

		m_physics->Update(m_t->GetDeltaTime());
		m_hero->Update(m_t->GetDeltaTime());

		m_hero->Render(m_renderer);
>>>>>>> Stashed changes

		SDL_RenderPresent(m_renderer->GetRenderer());
	}
}