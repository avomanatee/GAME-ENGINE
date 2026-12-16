#include "HeroState.h"
#include "InputController.h"
#include "Keyboard.h"
#include "SpriteSheet.h"
#include "Hero.h"
#include "AudioController.h"
#include "SoundEffect.h"
#include <random>
IdleState HeroState::m_idle;
RollState HeroState::m_roll;
PaperState HeroState::m_paper;
RockState HeroState::m_rock;
ScissorState HeroState::m_scissors;

void IdleState::HandleInput(Hero* _hero, SDL_Event _event) 
{
	
	if (InputController::Instance().KB()->KeyUp(_event, SDLK_SPACE))
	{
		_hero->SetState(HeroState::GetRollState());
		_hero->SetPlay("Rolling..");
		std::random_device rd; //cool way to generate ran num within range
		std::mt19937 gen(rd());
		std::uniform_int_distribution<> distr(1, 3);
		_hero->SetRand(distr(gen)); 
		cout << _hero->GetRand() << endl;
		AudioController::Instance().Play(_hero->GetEffect());
	}
}

void IdleState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_IDLE, _deltaTime, _hero->GetSrcRect());
	_hero->SetPlay("Waiting to play.");
}

void RollState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_SPACE))
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_ROLL);
		_hero->SetTag(false);

		switch (_hero->GetRand())
		{
		case 1:
			_hero->SetState(HeroState::GetRockState());
			break;
		case 2:
			_hero->SetState(HeroState::GetPaperState());
			break;
		case 3:
			_hero->SetState(HeroState::GetScissorState());
			break;

		default:
			break;
		}
		AudioController::Instance().Play(_hero->GetGun());
	}
}

void RollState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_ROLL, _deltaTime, _hero->GetSrcRect());
}

void RockState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_SPACE))
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_ROCK);
		_hero->SetState(HeroState::GetIdleState());
	}
}

void RockState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_ROCK, _deltaTime, _hero->GetSrcRect());
}

void PaperState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_SPACE))
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_PAPER);
		_hero->SetState(HeroState::GetIdleState());
	}
}

void PaperState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_PAPER, _deltaTime, _hero->GetSrcRect());
}

void ScissorState::HandleInput(Hero* _hero, SDL_Event _event)
{

	if (InputController::Instance().KB()->KeyUp(_event, SDLK_SPACE))
	{
		_hero->GetAnimations()->ResetCurrentClip(ANIM_SCISSORS);
		_hero->SetState(HeroState::GetIdleState());
	}
}

void ScissorState::Update(Hero* _hero, float _deltaTime)
{
	_hero->GetAnimations()->Update(ANIM_SCISSORS, _deltaTime, _hero->GetSrcRect());
}