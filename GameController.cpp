#include "GameController.h"
#include "Renderer.h"
#include "SpriteSheet.h"
#include "TTFont.h"
#include "Timing.h"
#include "Level.h"
#include "RenderTarget.h"
#include "InputController.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "Gamepad.h"
#include "AudioController.h"
#include "SoundEffect.h"
#include "Song.h"
#include "WavDraw.h"

GameController::GameController()
{
	m_sdlEvent = { };
	m_renderer = nullptr;
	m_fArial20 = nullptr;
	m_input = nullptr;
	m_quit = false;
	m_audio = nullptr;
	m_effect = nullptr;
	m_song = nullptr;
	m_wavDraw = nullptr;
	m_t = nullptr;
	m_zoomY = 5;
	srand(time(0)); //Set random seed for rand funciton to change
}

GameController::~GameController()
{
	ShutDown();
}

void GameController::Initialize()
{
	m_t = &Timing::Instance();
	AssetController::Instance().Initialize(10000000);
	m_renderer = &Renderer::Instance();
	m_renderer->Initialize();
	m_input = &InputController::Instance();
	m_input->Initialize(m_renderer->GetWindow());
	m_fArial20 = new TTFont();
	m_fArial20->Initialize(20);
	m_inputText = " ";
	m_audio = &AudioController::Instance();
	Level::Pool = new ObjectPool<Level>();
	SpriteSheet::Pool = new ObjectPool<SpriteSheet>();
	SpriteAnim::Pool = new ObjectPool<SpriteAnim>();
	Unit::Pool = new ObjectPool<Unit>();
	m_effect = m_audio->LoadEffect("../Assets/Audio/Effects/Whoosh.wav");
	m_song = m_audio->LoadSong("../Assets/Audio/Music/Track1.mp3");
	m_wavDraw = new WAVDraw();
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
		
}

void GameController::ShutDown()
{
	delete m_fArial20;
	delete m_wavDraw;
}
void GameController::RunGame()
{
	Initialize();
	m_input->GP()->Detect();
	m_gpInfo = m_input->GP()->ToString();
	Level* level = Level::Pool->GetResource();
	level->LevelOne();
	while (!m_quit)
	{
		m_renderer->SetDrawColor({ 255, 255, 255, 255 });
		m_renderer->ClearScreen();

		while (SDL_PollEvent(&m_sdlEvent))
		{
			HandleInput(m_sdlEvent);
		}

		level->Update(m_renderer, m_t);

		
		//Constant text
		string instructions = "[D]ecrease speed [I]ncrease speed [S]ave [L]oad [ESC] Quit";
		m_fArial20->Write(m_renderer->GetRenderer(), instructions.c_str(), SDL_Color{0,0,255}, SDL_Point{10, 10});

		SDL_RenderPresent(m_renderer->GetRenderer());
	}
}