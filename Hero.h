#ifndef HERO_H
#define HERO_H

#include "HeroState.h"
#include "RigidBody.h"

class SpriteSheet;

class Hero
{
public:
	Hero();
	virtual ~Hero();

	//Accessors
	HeroState* GetState() { return m_state; }
	void SetState(HeroState* _state) { m_state = _state; }
	SpriteSheet* GetAnimations() { return m_animations; }
	SDL_FRect* GetSrcRect() { return &m_srcRect; }
	RigidBody* GetRigidBody() { return m_rigidBody; }

	//Methods
	virtual void HandleInput(SDL_Event _event, float _deltaTime);
	virtual void Update(float _deltaTime);
	virtual void Render(Renderer* _renderer);
	


private:
	//Members
	HeroState* m_state;
	RigidBody* m_rigidBody;
	SpriteSheet* m_animations;
	SDL_FRect m_srcRect;
};


#endif // !HERO_H
