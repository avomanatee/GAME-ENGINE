#include "Level.h"
#include "StandardIncludes.h" //be careful of stand includes tons of things to compile



ObjectPool<Level>* Level::Pool;

Level::Level()
{
	m_currentTime = 0.0f;
	m_mapSizeX = 0;
	m_mapSizeY = 0;
	m_enemySpd = 0.0f;
	m_currentTime = 0.0f;
	m_saved = false;
	m_sprites.clear();
	m_rocks.clear();
	m_mapColor = {};
<<<<<<< Updated upstream
	m_font = new TTFont();
	m_font->Initialize(20);
=======
	m_tagged = 0;
	m_effect = nullptr;
>>>>>>> Stashed changes
}

Level::~Level()
{
	m_sprites.clear();
	m_rocks.clear();
	m_font->ShutDown();
	delete m_font;
}

void Level::AssignNonDefaultValues()
{
	m_effect = AudioController::Instance().LoadEffect("../Assets/Audio/Effects/Whoosh.wav");
	m_mapSizeX = 1920;
	m_mapSizeY = 1080;
	m_enemySpd = 60;

	Resource::AssignNonDefaultValues();
}

void Level::LevelOne()
{
	m_mapColor = { 128,128,128, 255 };

<<<<<<< Updated upstream
	for (int count = 0; count < 10; count++)
	{
		SpriteSheet* sprite = SpriteSheet::Pool->GetResource();
		sprite->Load("../Assets/Textures/Warrior.tga");
		sprite->SetSize(17, 6, 69, 44);

		float ranNum = rand() % 20; //get random integer num between 0 and 20
		cout << ranNum << endl;
		float t = ranNum / 20; //calculate t for a lerp
		float animSpeed = 4.8 + (6.0 - 4.8) * t;

		sprite->AddAnimation(ANIM_DEATH, 26, 11, animSpeed); //death clip start = 26, clip count = 11
		sprite->AddAnimation(ANIM_RUN, 6, 8, animSpeed);
		sprite->SetMoveSpeedX((80 + ranNum));
		sprite->SetY((float)(-90 + (100 * (count + 1))));

		m_sprites.push_back(sprite);
=======
	Unit* unit = Unit::Pool->GetResource();
	unit->AssignNonDefaultValues();
	unit->SetPos({0,0,0,1});
	unit->SetMoveSpeed(100);
	glm::mat4 temp = unit->Translate({ 500,250,0 });
	glm::vec4 vec = temp * unit->GetPos();
	unit->SetPos(vec);
	m_players.push_back(unit);
	for (int count = 0; count < 10; count++)
	{
		float ranNum1 = (rand() % 300) - 150; //random num between 0 300 then subtract 150 for postive and negative range
		float ranNum2 = (rand() % 300) - 150;
		cout << "rand "<< ranNum1 << endl;
		Unit* enemy = Unit::Pool->GetResource();
		enemy->AssignNonDefaultValues();
		enemy->SetPos({0,0,0,1});
		enemy->SetMoveSpeed(60);
		
		glm::mat4 temp = enemy->Translate({ 500 + ranNum1,250 + ranNum2,0 }); //get player pos instead of hard coding
		glm::vec4 vec = temp * enemy->GetPos();
		enemy->SetPos(vec);
		m_enemies.push_back(enemy);
>>>>>>> Stashed changes
	}
}

void Level::LevelTwo(std::istream& _stream) //keep warriors, add falling rocks
{
	m_mapColor = { 0,128,0, 255 };
	m_saved = false;
	
	int numberOfSprites = 0;
	_stream.seekg(17, ios::beg); //seek past the first few written items in the binary file from the beginning. The 4 written items to skip are all size 4 + 1 size 1, 17 bytes total
	_stream.read(reinterpret_cast<char*>(&numberOfSprites), sizeof(numberOfSprites));
	cout << "Warriors loaded: " << numberOfSprites << endl;
	for (int count = 0; count < numberOfSprites; count++)
	{
		SpriteSheet* sprite;
		DeserializePointer(_stream, sprite);

		m_sprites.push_back(sprite);
	}

	for (int count = 0; count < 10; count++)
	{
		SpriteSheet* rock = SpriteSheet::Pool->GetResource();
		rock->Load("../Assets/Textures/Rock.tga");
		rock->SetSize(1, 4, 20, 20);

		float ranNum = rand() % 20; //same process as warriors
		cout << ranNum << endl;
		float t = ranNum / 20; //calculate t for a lerp
		float animSpeed = 4.8 + (6.0 - 4.8) * t;

		rock->AddAnimation(ANIM_IDLE, 0, 4, animSpeed);
		rock->SetMoveSpeedX((80 + ranNum)); //should have just made it SetMoveSpeed so that it is cleaner to read for X and Y positions
		cout << 80 + ranNum << endl;
		rock->SetX((float)(50 + (100 * count + 1)));

		m_rocks.push_back(rock);
	}
	

}

void Level::AutoSave(std::ostream& _stream)
{
	m_saved = true;
	Serialize(_stream);
}

void Level::ClearLevel()
{
	if (m_sprites.size() != 0)
	{
		for (int count = 0; count < m_sprites.size(); count++)
		{
			m_sprites[count]->ReleaseAnimations();
			SpriteSheet::Pool->ReleaseResource(m_sprites[count]);
		}
	}
	if (m_rocks.size() != 0)
	{
		for (int count = 0; count < m_rocks.size(); count++)
		{
			SpriteSheet::Pool->ReleaseResource(m_rocks[count]);
		}
	}
	m_players.clear();
	m_enemies.clear();
}

void Level::Serialize(std::ostream& _stream)
{
	_stream.write(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.write(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.write(reinterpret_cast<char*>(&m_enemySpd), sizeof(m_enemySpd));
	_stream.write(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.write(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));
<<<<<<< Updated upstream

	int numberOfSprites = m_sprites.size();
	cout << "Warriors saved: " << numberOfSprites << endl;
=======
	_stream.write(reinterpret_cast<char*>(&m_tagged), sizeof(m_tagged));
	int numberOfSprites = m_players.size();
	cout << "Players saved: " << numberOfSprites << endl;
>>>>>>> Stashed changes
	_stream.write(reinterpret_cast<char*>(&numberOfSprites), sizeof(int));
	for (int count = 0; count < numberOfSprites; count++)
	{
		SerializePointer(_stream, m_sprites[count]);
	}

	int numberOfRocks = m_rocks.size();
	cout << "Rocks saved: " << numberOfRocks << endl;
	_stream.write(reinterpret_cast<char*>(&numberOfRocks), sizeof(int));
	if (numberOfRocks > 0)
	{
		for (int count = 0; count < numberOfRocks; count++)
		{
			SerializePointer(_stream, m_rocks[count]);
		}
	}
	_stream.write(reinterpret_cast<char*>(&m_currentTime), sizeof(m_currentTime));
	
	Resource::Serialize(_stream);
}

void Level::Deserialize(std::istream& _stream)
{
	_stream.read(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.read(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.read(reinterpret_cast<char*>(&m_enemySpd), sizeof(m_enemySpd));
	_stream.read(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.read(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));
	_stream.read(reinterpret_cast<char*>(&m_tagged), sizeof(m_tagged));

	int numberOfSprites;
	_stream.read(reinterpret_cast<char*>(&numberOfSprites), sizeof(int));
	cout << "Warriors loaded: " << numberOfSprites << endl;
	for (int count = 0; count < numberOfSprites; count++)
	{
		SpriteSheet* sprite;
		DeserializePointer(_stream, sprite);
		m_sprites.push_back(sprite);
	}

	int numberOfRocks;
	_stream.read(reinterpret_cast<char*>(&numberOfRocks), sizeof(int));
	cout << "Rocks loaded: " << numberOfRocks << endl;
	if (numberOfRocks > 0)
	{
		for (int count = 0; count < numberOfRocks; count++)
		{
			SpriteSheet* rock;
			DeserializePointer(_stream, rock);
			m_rocks.push_back(rock);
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
<<<<<<< Updated upstream
	cout << "Game Time: " << m_gameTime << endl;
	for (int count = 0; count < m_sprites.size(); count++)
=======
	cout << "Game Time: " << m_enemySpd << endl;
	for (int count = 0; count < m_players.size(); count++)
>>>>>>> Stashed changes
	{
		m_sprites[count]->ToString();
	}
	Resource::ToString();
}

<<<<<<< Updated upstream
void Level::Update(Renderer* _renderer, Timing* _t, int& _levelNum)
=======
void Level::Update(Renderer* _renderer, Timing* _t, SDL_Event _event, InputController* _input, RenderTarget* _rt, TTFont* _fArial20)
>>>>>>> Stashed changes
{
	_t->Tick();
	_renderer->SetDrawColor(m_mapColor);
	m_currentTime += _t->GetDeltaTime();
	
	//LEVEL 1

	if (_levelNum == 0)
	{
		
		for (int count = 0; count < m_sprites.size(); count++)
		{
			SpriteSheet* sprite = m_sprites[count];
			float xPos = sprite->GetX();

			if (xPos > m_mapSizeX) //if sprite makes it past map border
			{
<<<<<<< Updated upstream
				for (int count = 0; count < m_sprites.size(); count++) //send all sprites back to start and save level
				{
					m_sprites[count]->SetX(0);
				}
				_levelNum = 1;
				
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ xPos, (float)(-90 + (100 * (count + 1))), 69 * 1.8, 44 * 1.8 });
				xPos += sprite->GetMoveSpeedX() * _t->GetDeltaTime();
				sprite->SetX(xPos);
=======
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, player->GetAngle(), SDL_FLIP_VERTICAL);
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, player->GetAngle(), SDL_FLIP_HORIZONTAL_AND_VERTICAL);
>>>>>>> Stashed changes
			}

		}
	}

	//~LEVEL 1

	//LEVEL 2

	if (_levelNum == 2)
	{
		for (int count = 0; count < m_sprites.size(); count++)
		{
			SpriteSheet* sprite = m_sprites[count];
			float xPos = sprite->GetX();
			float yPos = sprite->GetY();
			if (xPos > m_mapSizeX) //if sprite makes it past map border
			{
<<<<<<< Updated upstream
				_levelNum = 3; //increment levelNum to stop the loop
			}
			else if (sprite->GetTouching())
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_DEATH, _t->GetDeltaTime()), SDL_FRect{ xPos, yPos, 69 * 1.8, 44 * 1.8 });

				if (sprite->GetCurrentClip(ANIM_DEATH) >= (sprite->GetEndClip(ANIM_DEATH) - 1))
				{
					sprite->ReleaseAnimations();
					SpriteSheet::Pool->ReleaseResource(sprite);
					m_sprites.erase(find(m_sprites.begin(), m_sprites.end(), sprite));
				}
				else
				{
					xPos += sprite->GetMoveSpeedX() * _t->GetDeltaTime();
					sprite->SetX(xPos);
				}
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ xPos, yPos, 69 * 1.8, 44 * 1.8 });
				xPos += sprite->GetMoveSpeedX() * _t->GetDeltaTime();
				sprite->SetX(xPos);
=======
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, player->GetAngle(), SDL_FLIP_VERTICAL);
			}
			else
			{
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, player->GetAngle(), SDL_FLIP_HORIZONTAL_AND_VERTICAL);
>>>>>>> Stashed changes
			}
			for (int count = 0; count < m_rocks.size(); count++)
			{
				SpriteSheet* rock = m_rocks[count];
				SDL_FRect A = { sprite->GetX(), sprite->GetY(), 69, 44 }; //collision feels off, do not multiply with scale
				SDL_FRect B = { rock->GetX(), rock->GetY(), 20, 20 };

				if (SDL_HasRectIntersectionFloat(&B, &A) && !sprite->GetTouching())
				{
					cout << "Collision" << endl;
					sprite->SetTouching(true);
					
					rock->ReleaseAnimations();
					SpriteSheet::Pool->ReleaseResource(rock);
					m_rocks.erase(find(m_rocks.begin(), m_rocks.end(), rock));
				}
			}
		}
			for (int count = 0; count < m_rocks.size(); count++)
			{
				SpriteSheet* rock = m_rocks[count];
				float xPos = rock->GetX();
				float yPos = rock->GetY();

				_renderer->RenderTexture(rock, rock->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ xPos, yPos, 20, 20 });
				yPos += rock->GetMoveSpeedX() * _t->GetDeltaTime();
				rock->SetY(yPos);
			}
			if (m_sprites.empty()) { _levelNum = 3; }
	}

	//~LEVEL 2

	//WRITING INFORMATION

	std::string fps = "FPS: " + std::to_string(_t->GetFPS());
	m_font->Write(_renderer->GetRenderer(), fps.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 0, 0 });

	std::string ti = "Game Time: " + std::to_string((int)m_currentTime);
	m_font->Write(_renderer->GetRenderer(), ti.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 100, 0 });

	if (m_saved) { std::string saveState = "Saved: Yes"; m_font->Write(_renderer->GetRenderer(), saveState.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 250, 0 }); }
	else { std::string saveState = "Saved: No"; m_font->Write(_renderer->GetRenderer(), saveState.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 250, 0 }); }

