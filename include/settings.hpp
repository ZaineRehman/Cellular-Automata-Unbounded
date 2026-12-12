#pragma once

#include <iostream>
#include <vector>
#include <random>
#include <chrono>

#include <SDL3/SDL.h>

#include "render.hpp"
#include "cell.hpp"
#include "threadPool.hpp"


#define USE_THREAD_POOL


struct SimState {
	// terminal UI
	static inline bool textBasedUI = false;
	// detached UI
	static inline constexpr bool detachedUI = false;

	// min value for cell rules
	static inline const float minRuleVal = -16.0f;
	// max value for cell rules
	static inline const float maxRuleVal = 16.0f;

	// default CGOL
	static inline const Rules defaultCgol {2.0f, 4.0f, 3.0f, 3.0f, 0.0f, -1, {0.0f}};

	static inline size_t screenWidth = 1000;
	static inline size_t screenHeight = 1000;

	static inline double fps = 60.0;
	
	static inline size_t numThreads = 16;
	static inline const size_t minThreads = 1;
	static inline const size_t maxThreads = 32;
	
	static inline size_t pixelsPerCell = 3;
	
	// show rules to terminal?
	static inline bool presentRules = true;

	// -1 = unpaused
	//  0 = paused
	//  n = move forward n generations
	static inline int paused = -1;

	// simulation mode
	// 0 = range-based
	// 1 = set values
	// 2 = turmites
	static inline int simMode = 0;

	// delay for cell calc per frame
	static inline int frameDelay = 0;
	static inline int maxFrameDelay = 0;

	static inline bool running = true;
	// index in rules vec
	static inline int edit_stateIndex = 0;
	// which specific rule
	static inline int edit_ruleIndex = 0;

	// radius of mouse press
	// 0 = point
	static inline int mouseRadius = 1;
	// mouse press fillin method
	// 0 = manual state
	// 1 = random states, no empty
	// 2 = random states, with empty
	static inline int mouseFillMethod = 0;
	// which state to put down during mouse fill method 0
	static inline int manualFillState = 2;

	static inline std::vector<RGBA_t> screen{SimState::screenHeight*SimState::screenWidth, RGBA_t{0,0,0,255}};

	static inline size_t cellsWidth = SimState::screenWidth/SimState::pixelsPerCell;
	static inline size_t cellsHeight = SimState::screenHeight/SimState::pixelsPerCell;

	//std::unordered_map<Point, Cell> cellMap, newMap {};
	static inline std::vector<Cell> cellMap = std::vector<Cell>(cellsWidth*cellsHeight, Cell{0}), 
									newMap  = std::vector<Cell>(cellsWidth*cellsHeight, Cell{0});

	static inline std::vector<Rules> rules {
		Rules{-1.0f,-1.0f,  -1.0f,-1.0f,  0.0f,  -1,  {0.0f,0.0f,1.0f}}, 
		Rules{ 2.0f, 3.0f,  -1.0f,-1.0f,  0.0f,  -1,  {0.0f,1.0f,2.0f}}, 
		Rules{ 2.0f, 5.0f,   4.0f, 4.0f,  0.0f,  -1,  {0.0f,0.0f,1.0f}}
	};
	static inline std::vector<RGBA_t> stateColors {
		RGBA_t{  0,   0,   0, 255}, 
		RGBA_t{255,   0,   0, 255}, 
		RGBA_t{255, 255, 255, 255}
	};
	static inline std::vector<RandomRule> randomRules {
		RandomRule{0, -1.0, 1.0}, 
		RandomRule{0, -1.0, 1.0}, 
		RandomRule{0, -1.0, 1.0}
	};

	static inline CellBias neighborhoodType = Neighborhood::moore;

	static inline SDL_Window* mainWindow;
	static inline SDL_Window* guiWindow;

	#ifdef USE_THREAD_POOL
		static inline ThreadPool threadPool {numThreads};
	#endif
};


typedef std::chrono::time_point<std::chrono::steady_clock> TimingType;

struct Timings {
	static inline TimingType inputEvents_start = std::chrono::steady_clock::now();
	static inline TimingType inputEvents_end = std::chrono::steady_clock::now();
	static inline TimingType generationCalc_start = std::chrono::steady_clock::now();
	static inline TimingType generationCalc_end = std::chrono::steady_clock::now();
	static inline TimingType renderPresent_start = std::chrono::steady_clock::now();
	static inline TimingType renderPresent_end = std::chrono::steady_clock::now();

	static inline double elapsed_inputEvents = 0.0;
	static inline double elapsed_generationCalc = 0.0;
	static inline double elapsed_renderPresent = 0.0;
	static inline double elapsed_total = 0.0;
};

inline int getRand() {
	static thread_local std::mt19937 rand {std::random_device{}()};
	return static_cast<int>(rand() & INT_MAX);
}