#include "HeroState.h"
#include "InputController.h"
#include "Keyboard.h"
#include "SpriteSheet.h"
#include "Hero.h"

StandingState HeroState::m_standing;
DuckingState HeroState::m_ducking;
JumpingState HeroState::m_jumping;
DivingState HeroState::m_diving;

void StandingState::HandleInput(Hero* _hero, SDL_Event _event)
{
	
	if (InputController::Instance().KB()->KeyDown(_event, SDLK_B))
	{
		glm::vec2 v = glm::vec2(0, 100);
		_hero->GetRigidBody()->SetBuoyancy(v);
		v = { 0,600 };
		_hero->GetRigidBody()->SetBuoyancyDecay(v);
		_hero->SetState(HeroState::GetJumpingState());
	}
	else if (InputController::Instance().KB()->KeyDown(_event, SDLK_DOWN))
	{
		_hero->SetState(HeroState::GetDuckingState());
	}

}

void StandingState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_IDLE, _deltaTime, _hero->GetSrcRect());
}

void DuckingState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_DOWN))
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_CROUCH);
		_hero->SetState(HeroState::GetStandingState());
	}
}

void DuckingState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_CROUCH, _deltaTime, _hero->GetSrcRect());
}

void JumpingState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_DOWN))
	{
		_hero->GetRigidBody()->SetRandomForce(glm::vec2{ 0, -100 });
		_hero->GetAnimations()->ResetCurrentClip(ANIM_JUMP_UP_FALL);
		_hero->SetState(HeroState::GetDivingState());
	}
}

void JumpingState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_JUMP_UP_FALL, _deltaTime, _hero->GetSrcRect());
	if (_hero->GetAnimations()->GetCurrentClip(ANIM_JUMP_UP_FALL) >= 40)
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_JUMP_UP_FALL);
		_hero->SetState(HeroState::GetStandingState());
	}
}

void DivingState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_DOWN))
	{
		_hero->GetRigidBody()->SetRandomForce(glm::vec2{ 0, 0 });
		_hero->GetAnimations()->ResetCurrentClip(ANIM_JUMP_UP_FALL);
		_hero->SetState(HeroState::GetDivingState());
	}
}

void DivingState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_JUMP_UP_FALL, _deltaTime, _hero->GetSrcRect());
	if (_hero->GetAnimations()->GetCurrentClip(ANIM_JUMP_UP_FALL) >= 40)
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_JUMP_UP_FALL);
		_hero->SetState(HeroState::GetStandingState());
	}
}