<<<<<<< Updated upstream
	//~WRITING
}
=======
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
	for (int count = 0; count < m_enemies.size(); count++)
	{
		SDL_SetTextureColorMod(texture, 0, 255, 0);
		Unit* enemy = m_enemies[count];
		SpriteSheet* sprite = enemy->GetSprite();
		SDL_Texture* texture = _renderer->GetSDLTexture(sprite);
		glm::vec4 pos = enemy->GetPos();

		glm::vec3 _player = { player->GetPos().x, player->GetPos().y, 0 };

		if (!enemy->GetTouching())
		{
		glm::vec3 dir = _player - glm::vec3{ enemy->GetPos().x, enemy->GetPos().y, 0 };
		glm::vec3 down = enemy->GetDown() - pos;

		glm::vec3 vec1 = glm::normalize(dir);
		glm::vec3 vec2 = glm::normalize(down);

		glm::vec3 dir2 = _player - glm::vec3{ enemy->GetPos().x, enemy->GetPos().y, 0 };
		glm::vec3 right = enemy->GetRight() - pos;

		glm::vec3 vec3 = glm::normalize(dir2);
		glm::vec3 vec4 = glm::normalize(right);

		double dot1 = glm::dot(vec1, vec2); //first dot prod for the local DOWN vector of the enemy 
		double dot2 = glm::dot(vec3, vec4); //second dot prod for the local RIGHT vector of the enemy this one lets us know when it is to the left or right of us, allowing us to make cases for the angle we give

		double rad = glm::acos(dot1);
		double deg = glm::degrees(rad);
		


			//cout << dot << endl;
			//cout << dot2 << endl;
			if (dot1 > 0) // acute angle
			{
				if (dot2 < 0)
				{
					enemy->SetAngle(deg);
					enemy->Rotate(enemy->GetDown(), deg, { 0,0,1 });
				}
				if (dot2 > 0)
				{
					enemy->SetAngle(360 - deg);
				}
			}
			if (dot1 == 0)
			{
				enemy->SetAngle(0);
			}
			if (dot1 < 0) //obtuse angle
			{
				if (dot2 > 0)
				{
					enemy->SetAngle(360 - deg);

				}
				if (dot2 == 0)
				{
					enemy->SetAngle(deg);
				}
				if (dot2 < 0)
				{
					enemy->SetAngle(deg);
				}
			}
		}

		glm::vec4 dest = player->GetPos();
		float distance = glm::distance(dest, pos);
		//std::cout << distance << endl;
		if (distance < 140 && !enemy->GetTouching())
		{
			glm::vec3 dir = dest - pos;
			dir = glm::normalize(dir);
			//glm::mat4 _tr = enemy->Translate({ enemy->GetMoveSpeed() * _t->GetDeltaTime(),0,0 });
			float spd = enemy->GetMoveSpeed();
			glm::mat4 _tr = enemy->Translate(glm::vec3{ -dir.x * spd * _t->GetDeltaTime(), -dir.y * spd * _t->GetDeltaTime(), 0 });
			glm::vec4 newPosition = _tr * pos;
			enemy->SetPos(newPosition);
			//std::cout << glm::to_string(pos) << endl;
 
				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, enemy->GetAngle(), SDL_FLIP_VERTICAL);

		}
		if (distance > 160 && !enemy->GetTouching())
		{
			glm::vec3 dir = dest - pos;
			dir = glm::normalize(dir);
			//glm::mat4 _tr = enemy->Translate({ enemy->GetMoveSpeed() * _t->GetDeltaTime(),0,0 });
			float spd = enemy->GetMoveSpeed();
			glm::mat4 _tr = enemy->Translate(glm::vec3{ dir.x * spd * _t->GetDeltaTime(), dir.y * spd * _t->GetDeltaTime(), 0 });
			glm::vec4 newPosition = _tr * pos;
			enemy->SetPos(newPosition);
			//std::cout << glm::to_string(pos) << endl;

				_renderer->RenderTexture(sprite, sprite->Update(ANIM_RUN, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, enemy->GetAngle(), SDL_FLIP_VERTICAL);

		}
		if (distance >= 140 && distance <= 160 && !enemy->GetTouching())
		{
			_renderer->RenderTexture(sprite, sprite->Update(ANIM_IDLE, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, enemy->GetAngle(), SDL_FLIP_VERTICAL);
		}
			//double deg = glm::degrees(glm::acos(dot));
			//cout << deg << endl;
			//enemy->SetAngle(deg);
		if (distance <= 30)
		{
			enemy->SetTouching(true);
		}
		if (enemy->GetTouching())
		{
			SDL_SetTextureColorMod(texture, 255, 0, 0);

			if (!enemy->GetDead())
			{
				AudioController::Instance().Play(m_effect);
				enemy->SetDead(true);
			}


				_renderer->RenderTexture(sprite, sprite->Update(ANIM_DEATH, _t->GetDeltaTime()), SDL_FRect{ pos.x, pos.y, 69 * 1.25, 44 * 1.25 }, enemy->GetAngle(), SDL_FLIP_VERTICAL);

			
			if (sprite->GetCurrentClip(ANIM_DEATH) >= (sprite->GetEndClip(ANIM_DEATH) - 1))
			{
				enemy->ReleaseResource();
				Unit::Pool->ReleaseResource(enemy);
				m_enemies.erase(std::find(m_enemies.begin(), m_enemies.end(), enemy));
				m_tagged += 1;
			}
		}

	}
	//~Enemy updates
		string instructions = "[D]ecrease speed [I]ncrease speed [S]ave [L]oad [ESC] Quit";
		_fArial20->Write(_renderer->GetRenderer(), instructions.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 10, 10 });
		string playerSpd = "Player Speed: " + std::to_string(player->GetMoveSpeed());
		_fArial20->Write(_renderer->GetRenderer(), playerSpd.c_str(), SDL_Color{ 0,0,255 }, SDL_Point{ 10, 30 });
		string enemySpd = "Enemy Speed: " + std::to_string(m_enemySpd); // quick way running out of time
		_fArial20->Write(_renderer->GetRenderer(), enemySpd.c_str(), SDL_Color{ 0,255,0 }, SDL_Point{ 10, 50 });
		string tagged = "Enemies tagged: " + std::to_string(m_tagged);
		_fArial20->Write(_renderer->GetRenderer(), tagged.c_str(), SDL_Color{ 0,255,0 }, SDL_Point{ 10, 70 });

		_t->CapFPS();

}

