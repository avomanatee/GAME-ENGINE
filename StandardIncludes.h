#ifndef STANDARD_INCLUDES_H
#define STANDARD_INCLUDES_H

#define SDL_MAIN_HANDLED

#define NATIVE_XRES 2560
#define NATIVE_YRES 1440

#define GLM_ENABLE_EXPERIMENTAL

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <cinttypes>
#include <stdio.h>
#include <thread>
#include <map>
#include <sstream>
#include "Singleton.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_mixer.h>
#include <algorithm>
#ifdef _WIN32
#include <Windows.h>
#include <direct.h>
#define M_ASSERT(_cond, _msg) \
	if (!(_cond)) { OutputDebugStringA(_msg); std::abort(); }
#define GetCurrentDir _getcwd
#else
#include <unistd.h>
#define GetCurrentDir getcwd
#endif

#include <glm.hpp>
#include <ext.hpp>

using namespace std;

#endif //STANDARD_INCLUDES_H