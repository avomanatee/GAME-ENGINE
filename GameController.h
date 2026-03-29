#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "StandardIncludes.h"
#include "Resource.h"
#include "Unit.h"
#include "Renderer.h"
#include "TTFont.h"
#include "Timing.h"
#include "RenderTarget.h"
class TTFont;
class Renderer;	
class InputController;
class AudioController;
class SoundEffect;
class Song;
class WAVDraw;
class Level;
class Timing;
class RenderTarget;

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
	SDL_Event GetEvent() { return m_sdlEvent; }
	static int m_inputDir;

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
	SoundEffect* m_effect;
	Song* m_song;
	WAVDraw* m_wavDraw;
	float m_zoomY;
	Timing* m_t;
	Level* m_level;
	RenderTarget* m_rt;
};


#endif //GAME_CONTROLLER_H