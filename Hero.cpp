#include "Hero.h"
#include "SpriteSheet.h"
#include "Renderer.h"
#include "PhysicsController.h"

Hero::Hero()
{
	m_state = HeroState::GetStandingState();
	m_srcRect = { };
	m_rigidBody = PhysicsController::Instance().AddRigidBody(glm::vec2{ 100, 200 }, glm::vec2{0,0}, 40);
	m_animations = SpriteSheet::Pool->GetResource();
	m_animations->Load("../Assets/Textures/Warrior.tga");
	m_animations->SetSize(17, 6, 69, 44);
	m_animations->AddAnimation(ANIM_IDLE, 0, 6, 10);
	m_animations->AddAnimation(ANIM_JUMP_UP_FALL, 41, 6, 4);
	m_animations->AddAnimation(ANIM_CROUCH, 64, 4, 8);
	m_animations->SetBlendMode(SDL_BLENDMODE_BLEND);
}

Hero::~Hero()
{

}

void Hero::HandleInput(SDL_Event _event, float _deltaTime)
{
	m_state->HandleInput(this, _event);
}

void Hero::Update(float _deltaTime)
{
	m_state->Update(this, _deltaTime);
}

void Hero::Render(Renderer* _renderer)
{
	glm::vec2 p = m_rigidBody->GetPosition();
	SDL_FRect destRect = SDL_FRect{ p.x, p.y, p.x + 69, p.y + 20};
	_renderer->RenderTexture(m_animations, m_srcRect, destRect, 0, SDL_FLIP_VERTICAL);
}

//
//
// |  | I
// 
// |  | __
// 
//
//