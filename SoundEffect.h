#ifndef SOUNDEFFECT_H
#define SOUNDEFFECT_H

#include "Resource.h"

class Asset;

class SoundEffect : public Resource
{
public:
	SoundEffect();
	virtual ~SoundEffect();

	//Accessors
	Asset* GetData() { return m_effect; }

	//Methods
	void Serialize(std::ostream& _stream) override;
	void Deserialize(std::istream& _stream) override;
	void ToString();
	void Load(string _guid);

	//Members
	static ObjectPool<SoundEffect>* Pool;

private:
	Asset* m_effect;
};

#endif // !SOUNDEFFECT_H
