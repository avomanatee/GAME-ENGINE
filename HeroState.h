#ifndef HERO_STATE
#define HERO_STATE

#include "StandardIncludes.h"
class Hero;
class IdleState;
class RollState;
class RockState;
class PaperState;
class ScissorState;

class HeroState
{
public:
	HeroState() { }
	virtual ~HeroState() { }

	//Accessors
	static IdleState* GetIdleState() { return &m_idle; }
	static RollState* GetRollState() { return &m_roll; }
	static RockState* GetRockState() { return &m_rock; }
	static PaperState* GetPaperState() { return &m_paper; }
	static ScissorState* GetScissorState() { return &m_scissors; }
	//Methods
	virtual void HandleInput(Hero* _hero, SDL_Event _event) = 0;
	virtual void Update(Hero* _hero, float _deltaTime) = 0;

private:
	//Members
	static IdleState m_idle;
	static RollState m_roll;
	static RockState m_rock;
	static PaperState m_paper;
	static ScissorState m_scissors;
};

class IdleState : public HeroState
{
public:
	IdleState() {}
	virtual ~IdleState() { }

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class RollState : public HeroState
{
public:
	RollState() {}
	virtual ~RollState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class RockState : public HeroState
{
public:
	RockState() {}
	virtual ~RockState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class PaperState : public HeroState
{
public:
	PaperState() {}
	virtual ~PaperState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};

class ScissorState : public HeroState
{
public:
	ScissorState() {}
	virtual ~ScissorState() {}

	//Methods
	void HandleInput(Hero* _hero, SDL_Event _event) override;
	void Update(Hero* _hero, float _deltaTime) override;
};
#endif // !HERO_STATE
