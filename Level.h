#ifndef LEVEL_H
#define LEVEL_H

#include "StandardIncludes.h"
#include "Resource.h"
#include "Unit.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
#include "InputController.h"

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
	void Update(Renderer* _renderer, Timing* _t);
	void ClearLevel();
	void AutoSave(std::ostream& _stream);
	void HandleInput();

	SDL_Color GetColor() { return m_mapColor; }

	void SetLevel(SDL_Color _color, float _gameTime) { //Unused
		m_mapColor = _color, m_gameTime = _gameTime;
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
	float m_gameTime;
	vector<Unit*> m_players;
	vector<Unit*> m_enemies;
	vector<Level*> m_levels;
	TTFont* m_font;
	InputController* m_input;
	
};


#endif