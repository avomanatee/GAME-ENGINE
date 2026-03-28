#ifndef GAMEPAD_H
#define GAMEPAD_H

#include "StandardIncludes.h"

struct GamepadInfo
{
	SDL_JoystickID ID = -1;
	SDL_Gamepad* Gamepad = nullptr;
	string Name;
	SDL_FPoint LeftStick = { };
	SDL_FPoint RightStick = { };

	SDL_GamepadButton ButtonDown(SDL_Event _event) const;
	SDL_GamepadButton ButtonUp(SDL_Event _event) const;
	bool ButtonHeld(SDL_GamepadButton _button) const;
	bool ProcessMotion(SDL_Event _event);
	SDL_FPoint& GetLeftStick();
	SDL_FPoint& GetRightStick();
	string ToString() const;
};

class Gamepad
{
public:
	Gamepad() {}
	virtual ~Gamepad();

	//Accessors
	vector<GamepadInfo*>& GetGamepads() { return m_gamepads; }

	//Methods
	void Initialize();
	void Detect();
	bool Added(SDL_Event _event);
	bool Removed(SDL_Event _event);

	string ToString();
private:
	bool Add(SDL_JoystickID _joystickID);
	vector<GamepadInfo*> m_gamepads;
};

#endif