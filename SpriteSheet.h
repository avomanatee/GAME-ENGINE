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
	ANIM_LADDER_GRAB,
	ANIM_SMOKE_RISE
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
	void Update(AnimationNames _name, float _deltaTime, SDL_FRect* _rect);
	int GetCurrentClip(AnimationNames _name);
	void ResetCurrentClip(AnimationNames _name);
	void ReleaseAnimations();

	//New Accessors
	void SetMoveSpeedX(float _moveSpeedX) { m_moveSpeedX = _moveSpeedX; }
	int GetMoveSpeedX() { return m_moveSpeedX; }
	
	float GetX() { return m_xPos; }
	void SetX(float _x) { m_xPos = _x; }
	float GetY() { return m_yPos; }
	void SetY(float _y) { m_yPos = _y; }
	
	void SetTouching(bool _touching) { m_touching = _touching; }
	bool GetTouching() { return m_touching; }
	
	int GetEndClip(AnimationNames _name);

	//Members
	static ObjectPool<SpriteSheet>* Pool;

	byte m_rows;
	byte m_columns;
	byte m_clipSizeX;
	byte m_clipSizeY;
	map<AnimationNames, SpriteAnim*> m_animations;
<<<<<<< Updated upstream
	float m_moveSpeedX;
	float m_xPos;
	float m_yPos;
	bool m_touching;
=======
private:

>>>>>>> Stashed changes
};


#endif // !SPRITESHEET_H
