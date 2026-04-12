#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "StandardIncludes.h"
<<<<<<< Updated upstream

=======
#include "SpriteSheet.h"
>>>>>>> Stashed changes

class TTFont;
class Renderer;	
class InputController;
class AudioController;
<<<<<<< Updated upstream
class SoundEffect;
class Song;
class WAVDraw;
=======
class Timing;
class RenderTarget;
class PhysicsController;
class Hero;

>>>>>>> Stashed changes

class GameController : public Singleton<GameController>
{
public:
	// Constructors/Destructors
	GameController();
	virtual ~GameController();

	//Methods
	void Initialize();
	void ShutDown();
	void RunGame();
	void HandleInput(SDL_Event _event);

	static int m_levelNum;

private:
	//Members
	SDL_Event m_sdlEvent;
	Renderer* m_renderer;
	TTFont* m_fArial20;
	bool m_quit;
	InputController* m_input;
	string m_inputText;
	string m_keyStates;
	string m_gpInfo;
	AudioController* m_audio;
	float m_zoomY;
<<<<<<< Updated upstream
=======
	Timing* m_t;
	RenderTarget* m_rt;
	PhysicsController* m_physics;
	SpriteSheet* m_fire;
	SpriteSheet* m_smoke;
	SpriteSheet* m_circle;
	Hero* m_hero;
>>>>>>> Stashed changes
};


#endif //GAME_CONTROLLER_H