#include "Hero.h"
#include "SpriteSheet.h"
#include "Renderer.h"
#include "PhysicsController.h"


ObjectPool<Hero>* Hero::Pool = nullptr;

Hero::Hero()
{
}

void Hero::Initialize(glm::vec2 _position)
{
	m_state = HeroState::GetIdleState();	
	m_wins = 0;
	m_effect = AudioController::Instance().LoadEffect("../Assets/Audio/Effects/Whoosh.wav");
	m_gun = AudioController::Instance().LoadEffect("../Assets/Audio/Effects/DistantGunshot.mp3");
	m_tag = false;
	m_losses = 0;
	m_srcRect = { };
	m_rigidBody = PhysicsController::Instance().AddRigidBody(glm::vec2{ _position.x, _position.y }, glm::vec2{0,0}, 0);
	m_position = { 0,0 };
	m_animations = SpriteSheet::Pool->GetResource();
	m_animations->Load("../Assets/Textures/RockPaperScissors.tga");
	m_animations->SetSize(4, 4, 280, 170);
	m_animations->AddAnimation(ANIM_IDLE, 0, 0, 1.0f);
	m_animations->AddAnimation(ANIM_ROLL, 0, 3, 4.0f);
	m_animations->AddAnimation(ANIM_PAPER, 4, 3, 4.0f);
	m_animations->AddAnimation(ANIM_SCISSORS, 8, 3, 4.0f);
	m_animations->AddAnimation(ANIM_ROCK, 12, 3, 4.0f);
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
	SDL_FRect destRect = SDL_FRect{ p.x, p.y, 280, 170};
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

void Hero::Serialize(std::ostream& _stream)
{
	m_position = m_rigidBody->GetPosition();
	_stream.write(reinterpret_cast<char*>(&m_state), sizeof(m_state));
	_stream.write(reinterpret_cast<char*>(&m_position), sizeof(m_position));
	_stream.write(reinterpret_cast<char*>(&m_rigidBody), sizeof(m_rigidBody));
	_stream.write(reinterpret_cast<char*>(&m_srcRect), sizeof(m_srcRect));
	_stream.write(reinterpret_cast<char*>(&m_wins), sizeof(m_wins));

	_stream.write(reinterpret_cast<char*>(&m_losses), sizeof(m_losses));
	_stream.write(reinterpret_cast<char*>(&m_play), sizeof(m_play));
	_stream.write(reinterpret_cast<char*>(&m_tag), sizeof(m_tag));


	SerializePointer(_stream, m_effect);
	SerializePointer(_stream, m_gun);
	SerializePointer(_stream, m_animations);

}

void Hero::Deserialize(std::istream& _stream)
{

	_stream.read(reinterpret_cast<char*>(&m_state), sizeof(m_state));
	_stream.read(reinterpret_cast<char*>(&m_position), sizeof(m_position));
	_stream.read(reinterpret_cast<char*>(&m_rigidBody), sizeof(m_rigidBody));
	_stream.read(reinterpret_cast<char*>(&m_srcRect), sizeof(m_srcRect));
	_stream.read(reinterpret_cast<char*>(&m_wins), sizeof(m_wins));

	_stream.read(reinterpret_cast<char*>(&m_losses), sizeof(m_losses));
	_stream.read(reinterpret_cast<char*>(&m_play), sizeof(m_play));
	_stream.read(reinterpret_cast<char*>(&m_tag), sizeof(m_tag));

	m_rigidBody->SetPosition(m_position);
	SetWins(m_wins);
	SetLosses(m_losses);
	SetPlay(m_play);
	SetState(m_state);
	DeserializePointer(_stream, m_effect);
	DeserializePointer(_stream, m_gun);
	DeserializePointer(_stream, m_animations);

}

void Hero::ReleaseResource()
{
	m_animations->ReleaseAnimations();
	SpriteSheet::Pool->ReleaseResource(m_animations);
}