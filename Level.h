#ifndef LEVEL_H
#define LEVEL_H

#include "StandardIncludes.h"
#include "Resource.h"
#include "Unit.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
<<<<<<< Updated upstream
=======
#include "InputController.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "RenderTarget.h"
#include "SoundEffect.h"
#include "AudioController.h"


class SoundEffect;
>>>>>>> Stashed changes

class Level : public Resource
{
public:
	Level();
	virtual ~Level();


	//Methods
	void Serialize(std::ostream& _stream) override;
	void Deserialize(std::istream& _stream) override;
	void ToString() override;
	void AssignNonDefaultValues() override;
	void LevelOne();
	void LevelTwo(std::istream& _stream);
	void Update(Renderer* _renderer, Timing* _t, int& _levelNum);
	void ClearLevel();
	void AutoSave(std::ostream& _stream);
<<<<<<< Updated upstream
=======
	void Update(Renderer* _renderer, Timing* _t, SDL_Event _event, InputController* _input, RenderTarget* _rt, TTFont* _fArial20);
	void PollKeys(InputController* _input, SDL_Event _event);
>>>>>>> Stashed changes

	SDL_Color GetColor() { return m_mapColor; }

	void SetLevel(SDL_Color _color, float _gameTime) { //Unused
		m_mapColor = _color, m_enemySpd = _gameTime;
	}

	bool GetSaveState() { return m_saved; }
	float GetLevelTime() { return m_currentTime; }

	//Members
	static ObjectPool<Level>* Pool;

private:
	bool m_saved;
	float m_currentTime;
	int m_mapSizeX;
	int m_mapSizeY;
	SDL_Color m_mapColor;
<<<<<<< Updated upstream
	float m_gameTime;
	vector<SpriteSheet*> m_sprites;
	vector<SpriteSheet*> m_rocks;
	vector<Level*> m_levels;
	TTFont* m_font;
	
=======
	float m_enemySpd;
	vector<Unit*> m_players;
	vector<Unit*> m_enemies;
	vector<Level*> m_levels;
	SoundEffect* m_effect;
	int m_tagged;
>>>>>>> Stashed changes
};


#endif