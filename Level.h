#ifndef LEVEL_H
#define LEVEL_H

#include "StandardIncludes.h"
#include "Resource.h"
#include "Unit.h"

class AudioController;
class SoundEffect;
class TTFont;
class Timing;
class Keyboard;
class InputController;
class Renderer;
class Hero;
class MainMenu;
class GameController;
class Song;

class Level : public Resource
{
public:
	Level();
	virtual ~Level();

	//Accessors
	void SetNickNames(string _name1, string _name2) { m_nickName_1 = _name1, m_nickName_2 = _name2; }
	//Methods
	void Serialize(std::ostream& _stream) override;
	void Deserialize(std::istream& _stream) override;
	void ToString() override;
	void AssignNonDefaultValues() override;
	void Initialize(Renderer* _renderer, Timing* _timing, TTFont* _font, InputController* _input);
	void PollKeys(InputController* _input, SDL_Event _event);
	void ClearLevel();
	void AutoSave(std::ostream& _stream);
	void HandleInput(SDL_Event _event, GameController* _gt);
	void Update();
	bool GetSaveState() { return m_saved; }
	float GetLevelTime() { return m_currentTime; }

	//Members
	static ObjectPool<Level>* Pool;

protected:
	int m_saved;
	int m_loaded;
	float m_currentTime;
	int m_mapSizeX;
	int m_mapSizeY;
	float m_gameTime;

	TTFont* m_font;
	vector<Hero*> m_players;
	vector<Unit*> m_enemies;
	vector<Level*> m_levels;
	SoundEffect* m_effect;
	Song* m_song;
	InputController* m_input;
	Timing* m_timing;
	Hero* m_hero_1;
	Hero* m_hero_2;
	string m_nickName_1;
	string m_nickName_2;
	Renderer* m_renderer;

};

#endif