void Level::PollKeys(InputController* _input, SDL_Event _event)
{
	if (_input->KB()->KeyUp(_event, SDLK_D)) // decrease enemy speed
	{
		for (int count = 0; count < m_enemies.size(); count++)
		{
			Unit* enemy = m_enemies[count];
			float spd  = enemy->GetMoveSpeed();
			spd -= 10;
			m_enemySpd = spd;
			enemy->SetMoveSpeed(spd);
			if (spd < 0)
			{
				enemy->SetMoveSpeed(0);
				m_enemySpd = 0;
			}
		}
	}
	if (_input->KB()->KeyUp(_event, SDLK_I)) // increase enemy speed
	{
		for (int count = 0; count < m_enemies.size(); count++)
		{
			Unit* enemy = m_enemies[count];
			float spd = enemy->GetMoveSpeed();
			spd += 10;
			m_enemySpd = spd;
			enemy->SetMoveSpeed(spd);
			if (spd > 60)
			{
				enemy->SetMoveSpeed(60);
				m_enemySpd = 60;
			}
		}
	}
	if (_input->KB()->KeyUp(_event, SDLK_S)) // save
	{
		ofstream writeStream("level1.bin", ios::out | ios::binary);
		Serialize(writeStream);
		writeStream.close();
	}
	if (_input->KB()->KeyUp(_event, SDLK_L)) // load
	{
		ClearLevel();
		ifstream readStream("level1.bin", ios::in | ios::binary);
		Deserialize(readStream);
		readStream.close();
	}
}
>>>>>>> Stashed changes
