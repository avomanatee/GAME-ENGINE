#include "Unit.h"


ObjectPool<Unit>* Unit::Pool = nullptr;

Unit::Unit()
{
	m_sprite = nullptr;
}

Unit::~Unit()
{

}

void Unit::AssignNonDefaultValues()
{

	m_sprite = SpriteSheet::Pool->GetResource();
	m_sprite->Load("../Assets/Textures/Warrior.tga");
	m_sprite->SetSize(17, 6, 69, 44);
	m_sprite->AddAnimation(ANIM_DEATH, 26, 11, 6.0f); //Death clip start = 26, clip count = 11
	m_sprite->AddAnimation(ANIM_RUN, 6, 8, 8.0f);
	Resource::AssignNonDefaultValues();
}

void Unit::Serialize(std::ostream& _stream)
{
	SerializePointer(_stream, m_sprite);
	Resource::Serialize(_stream);
}

void Unit::Deserialize(std::istream& _stream)
{
	DeserializePointer(_stream, m_sprite);
	Resource::Deserialize(_stream);
}

void Unit::ToString()
{
	cout << "UNIT" << endl;
	m_sprite->ToString();
	Resource::ToString();
}

