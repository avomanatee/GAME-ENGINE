#ifndef UNIT_H
#define UNIT_H

#include "Resource.h"
#include "SpriteSheet.h"

class Unit : public Resource
{
public:
	Unit();
	virtual ~Unit();

	//methods
	void Serialize(std::ostream& _stream) override;
	void Deserialize(std::istream& _stream) override;
	void ToString() override;
	void AssignNonDefaultValues() override;
<<<<<<< Updated upstream
=======
	glm::mat4 Translate(glm::vec3 _translation);
	glm::mat4 Rotate(glm::vec3 _point, float _angle, glm::vec3 axis);
	glm::mat4 Scale(glm::vec3 _scale);
	void ReleaseResource();

	//Accessors
	void SetMoveSpeed(float _moveSpeed) { m_moveSpeed = _moveSpeed; }

	float GetMoveSpeed() { return m_moveSpeed; }

	double GetAngle() {return m_angle; }
	void SetAngle(double _angle) { m_angle = _angle; }

	glm::vec4 GetPos() { return m_position; }
	void SetPos(glm::vec4 _pos) { m_position = _pos; m_down = m_position + glm::vec4{ 0, 1, 0, 1 }; m_right = m_position + glm::vec4{ 1,0,0,1 }; }
	void SetPos(glm::vec4 _pos, float _deltaTime);
	
	glm::vec4 GetDown() { return m_down; }
	glm::vec4 GetRight() { return m_right; }

	glm::vec3 GetLook() { return m_lookDir; }
	void SetLook(glm::vec3 _look) { m_lookDir = _look; }

	void SetTouching(bool _touching) { m_touching = _touching; }
	bool GetTouching() { return m_touching; }
	bool GetDead() { return m_dead; }
	void SetDead(bool _d) { m_dead = _d; }
	SpriteSheet* GetSprite() { return m_sprite; }
>>>>>>> Stashed changes

	static ObjectPool<Unit>* Pool;

private:
	SpriteSheet* m_sprite;
<<<<<<< Updated upstream

=======
	float m_moveSpeed;//
	bool m_touching;
	double m_angle;//
	glm::vec4 m_position;//
	glm::vec3 m_lookDir;
	glm::vec4 m_down;
	glm::vec4 m_right;
	bool m_dead;
>>>>>>> Stashed changes
};

#endif // !UNIT_H
