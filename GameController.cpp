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
	m_zoomY = 5;
}

GameController::~GameController()
{
	ShutDown();
}

void GameController::Initialize()
{
	AssetController::Instance().Initialize(10000000);
	m_renderer = &Renderer::Instance();
	m_renderer->Initialize();
	m_input = &InputController::Instance();
	m_input->Initialize(m_renderer->GetWindow());
	m_fArial20 = new TTFont();
	m_fArial20->Initialize(20);
	m_inputText = " ";
	m_audio = &AudioController::Instance();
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

	while (!m_quit)
	{
		m_renderer->SetDrawColor({ 255, 255, 255, 255 });
		m_renderer->ClearScreen();

		while (SDL_PollEvent(&m_sdlEvent))
		{
			HandleInput(m_sdlEvent);
		}

		if (m_audio->GetMusic() != nullptr)
		{
			string musInfo = ("Music: Name - " + m_audio->GetMusicTitle());
			musInfo += ("     Position - " + m_audio->MusicPosition() + "/" + m_audio->GetMusicLength()).c_str();
			m_fArial20->Write(m_renderer->GetRenderer(), musInfo.c_str(), SDL_Color{ 0, 0, 255 }, { 50, 50 });
		}
		int count = 0;
		for (auto const& effect : m_audio->GetEffects())
		{
			string effInfo = ("Effect: Name - " + effect->m_name);
			m_fArial20->Write(m_renderer->GetRenderer(), effInfo.c_str(),
				SDL_Color{ 255, 0, 0 }, { 50, 100 + count * 30 });
			count++;
		}
		
		m_wavDraw->DrawWave(m_effect->GetData(), m_renderer, m_zoomY);

		SDL_RenderPresent(m_renderer->GetRenderer());
	}
}