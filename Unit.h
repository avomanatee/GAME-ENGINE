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

	static ObjectPool<Unit>* Pool;

private:
	SpriteSheet* m_sprite;

};

#endif // !UNIT_H
