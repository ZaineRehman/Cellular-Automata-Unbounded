#pragma once

#include <SDL3/SDL.h>

namespace Inputs {
	void handleMouseEvents(SDL_Event& event, float& mouseX, float& mouseY, uint32_t& mouseState);

	void handleInputEvents(SDL_Event& event);
}