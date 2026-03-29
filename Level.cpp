#include "Level.h"
#include "InputController.h"
#include "Keyboard.h"
#include "GameController.h"

bool Level::up = false;
bool Level::down = false;
bool Level::left = false;
bool Level::right = false;

ObjectPool<Level>* Level::Pool;

Level::Level()
{
	m_currentTime = 0.0f;
	m_mapSizeX = 0;
	m_mapSizeY = 0;
	m_gameTime = 0.0f;
	m_currentTime = 0.0f;
	m_saved = false;
	m_players.clear();
	m_enemies.clear();
	m_mapColor = {};
	m_font = new TTFont();
	m_font->Initialize(20);
	m_input = nullptr;
}

Level::~Level()
{
	m_players.clear();
	m_enemies.clear();
	m_font->ShutDown();
	delete m_font;
}

void Level::AssignNonDefaultValues()
{
	m_mapSizeX = 1920;
	m_mapSizeY = 1080;
	m_gameTime = 5.0f;
	Resource::AssignNonDefaultValues();
}

void Level::LevelOne()
{
	SystemParametersInfo(SPI_SETKEYBOARDDELAY, 1, 0, 0);
	m_mapColor = { 128,128,128, 255 };

	Unit* unit = Unit::Pool->GetResource();
	unit->AssignNonDefaultValues();
	unit->SetPos({0,0,0,1});
	unit->SetMoveSpeed(100);
	glm::mat4 temp = unit->Translate({ 100,100,0,1 }, { 100,100,0 });
	glm::vec4 vec = temp * unit->GetPos();
	unit->SetPos(vec);
	m_players.push_back(unit);
	for (int count = 0; count < 10; count++)
	{
		float ranNum = 30 + rand() % 120;
		Unit* unit = Unit::Pool->GetResource();
		unit->AssignNonDefaultValues();
		unit->SetPos({ ranNum,ranNum,0,0 });
		m_enemies.push_back(unit);
	}
}

void Level::AutoSave(std::ostream& _stream)
{
	m_saved = true;
	Serialize(_stream);
}

void Level::ClearLevel()
{
	if (m_players.size() != 0)
	{
		for (int count = 0; count < m_players.size(); count++)
		{
			m_players[count]->ReleaseResource();
			Unit::Pool->ReleaseResource(m_players[count]);
		}
	}
	if (m_enemies.size() != 0)
	{
		for (int count = 0; count < m_enemies.size(); count++)
		{
			m_enemies[count]->ReleaseResource();
			Unit::Pool->ReleaseResource(m_enemies[count]);
		}
	}
}

