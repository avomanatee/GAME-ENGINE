#include "Level.h"



ObjectPool<Level>* Level::Pool;

Level::Level()
{
	m_currentTime = 0.0f;
	m_mapSizeX = 0;
	m_mapSizeY = 0;
	m_gameTime = 0.0f;
	m_currentTime = 0.0f;
	m_saved = false;
	m_sprites.clear();
	m_rocks.clear();
	m_mapColor = {};
	m_font = new TTFont();
	m_font->Initialize(20);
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
	m_mapSizeX = 1920;
	m_mapSizeY = 1080;
	m_gameTime = 5.0f;
	Resource::AssignNonDefaultValues();
}

void Level::LevelOne()
{
	m_mapColor = { 128,128,128, 255 };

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
}

void Level::Serialize(std::ostream& _stream)
{
	_stream.write(reinterpret_cast<char*>(&m_mapSizeX), sizeof(m_mapSizeX));
	_stream.write(reinterpret_cast<char*>(&m_mapSizeY), sizeof(m_mapSizeY));
	_stream.write(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.write(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.write(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));

	int numberOfSprites = m_sprites.size();
	cout << "Warriors saved: " << numberOfSprites << endl;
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
	_stream.read(reinterpret_cast<char*>(&m_gameTime), sizeof(m_gameTime));
	_stream.read(reinterpret_cast<char*>(&m_mapColor), sizeof(m_mapColor));
	_stream.read(reinterpret_cast<char*>(&m_saved), sizeof(m_saved));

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
	cout << "Game Time: " << m_gameTime << endl;
	for (int count = 0; count < m_sprites.size(); count++)
	{
		m_sprites[count]->ToString();
	}
	Resource::ToString();
}

void Level::Update(Renderer* _renderer, Timing* _t, int& _levelNum)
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

	//~WRITING
}
