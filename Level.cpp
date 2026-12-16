#include "Level.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "Gamepad.h"
#include "AudioController.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
#include "InputController.h"
#include "Hero.h"
#include "GameController.h"
#include "SoundEffect.h"
#include "Song.h"

ObjectPool<Level>* Level::Pool;

Level::Level()
{
	m_currentTime = 0.0f;
	m_mapSizeX = 0;
	m_mapSizeY = 0;
	m_gameTime = 0;
	m_currentTime = 0.0f;
	m_saved = 0;
	m_loaded = 0;
	m_font = nullptr;
	m_effect = nullptr;
	m_input = nullptr;
	m_hero_1 = nullptr;
	m_hero_2 = nullptr;
	m_song = nullptr;
	m_renderer = nullptr;
	m_timing = nullptr;
	m_nickName_1 = " ADASDAdd";
	m_nickName_2 = "ASAASA";
	
}

Level::~Level()
{
	m_font->ShutDown();
	m_hero_1 = nullptr;
	m_hero_2 = nullptr;

}

void Level::AssignNonDefaultValues()
{
	m_mapSizeX = 1920;
	m_mapSizeY = 1080;

	Resource::AssignNonDefaultValues();
}




void Level::AutoSave(std::ostream& _stream)
{
	m_saved = true;
	Serialize(_stream);
}