void Level::Serialize(std::ostream& _stream)
{
	_stream.write(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.write(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.write(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.write(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.write(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));

	int numberOfSprites = m_players.size();
	cout << "Players saved: " << numberOfSprites << endl;
	_stream.write(reinterpret_cast<char*>(&numberOfSprites), sizeof(int));
	for (int count = 0; count < numberOfSprites; count++)
	{
		SerializePointer(_stream, m_players[count]);
	}

	int numberOfEnemy = m_enemies.size();
	cout << "Enemies saved: " << numberOfEnemy << endl;
	_stream.write(reinterpret_cast<char*>(&numberOfEnemy), sizeof(int));
	if (numberOfEnemy > 0)
	{
		for (int count = 0; count < numberOfEnemy; count++)
		{
			SerializePointer(_stream, m_enemies[count]);
		}
	}
	_stream.write(reinterpret_cast<char*>(&m_currentTime), sizeof(m_currentTime));
	
	Resource::Serialize(_stream);
}

void Level::Deserialize(std::istream& _stream)
{
	_stream.read(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.read(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.read(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.read(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.read(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));

	int numberOfSprites;
	_stream.read(reinterpret_cast<char*>(&numberOfSprites), sizeof(int));
	cout << "Warriors loaded: " << numberOfSprites << endl;
	for (int count = 0; count < numberOfSprites; count++)
	{
		Unit* unit;
		DeserializePointer(_stream, unit);
		m_players.push_back(unit);
	}

	int numberOfRocks;
	_stream.read(reinterpret_cast<char*>(&numberOfRocks), sizeof(int));
	cout << "Enemies loaded: " << numberOfRocks << endl;
	if (numberOfRocks > 0)
	{
		for (int count = 0; count < numberOfRocks; count++)
		{
			Unit* unit;
			DeserializePointer(_stream, unit);
			m_enemies.push_back(unit);
		}
	}
	_stream.read(reinterpret_cast<char*>(&m_currentTime), sizeof(m_currentTime));

	Resource::Deserialize(_stream);

}

void Level::ToString()
{
	cout << "LEVEL" << endl;
	cout << "MapSizeX: " << m_mapSizeX << endl;
	cout << "MapSizeY: " << m_mapSizeY << endl;
	cout << "Game Time: " << m_gameTime << endl;
	for (int count = 0; count < m_players.size(); count++)
	{
		m_players[count]->ToString();
	}
	Resource::ToString();
}

void Level::Update(Renderer* _renderer, Timing* _t, SDL_Event _event, InputController* _input)
{
	_t->Tick();
	_renderer->SetDrawColor(m_mapColor);
	m_currentTime += _t->GetDeltaTime();
	//LEVEL
	//Player updates
	for (int count = 0; count < m_players.size(); count++)
	{
		Unit* player = m_players[count];
		SpriteSheet* sprite = player->GetSprite();
		glm::vec4 pos = player->GetPos();
		if (!up && !down && !left && !right)
		{
			_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, 0);
		}
		else
		{
			_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, 0);
		}
	}

	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_LEFT])
	{
		left = true;
	}
	else
	{
		left = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_RIGHT])
	{
		right = true;
	}
	else
	{
		right = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_UP])
	{
		up = true;
	}
	else
	{
		up = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_DOWN])
	{
		down = true;
	}
	else
	{
		down = false;
	}

	if (up)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { 0,-player->GetMoveSpeed() * _t->GetDeltaTime(),0 });
			glm::vec4 newPos = translation * pos;

			player->SetPos(newPos);
			
		}
	}
	if (down)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { 0,player->GetMoveSpeed() * _t->GetDeltaTime(),0});
			glm::vec4 newPos = translation * pos;

			player->SetPos(newPos);

		}
	}
	if (left)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { -player->GetMoveSpeed() * _t->GetDeltaTime(),0,0 });

			glm::vec4 newPos = translation * pos;
			player->SetPos(newPos);


		}
	}
	if (right)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { player->GetMoveSpeed() * _t->GetDeltaTime(),0,0});
			cout << player->GetMoveSpeed() << endl;
			glm::vec4 newPos = (translation * pos);

			player->SetPos(newPos);

		}
	}
		//~Player updates

		//Enemy updates

		//~LEVEL
}

void Level::Move(SDL_Event _event, InputController* _input)
{/*
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_LEFT])
	{
		left = true;
	}
	else
	{
		left = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_RIGHT])
	{
		right = true;
	}
	else
	{
		right = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_UP])
	{
		up = true;
	}
	else
	{
		up = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_DOWN])
	{
		down = true;
	}
	else
	{
		down = false;
	}

	if (up)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { -1.0f,0,0 });
			glm::vec4 newPos = translation * pos;

			player->SetPos(newPos);
		}
	}
	if (down)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { -1.0f,0,0 });
			glm::vec4 newPos = translation * pos;

			player->SetPos(newPos);
		}
	}
	if (left)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { -1.0f,0,0 });
			glm::vec4 newPos = translation * pos;

			player->SetPos(newPos);

		}
	}
	if (right)
	{
		for (int count = 0; count < m_players.size(); count++) //clean later this is gross 
		{
			Unit* player = m_players[count];
			SpriteSheet* sprite = player->GetSprite();
			glm::vec4 pos = player->GetPos();

			glm::mat4 translation = player->Translate(pos, { 1.0f,0,0 });
			glm::vec4 newPos = (translation * pos);

			player->SetPos(newPos);

		}
	}
	
	*/
}

