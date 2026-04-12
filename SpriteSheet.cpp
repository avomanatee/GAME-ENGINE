#include "SpriteSheet.h"

ObjectPool<SpriteSheet>* SpriteSheet::Pool;

SpriteSheet::SpriteSheet()
{
	m_rows = 0;
	m_columns = 0;
	m_clipSizeX = 0;
	m_clipSizeY = 0;
	m_xPos = 0;
	m_yPos = 0;
	m_moveSpeedX = 0;
	m_touching = false;
}

SpriteSheet::~SpriteSheet()
{
	m_animations.clear();
}

void SpriteSheet::AddAnimation(AnimationNames _name, short _clipStart, short _clipCount, float _clipSpeed)
{
	SpriteAnim* anim = SpriteAnim::Pool->GetResource();
	anim->Create(_clipStart, _clipCount, _clipSpeed);
	m_animations[_name] = anim;
}

void SpriteSheet::ReleaseAnimations()
{
	for (auto& a : m_animations)
	{
		SpriteAnim::Pool->ReleaseResource(a.second);
	}
}

void SpriteSheet::SetSize(byte _rows, byte _columns, byte _clipSizeX, byte _clipSizeY)
{
	m_rows = _rows;
	m_columns = _columns;
	m_clipSizeX = _clipSizeX;
	m_clipSizeY = _clipSizeY;
}

SDL_FRect SpriteSheet::Update(AnimationNames _name, float _deltaTime)
{
	SDL_FRect r = SDL_FRect();
	Update(_name, _deltaTime, &r);
	return r;
}

void SpriteSheet::Update(AnimationNames _name, float _deltaTime, SDL_FRect* _rect)
{
	short s = m_animations[_name]->GetClipCurrent();
	_rect->x = s % m_columns * m_clipSizeX;
	_rect->y = s / m_columns * m_clipSizeY;
	_rect->w = m_clipSizeX;
	_rect->h = m_clipSizeY;
	m_animations[_name]->Update(_deltaTime);
}

void SpriteSheet::ResetCurrentClip(AnimationNames _name)
{
	m_animations[_name]->Reset();
}

void SpriteSheet::Serialize(std::ostream& _stream)
{
	_stream.write(reinterpret_cast<char*>(&m_rows), sizeof(m_rows));
	_stream.write(reinterpret_cast<char*>(&m_columns), sizeof(m_columns));
	_stream.write(reinterpret_cast<char*>(&m_clipSizeX), sizeof(m_clipSizeX));
	_stream.write(reinterpret_cast<char*>(&m_clipSizeY), sizeof(m_clipSizeY));
	_stream.write(reinterpret_cast<char*>(&m_xPos), sizeof(m_xPos));
	_stream.write(reinterpret_cast<char*>(&m_moveSpeedX), sizeof(m_moveSpeedX));
	_stream.write(reinterpret_cast<char*>(&m_yPos), sizeof(m_yPos));
	_stream.write(reinterpret_cast<char*>(&m_touching), sizeof(m_touching));

	int count = m_animations.size();
	_stream.write(reinterpret_cast<char*>(&count), sizeof(count));
	for (auto& a : m_animations)
	{
		AnimationNames index = a.first;
		_stream.write(reinterpret_cast<char*>(&index), sizeof(index));
		a.second->Serialize(_stream);
	}
	Texture::Serialize(_stream);
}

void SpriteSheet::Deserialize(std::istream& _stream)
{
	_stream.read(reinterpret_cast<char*>(&m_rows), sizeof(m_rows));
	_stream.read(reinterpret_cast<char*>(&m_columns), sizeof(m_columns));
	_stream.read(reinterpret_cast<char*>(&m_clipSizeX), sizeof(m_clipSizeX));
	_stream.read(reinterpret_cast<char*>(&m_clipSizeY), sizeof(m_clipSizeY));
	_stream.read(reinterpret_cast<char*>(&m_xPos), sizeof(m_xPos));
	_stream.read(reinterpret_cast<char*>(&m_moveSpeedX), sizeof(m_moveSpeedX));
	_stream.read(reinterpret_cast<char*>(&m_yPos), sizeof(m_yPos));
	_stream.read(reinterpret_cast<char*>(&m_touching), sizeof(m_touching));

	int count;
	_stream.read(reinterpret_cast<char*>(&count), sizeof(count));

	for (int i = 0; i < count; ++i)
	{
		AnimationNames index;
		_stream.read(reinterpret_cast<char*>(&index), sizeof(index));
		SpriteAnim* anim = SpriteAnim::Pool->GetResource();
		anim->Deserialize(_stream);
		m_animations[index] = anim;
	}
	Texture::Deserialize(_stream);
}

void SpriteSheet::ToString()
{
	cout << "SPRITE SHEET: ";
	cout << "Rows: " << m_rows;
	cout << "Columns: " << m_columns;
	cout << "ClipSizeX: " << m_clipSizeX;
	cout << "ClipSizeY: " << m_clipSizeY << endl;

}

int SpriteSheet::GetCurrentClip(AnimationNames _name)
{
	if (m_animations.count(_name) == 0)
	{
		return 0;
	}
	else
	{
		return m_animations[_name]->GetClipCurrent();
	}
}

int SpriteSheet::GetEndClip(AnimationNames _name)
{
	if (m_animations.count(_name) == 0)
	{
		return 0;
	}
	else
	{
		return m_animations[_name]->GetClipEnd();
	}
}