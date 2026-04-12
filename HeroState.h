#ifndef HERO_STATE
#define HERO_STATE

#include "StandardIncludes.h"
class Hero;
class StandingState;
class DuckingState;
class JumpingState;
class DivingState;

class HeroState
{
public:
	HeroState() { }
	virtual ~HeroState() { }

	//Accessors
	static StandingState* GetStandingState() { return &m_standing; }
	static DuckingState* GetDuckingState() { return &m_ducking; }
	static JumpingState* GetJumpingState() { return &m_jumping; }
	static DivingState* GetDivingState() { return &m_diving; }

	//Methods
	virtual void HandleInput(Hero* _hero, SDL_Event _event) = 0;
	virtual void Update(Hero* _hero, float _deltaTime) = 0;

private:
	//Members
	static StandingState m_standing;
	static DuckingState m_ducking;
	static JumpingState m_jumping;
	static DivingState m_diving;
};

class StandingState : public HeroState
{
public:
	StandingState() {}
	virtual ~StandingState() { }

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class DuckingState : public HeroState
{
public:
	DuckingState() {}
	virtual ~DuckingState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class JumpingState : public HeroState
{
public:
	JumpingState() {}
	virtual ~JumpingState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class DivingState : public HeroState
{
public:
	DivingState() {}
	virtual ~DivingState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};
#endif // !HERO_STATE
