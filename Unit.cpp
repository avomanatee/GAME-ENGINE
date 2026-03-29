#include "Unit.h"


ObjectPool<Unit>* Unit::Pool = nullptr;

Unit::Unit()
{
	m_sprite = nullptr;
	m_transformer = glm::mat4(1.0f);
	m_position = { 0, 0, 0, 1 };
	m_angle = 0;
	m_moveSpeed = 0;
	m_lookDir = { 0, 0, 0 };
	m_down = { 0, 0, 0, 1 };
}

Unit::~Unit()
{

}

void Unit::AssignNonDefaultValues()
{
	m_sprite = SpriteSheet::Pool->GetResource();
	m_sprite->Load("../Assets/Textures/Warrior.tga");
	m_sprite->SetSize(17, 6, 69, 44);
	m_sprite->AddAnimation(ANIM_DEATH, 26, 11, 6.0f);
	m_sprite->AddAnimation(ANIM_RUN, 6, 8, 8.0f);
	m_sprite->AddAnimation(ANIM_IDLE, 0, 6, 8.0f);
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

glm::mat4 Unit::Translate(glm::vec3 _translation)
{
	return glm::translate(glm::mat4(1.0f), _translation);
}

glm::mat4 Unit::Rotate(glm::vec3 _point, float _angle, glm::vec3 axis)
{
	glm::mat4 p1 = glm::translate(glm::mat4(1.0f), -(_point));
	glm::mat4 r = glm::rotate(glm::mat4(1.0f), _angle, axis);
	glm::mat4 p2 = glm::translate(glm::mat4(1.0f), _point);
	return p2 * r * p1;
}

glm::mat4 Unit::Scale(glm::vec3 _scale)
{
	glm::mat4 matrix = glm::mat4(1.0f);
	return glm::scale(matrix, _scale);
	
}

void Unit::ReleaseResource()
{
	m_sprite->ReleaseAnimations();
}

void Unit::SetPos(glm::vec4 _pos, float _deltaTime)
{
	float step = m_moveSpeed * _deltaTime;
	
	if (glm::distance(m_position, _pos)  >= step)
	{
		cout << "wo" << endl;
		m_position = _pos;
	}
	else 
	{
		m_position += step;
	}
}