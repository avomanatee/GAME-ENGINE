#ifndef SPRITESHEET_H
#define SPRITESHEET_H


#include "Texture.h"
#include "SpriteAnim.h"

enum AnimationNames
{
	ANIM_IDLE = 0,
	ANIM_RUN,
	ANIM_TWO_COMBO_ATTACK,
	ANIM_DEATH,
	ANIM_HURT,
	ANIM_JUMP_UP_FALL,
	ANIM_EDGE_GRAB,
	ANIM_EDGE_IDLE,
	ANIM_WALL_SLIDE,
	ANIM_CROUCH,
	ANIM_DASH,
	ANIM_DASH_ATTACK,
	ANIM_SLIDE,
	ANIM_LADDER_GRAB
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

	void SetSize(byte _rows, byte _columns, byte _clipSizeX, byte _clipSizeY);
	void AddAnimation(AnimationNames _name, short _clipStart, short _clipCount, float _clipSpeed);
	SDL_FRect Update(AnimationNames _name, float _deltaTime);
	int GetCurrentClip(AnimationNames _name);
	void ReleaseAnimations();
	
	int GetEndClip(AnimationNames _name);

	//Members
	static ObjectPool<SpriteSheet>* Pool;

private:
	byte m_rows;
	byte m_columns;
	byte m_clipSizeX;
	byte m_clipSizeY;
	map<AnimationNames, SpriteAnim*> m_animations;

};


#endif // !SPRITESHEET_H