void Level::Serialize(std::ostream& _stream)
{
	m_saved += 1;
	_stream.write(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.write(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.write(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));
	_stream.write(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.write(reinterpret_cast<char*>(&m_loaded), sizeof(m_loaded));


	int numberOfPlayers = m_players.size();
	cout << "Players saved: " << numberOfPlayers << endl;
	_stream.write(reinterpret_cast<char*>(&numberOfPlayers), sizeof(int));
	for (int count = 0; count < numberOfPlayers; count++)
	{
		SerializePointer(_stream, m_players[count]);
	}

	Resource::Serialize(_stream);
}

void Level::Deserialize(std::istream& _stream)
{
	ClearLevel();
	_stream.read(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.read(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.read(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));
	_stream.read(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.read(reinterpret_cast<char*>(&m_loaded), sizeof(m_loaded));
	m_loaded += 1;

	int numberOfPlayers;
	_stream.read(reinterpret_cast<char*>(&numberOfPlayers), sizeof(numberOfPlayers));
	cout << "Warriors loaded: " << numberOfPlayers << endl;
	for (int count = 0; count < numberOfPlayers; count++)
	{
		Hero* player;
		DeserializePointer(_stream, player);
		m_players.push_back(player);
		glm::vec2 p = player->GetRigidBody()->GetPosition();
		cout << glm::to_string(p) << endl;
		player->GetRigidBody()->SetPosition(p);

	}

	Resource::Deserialize(_stream);

}

void Level::ToString()
{
	cout << "LEVEL" << endl;
	cout << "MapSizeX: " << m_mapSizeX << endl;
	cout << "MapSizeY: " << m_mapSizeY << endl;
	Resource::ToString();
}



void Level::PollKeys(InputController* _input, SDL_Event _event)
{
}

void Level::ClearLevel()
{
	if (m_players.size() != 0)
	{
		for (int count = 0; count < m_players.size(); count++)
		{
			m_players[count]->ReleaseResource();
			Level::Pool->ReleaseResource(this);
		}
	}
	m_players.clear();
}


void Level::Initialize(Renderer* _renderer, Timing* _timing, TTFont* _font, InputController* _input)
{
	m_renderer = _renderer;
	m_timing = _timing;
	m_font = _font;
	m_font->Initialize(20);
	m_input = _input;
	Hero::Pool = new ObjectPool<Hero>();
	m_hero_1 = Hero::Pool->GetResource();
	m_hero_2 = Hero::Pool->GetResource();
	m_hero_1->Initialize(glm::vec2{20,30});
	m_hero_2->Initialize(glm::vec2{20,330});
	m_players.push_back(m_hero_1);
	m_players.push_back(m_hero_2);
	m_effect = AudioController::Instance().LoadEffect("../Assets/Audio/Effects/Whoosh.wav");
	m_song = AudioController::Instance().LoadSong("../Assets/Audio/Music/Track1.mp3");
	AudioController::Instance().Play(m_song);

}

void Level::HandleInput(SDL_Event _event, GameController* _gt)
{
	m_hero_1->HandleInput(_event, m_timing->GetDeltaTime());
	m_hero_2->HandleInput(_event, m_timing->GetDeltaTime());

	if (m_input->MS()->LDown()) // just hard coding center 
	{ 
		m_hero_1->GetRigidBody()->SetPosition(glm::vec2{ m_input->MS()->GetX() - 140, m_input->MS()->GetY() - 85});
	}

	if (m_input->MS()->RDown())
	{
		m_hero_2->GetRigidBody()->SetPosition(glm::vec2{ m_input->MS()->GetX() - 140, m_input->MS()->GetY() - 85 });
	}

	if (m_input->KB()->KeyUp(_event, SDLK_F5)) //save
	{
		std::ofstream writeStream("saveGame.bin", ios::out | ios::binary);
		Serialize(writeStream);
		writeStream.close();
	}
	if (m_input->KB()->KeyUp(_event, SDLK_F7)) //Load
	{
		std::ifstream readStream("saveGame.bin", ios::in | ios::binary);
		Deserialize(readStream);
		readStream.close();
	}

	if (m_input->KB()->KeyDown(_event, SDLK_W))
	{
		glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
		p += glm::vec2{ 0, -100 };
		m_hero_1->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_A))
	{
		glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
		p += glm::vec2{ -100, 0 };
		m_hero_1->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_S))
	{
		glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
		p += glm::vec2{ 0, 100 };
		m_hero_1->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_D))
	{
		glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
		p += glm::vec2{ 100, 0 };
		m_hero_1->GetRigidBody()->SetPosition(p);
	}

	if (m_input->KB()->KeyDown(_event, SDLK_UP))
	{
		glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
		p += glm::vec2{ 0, -100 };
		m_hero_2->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_LEFT))
	{
		glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
		p += glm::vec2{ -100, 0 };
		m_hero_2->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_DOWN))
	{
		glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
		p += glm::vec2{ 0, 100 };
		m_hero_2->GetRigidBody()->SetPosition(p);
	}
	if (m_input->KB()->KeyDown(_event, SDLK_RIGHT))
	{
		glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
		p += glm::vec2{ 100, 0 };
		m_hero_2->GetRigidBody()->SetPosition(p);
	}

	for (GamepadInfo* gp : m_input->GP()->GetGamepads())
	{

		if (gp->ProcessMotion(_event))
		{
			if ((gp->GetLeftStick().x <= 300 && gp->GetLeftStick().x >= -300) && (gp->GetLeftStick().y <= 300 && gp->GetLeftStick().y >= -300))
			{
				m_hero_1->GetRigidBody()->SetVelocity({ 0,0 });
			}
			else
			{
				glm::vec2 dir = { gp->GetLeftStick().x, gp->GetLeftStick().y };
				dir = glm::normalize(dir);
				m_hero_1->GetRigidBody()->SetVelocity(dir * 100);
			}

			if ((gp->GetRightStick().x <= 300 && gp->GetRightStick().x >= -300) && (gp->GetRightStick().y <= 300 && gp->GetRightStick().y >= -300))
			{
				m_hero_2->GetRigidBody()->SetVelocity({ 0,0 });
			}
			else
			{
				glm::vec2 dir = { gp->GetRightStick().x, gp->GetRightStick().y };
				dir = glm::normalize(dir);
				m_hero_2->GetRigidBody()->SetVelocity(dir * 100);
			}
		}
			/*if (gp->GetLeftStick().x > 350)
			{
				glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
				p += glm::vec2{ 100, 0 } * m_timing->GetDeltaTime();
				m_hero_1->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetLeftStick().x < -350)
			{
				glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
				p += glm::vec2{ -100, 0 } * m_timing->GetDeltaTime();
				m_hero_1->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetLeftStick().y < 1050)
			{
				glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
				p += glm::vec2{ 0, -100 } * m_timing->GetDeltaTime();
				m_hero_1->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetLeftStick().y > -1050)
			{
				glm::vec2 p = m_hero_1->GetRigidBody()->GetPosition();
				p += glm::vec2{ 0, 100 } * m_timing->GetDeltaTime();
				m_hero_1->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetRightStick().x > 350)
			{
				glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
				p += glm::vec2{ 100, 0 } *m_timing->GetDeltaTime();
				m_hero_2->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetRightStick().x < -350)
			{
				glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
				p += glm::vec2{ -100, 0 } *m_timing->GetDeltaTime();
				m_hero_2->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetRightStick().y < 1050)
			{
				glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
				p += glm::vec2{ 0, -100 } *m_timing->GetDeltaTime();
				m_hero_2->GetRigidBody()->SetPosition(p);
			}
			if (gp->GetRightStick().y > -1050)
			{
				glm::vec2 p = m_hero_2->GetRigidBody()->GetPosition();
				p += glm::vec2{ 0, 100 } *m_timing->GetDeltaTime();
				m_hero_2->GetRigidBody()->SetPosition(p);
			}*/
		
	}
}

