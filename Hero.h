#ifndef HERO_H
#define HERO_H

#include "HeroState.h"
#include "RigidBody.h"
#include "SoundEffect.h"
#include "AudioController.h"
#include "Resource.h"
class SpriteSheet;

class Hero : public Resource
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
	void SetPosition(glm::vec2 _pos) { m_position = _pos; }
	glm::vec2* GetPosition() { return &m_position; }
	void SetRand(int _r) { m_rand = _r; }
	int GetRand() { return m_rand; }
	SoundEffect* GetEffect() { return m_effect; }
	SoundEffect* GetGun() { return m_gun; }
	void SetWins(int _wins) { m_wins += _wins; }
	void SetLosses(int _loss) { m_losses += _loss; }
	int GetWins() { return m_wins; }
	int GetLosses() { return m_losses; }
	void SetPlay(string _play) { m_play = _play; }
	string GetPlay() { return m_play; }
	void SetTag(bool _tag) { m_tag = _tag; }
	bool GetTag() { return m_tag; }

	//Methods
	void ReleaseResource();
	void Initialize(glm::vec2 _position);
	virtual void HandleInput(SDL_Event _event, float _deltaTime);
	virtual void Update(float _deltaTime);
	virtual void Render(Renderer* _renderer);
	void Serialize(std::ostream& _stream) override;
	void Deserialize(std::istream& _stream) override;

	static ObjectPool<Hero>* Pool;
private:
	//Members
	HeroState* m_state;
	RigidBody* m_rigidBody;
	SpriteSheet* m_animations;
	SDL_FRect m_srcRect;
	glm::vec2 m_position;
	int m_rand;
	int m_wins;
	int m_losses;
	string m_play;
	bool m_tag;
	SoundEffect* m_effect;
	SoundEffect* m_gun;
};


#endif // !HERO_H
