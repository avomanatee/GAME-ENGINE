#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "Level.h"

class Renderer;

class MainMenu : public Level
{
public:
	MainMenu();
	virtual ~MainMenu();

	//Methods
	void Initialize(Renderer* _renderer, Timing* _timing, TTFont* _font, InputController* _input);
	void LoadLevel();
	void Update();
	
	void HandleInput(SDL_Event _event, GameController* _gt);

	//Members
	static ObjectPool<MainMenu>* Pool;
private:
	string m_nickName_1;
	string m_nickName_2;
	int m_nameNum;
	SpriteSheet* m_bg;
};


#endif // !MAIN_MENU_H
