#ifndef SPRITESHEET_H
#define SPRITESHEET_H


#include "Texture.h"
#include "SpriteAnim.h"

enum AnimationNames
{
	ANIM_IDLE = 0,
	ANIM_ROCK,
	ANIM_PAPER,
	ANIM_SCISSORS,
	ANIM_ROLL
};

class SpriteSheet : public Texture
{
public:
	//Constructors / Destructors
	SpriteSheet();
	virtual ~SpriteSheet();

	//Methods
	virtual void Serialize(std::ostream& _stream);
	virtual void Deserialize(std::istream& _stream);
	virtual void ToString();

	void SetSize(byte _rows, byte _columns, unsigned int _clipSizeX, unsigned int _clipSizeY);
	void AddAnimation(AnimationNames _name, short _clipStart, short _clipCount, float _clipSpeed);
	SDL_FRect Update(AnimationNames _name, float _deltaTime);
	void Update(AnimationNames _name, float _deltaTime, SDL_FRect* _rect);
	int GetCurrentClip(AnimationNames _name);
	void ResetCurrentClip(AnimationNames _name);
	void ReleaseAnimations();

	//New Accessors

	
	float GetX() { return m_xPos; }
	void SetX(float _x) { m_xPos = _x; }
	float GetY() { return m_yPos; }
	void SetY(float _y) { m_yPos = _y; }
	
	void SetTouching(bool _touching) { m_touching = _touching; }
	bool GetTouching() { return m_touching; }
	
	int GetEndClip(AnimationNames _name);

	//Members
	static ObjectPool<SpriteSheet>* Pool;


private:
	byte m_rows;
	byte m_columns;
	unsigned int m_clipSizeX;
	unsigned int m_clipSizeY;
	map<AnimationNames, SpriteAnim*> m_animations;

	float m_xPos;
	float m_yPos;
	bool m_touching;

};


#endif // !SPRITESHEET_H