void Level::Update()
{
	m_font->Initialize(20);
	m_renderer->SetDrawColor({ 255,255,255 });
	m_hero_1->Update(m_timing->GetDeltaTime());
	m_hero_2->Update(m_timing->GetDeltaTime());

	m_hero_1->Render(m_renderer);
	m_hero_2->Render(m_renderer);

	m_gameTime += m_timing->GetDeltaTime();

	glm::vec2 p_1 = m_hero_1->GetRigidBody()->GetPosition();
	m_font->Write(m_renderer->GetRenderer(), m_nickName_1.c_str(), SDL_Color{0,255,0}, SDL_Point{(int)p_1.x, (int)p_1.y});

	string wins = "Wins: " + std::to_string(m_hero_1->GetWins());
	string losses = "Losses: " + std::to_string(m_hero_1->GetLosses());

	m_font->Write(m_renderer->GetRenderer(), wins.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ (int)p_1.x, (int)p_1.y + 20 });
	m_font->Write(m_renderer->GetRenderer(), losses.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ (int)p_1.x, (int)p_1.y + 40 });

	wins = "Wins: " + std::to_string(m_hero_2->GetWins());
	losses = "Losses: " + std::to_string(m_hero_2->GetLosses());

	glm::vec2 p_2 = m_hero_2->GetRigidBody()->GetPosition();
	m_font->Write(m_renderer->GetRenderer(), m_nickName_2.c_str(), SDL_Color{ 0,255,0 }, SDL_Point{ (int)p_2.x, (int)p_2.y });
	m_font->Write(m_renderer->GetRenderer(), wins.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ (int)p_2.x, (int)p_2.y + 20 });
	m_font->Write(m_renderer->GetRenderer(), losses.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ (int)p_2.x, (int)p_2.y + 40 });
	


	string FPS = "FPS: " + to_string(m_timing->GetFPS());
	m_font->Write(m_renderer->GetRenderer(), FPS.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 20, 1000 });

	string time = "game time: " + to_string((int)m_gameTime);
	m_font->Write(m_renderer->GetRenderer(), time.c_str(), SDL_Color{0,0,255 }, SDL_Point{120, 1000 });

	string save = "saved: " + to_string(m_saved);
	m_font->Write(m_renderer->GetRenderer(), save.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 320, 1000 });
	string load = "loaded: " + to_string(m_loaded);
	m_font->Write(m_renderer->GetRenderer(), load.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 420, 1000 });

	m_font->Write(m_renderer->GetRenderer(), "[ESC] Quit", SDL_Color{ 0,0,255 }, SDL_Point{ 20, 1080 });
	m_font->Write(m_renderer->GetRenderer(), "[SPACE] Next State", SDL_Color{ 0,0,255 }, SDL_Point{ 120, 1080 });
	m_font->Write(m_renderer->GetRenderer(), "[F5] Save", SDL_Color{ 0,0,255 }, SDL_Point{ 320, 1080 });
	m_font->Write(m_renderer->GetRenderer(), "[F7] Load", SDL_Color{ 0,0,255 }, SDL_Point{ 420, 1080 });

	if (!m_hero_1->GetTag())
	{
		m_hero_1->SetTag(true);
		int num1 = m_hero_1->GetRand();
		int num2 = m_hero_2->GetRand();
		switch (num1)
		{
			case 1: // num1 rock
				if (num2 == 1) // both rock
				{
					m_hero_1->SetPlay("DRAW");
					m_hero_2->SetPlay("DRAW");
					break;
				}
				if (num2 == 2) //num1 rock, num2 paper num2 wins
				{
					m_hero_1->SetLosses(1); //adds loss, not set maybe change naming
					m_hero_2->SetWins(1); //adds wins as well
					m_hero_1->SetPlay("LOSS");
					m_hero_2->SetPlay("WIN");
					break;
				}
				if (num2 == 3) //num1 rock, num2 scissors, num2 looses
				{
					m_hero_2->SetLosses(1); //adds loss, not set maybe change naming
					m_hero_1->SetWins(1); //adds wins as well
					m_hero_2->SetPlay("LOSS");
					m_hero_1->SetPlay("WIN");
					break;
				}
				break;

			case 2: //num1 paper
				if (num2 == 1) //num1 paper, num2 rock num1 wins
				{
					m_hero_1->SetWins(1);
					m_hero_2->SetLosses(1);
					m_hero_1->SetPlay("WIN");
					m_hero_2->SetPlay("LOSS");
					break;
				}
				if (num2 == 2) //both paper
				{
					m_hero_1->SetPlay("DRAW");
					m_hero_2->SetPlay("DRAW");
					break;
				}
				if (num2 == 3) //num1 paper, num2 scissors num2 wins
				{
					m_hero_1->SetLosses(1);
					m_hero_2->SetWins(1);
					m_hero_1->SetPlay("LOSS");
					m_hero_2->SetPlay("WIN");
					break;
				}
				break;
		
			case 3:
				if (num2 == 1) //num1 scissors, num2 rock num2 wins
				{
					m_hero_1->SetLosses(1);
					m_hero_2->SetWins(1);
					m_hero_1->SetPlay("LOSS");
					m_hero_2->SetPlay("WIN");
					break;
				}
				if (num2 == 2) //num1 scissors, num2 paper, num1 wins
				{
					m_hero_1->SetWins(1);
					m_hero_2->SetLosses(1);
					m_hero_1->SetPlay("WIN");
					m_hero_2->SetPlay("LOSS");
					break;
				}
				if (num2 == 3) //both scissors
				{
					m_hero_1->SetPlay("DRAW");
					m_hero_2->SetPlay("DRAW");
					break;
				}
				break;
		}
	}
	m_font->Write(m_renderer->GetRenderer(), m_hero_2->GetPlay().c_str(), SDL_Color{ 255,0,0 }, SDL_Point{ (int)p_2.x, (int)p_2.y + 60 });
	m_font->Write(m_renderer->GetRenderer(), m_hero_1->GetPlay().c_str(), SDL_Color{ 255,0,0 }, SDL_Point{ (int)p_1.x, (int)p_1.y + 60 });
}