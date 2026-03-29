#include "Level.h"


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
}

Level::~Level()
{
	m_players.clear();
	m_enemies.clear();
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
	m_mapColor = { 128,128,128, 255 };

	Unit* unit = Unit::Pool->GetResource();
	unit->AssignNonDefaultValues();
	unit->SetPos({0,0,0,1});
	unit->SetMoveSpeed(100);
	glm::mat4 temp = unit->Translate({ 100,100,0 });
	glm::vec4 vec = temp * unit->GetPos();
	unit->SetPos(vec);
	m_players.push_back(unit);
	for (int count = 0; count < 10; count++)
	{
		float ranNum = 50 + rand() % 150;
		Unit* unit = Unit::Pool->GetResource();
		unit->AssignNonDefaultValues();
		unit->SetPos({ranNum, ranNum,0,0 });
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

void Level::Update(Renderer* _renderer, Timing* _t, SDL_Event _event, InputController* _input, RenderTarget* _rt)
{
	_t->Tick();
	_renderer->SetDrawColor(m_mapColor);
	m_currentTime += _t->GetDeltaTime();
	//LEVEL
	//Player updates
	Unit* player = m_players.back();
	SpriteSheet* sprite = player->GetSprite();
	SDL_Texture* texture = _renderer->GetSDLTexture(sprite); //get sdl texture to change colour
	glm::vec4 pos = player->GetPos();

	for (int count = 0; count < m_players.size(); count++)
	{
		SDL_SetTextureColorMod(texture, 0, 0, 255);
		if (!up && !down && !left && !right)
		{
			if (player->GetLook().x > 0)
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, player->GetAngle(), SDL_FLIP_VERTICAL);
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, player->GetAngle(), SDL_FLIP_HORIZONTAL_AND_VERTICAL);
			}
		}
		else
		{
			if (player->GetLook().x > 0)
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, player->GetAngle(), SDL_FLIP_VERTICAL);
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, player->GetAngle(), SDL_FLIP_HORIZONTAL_AND_VERTICAL);
			}


		}
	}

	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_LEFT])
	{
		left = true;
		player->SetLook({ -1,0,0 });
	}
	else
	{
		left = false;
	}
	if (_input->KB()->GetKeyStates()[SDL_SCANCODE_RIGHT])
	{
		right = true;
		player->SetLook({ 1,0,0 });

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
		glm::vec4 pos = player->GetPos(); //get position every time so it has the most up to date posiition
		glm::mat4 translation = player->Translate({ 0,-player->GetMoveSpeed() * _t->GetDeltaTime(),0 });
		glm::vec4 newPos = translation * pos;

		player->SetPos(newPos);

	}
	if (down)
	{
		glm::vec4 pos = player->GetPos();
		glm::mat4 translation = player->Translate({ 0,player->GetMoveSpeed() * _t->GetDeltaTime(),0 });
		glm::vec4 newPos = translation * pos;

		player->SetPos(newPos);
	}
	if (left)
	{
		glm::vec4 pos = player->GetPos();
		glm::mat4 translation = player->Translate({ -player->GetMoveSpeed() * _t->GetDeltaTime(),0,0 });

		glm::vec4 newPos = translation * pos;
		player->SetPos(newPos);
	}
	if (right)
	{
		glm::vec4 pos = player->GetPos();
		glm::mat4 translation = player->Translate({ player->GetMoveSpeed() * _t->GetDeltaTime(),0,0 });
		glm::vec4 newPos = (translation * pos);
		player->SetPos(newPos);

	}
		//~Player updates

		//Enemy updates
		//~LEVEL
	for (int count = 0; count < 1; count++)
	{
		Unit* enemy = m_enemies[count];
		SpriteSheet* sprite = enemy->GetSprite();
		SDL_Texture* texture = _renderer->GetSDLTexture(sprite);
		glm::vec4 pos = enemy->GetPos();

		SDL_SetTextureColorMod(texture, 0, 255, 0);

		_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69, 44 }, enemy->GetAngle(), SDL_FLIP_VERTICAL);

		glm::vec3 _player = { player->GetPos().x, player->GetPos().y, 0};
		glm::vec3 dir = _player - glm::vec3{enemy->GetPos().x, enemy->GetPos().y, 0};
		glm::vec3 down = enemy->GetDown() - pos;

		glm::vec3 vec1 = glm::normalize(dir);
		glm::vec3 vec2 = glm::normalize(down);

		float dot = glm::dot(vec1, vec2);
		double rad = glm::atan(dot);
		double deg = glm::degrees(rad);
		cout << dot << endl;

		if (dot > 0) // acute angle
		{
			enemy->SetAngle(deg);
		}
		if (dot == 0)
		{
			enemy->SetAngle(0);
		}
		if (dot < 0)
		{
			enemy->SetAngle(deg);
		}

		_renderer->SetDrawColor(SDL_Color{ 0,255,0 });
		_renderer->RenderLine(SDL_FRect{ pos.x, pos.y, dir.x, dir.y });

			//double deg = glm::degrees(glm::acos(dot));
			//cout << deg << endl;
			//enemy->SetAngle(deg);

	}
}


