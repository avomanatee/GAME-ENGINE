#include "Unit.h"


ObjectPool<Unit>* Unit::Pool = nullptr;

Unit::Unit()
{
	m_sprite = nullptr;
<<<<<<< Updated upstream
=======
	m_position = { 0, 0, 0, 1 };
	m_angle = 0;
	m_moveSpeed = 0;
	m_lookDir = { 0, 0, 0 };
	m_down = { 0, 0, 0, 1 };
	m_touching = false;
	m_right = { 0, 0, 0, 1 };
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
=======
	m_sprite->AddAnimation(ANIM_IDLE, 0, 6, 8.0f);
	m_dead = false;
>>>>>>> Stashed changes
	Resource::AssignNonDefaultValues();
}

void Unit::Serialize(std::ostream& _stream)
{
	SerializePointer(_stream, m_sprite);
	_stream.write(reinterpret_cast<char*>(&m_angle), sizeof(m_angle));
	_stream.write(reinterpret_cast<char*>(&m_moveSpeed), sizeof(m_moveSpeed));
	_stream.write(reinterpret_cast<char*>(&m_position), sizeof(m_position));
	_stream.write(reinterpret_cast<char*>(&m_lookDir), sizeof(m_lookDir));
	_stream.write(reinterpret_cast<char*>(&m_down), sizeof(m_down));
	_stream.write(reinterpret_cast<char*>(&m_right), sizeof(m_right));
	_stream.write(reinterpret_cast<char*>(&m_touching), sizeof(m_touching));
	Resource::Serialize(_stream);
}

void Unit::Deserialize(std::istream& _stream)
{
	DeserializePointer(_stream, m_sprite);
	_stream.read(reinterpret_cast<char*>(&m_angle), sizeof(m_angle));
	_stream.read(reinterpret_cast<char*>(&m_moveSpeed), sizeof(m_moveSpeed));
	_stream.read(reinterpret_cast<char*>(&m_position), sizeof(m_position));
	_stream.read(reinterpret_cast<char*>(&m_lookDir), sizeof(m_lookDir));
	_stream.read(reinterpret_cast<char*>(&m_down), sizeof(m_down));
	_stream.read(reinterpret_cast<char*>(&m_right), sizeof(m_right));
	_stream.read(reinterpret_cast<char*>(&m_touching), sizeof(m_touching));
	Resource::Deserialize(_stream);
}

void Unit::ToString()
{
	cout << "UNIT" << endl;
	m_sprite->ToString();
	Resource::ToString();
}

<<<<<<< Updated upstream
=======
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
	SpriteSheet::Pool->ReleaseResource(m_sprite);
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
>>>>>>> Stashed changes
