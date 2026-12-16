#include "MainMenu.h"
#include "Keyboard.h"
#include "AudioController.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
#include "InputController.h"
#include "Hero.h"
#include "GameController.h"
#include "Song.h"

ObjectPool<MainMenu>* MainMenu::Pool;

MainMenu::MainMenu()
{
	m_nickName_1 = " ";
	m_nickName_2 = " ";
	m_timing = nullptr;
	m_renderer = nullptr;
	m_font = nullptr;
	m_input = nullptr;
	m_nameNum = 0;
	m_bg = nullptr;
}

MainMenu::~MainMenu()
{
	
}

void MainMenu::Initialize(Renderer* _renderer, Timing* _timing, TTFont* _font, InputController* _input)
{
	m_renderer = _renderer;
	m_timing = _timing;
	m_font = _font;
	m_input = _input;
	m_bg = SpriteSheet::Pool->GetResource();
	m_bg->Load("../Assets/Textures/BackGround.tga");
	
	m_song = AudioController::Instance().LoadSong("../Assets/Audio/Music/Track1.mp3");
	AudioController::Instance().Play(m_song);
}

void MainMenu::Update()
{
	m_font->Initialize(40);
	SDL_Point ws = m_renderer->GetWindowSize();
	SDL_FRect _rect = { 0,0,(float)ws.x, (float)ws.y };
	m_renderer->RenderTexture(m_bg, &_rect);

	m_font->Write(m_renderer->GetRenderer(), m_nickName_1.c_str(), SDL_Color{ 255,255,0 }, { 100,100 });

	m_font->Write(m_renderer->GetRenderer(), m_nickName_2.c_str(), SDL_Color{ 255,255,0 }, { 100,250 });
}

void MainMenu::HandleInput(SDL_Event _event, GameController* _gt)
{
	string temp;
	m_renderer->SetDrawColor({ 255,255,0 });
	if ((temp = m_input->KB()->TextInput(_event)) != "" && m_nameNum == 0)
	{
		m_nickName_1 += temp;
	}
	if (m_input->KB()->KeyUp(_event, SDLK_RETURN) && m_nameNum == 0)
	{
		if (m_nickName_1.size() > 1 && m_nickName_1.size() < 21)
		{
			m_nameNum = 1;
			return;
		}
		m_nickName_1 = "Please enter a valid name.";
		return;

	}

	if ((temp = m_input->KB()->TextInput(_event)) != "" && m_nameNum == 1)
	{
		m_nickName_2 += temp;
	}
	if (m_input->KB()->KeyUp(_event, SDLK_RETURN) && m_nickName_2.size() < 21 && m_nameNum == 1)
	{
		if (m_nickName_2.size() > 1)
		{
			_gt->SetLevel(1);
			_gt->GetLevel()->SetNickNames(m_nickName_1, m_nickName_2);
			return;
		}
		m_nickName_2 = "Please enter a valid name.";
		return;
	}
	if (m_input->KB()->KeyDown(_event, SDLK_BACKSPACE) && m_nameNum == 0)
	{
		if (m_nickName_1.size() > 2)
		{
			m_nickName_1.pop_back();
		}
		else
		{
			m_nickName_1 = " ";
		}

	}
	if (m_input->KB()->KeyDown(_event, SDLK_BACKSPACE) && m_nameNum == 1)
	{
		if (m_nickName_2.size() > 2)
		{
			m_nickName_2.pop_back();
		}
		else
		{
			m_nickName_2 = " ";
		}

	}

	

}