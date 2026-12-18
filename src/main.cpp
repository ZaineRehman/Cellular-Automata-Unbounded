#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <string>
#include <cmath>

#include <SDL3/SDL.h>

#include "settings.hpp"
#include "input.hpp"
#include "render.hpp"
#include "cell.hpp"
#include "util.hpp"
#include "sim.hpp"
#include "gui.hpp"
#include "threadPool.hpp"
#include "file.hpp"


/*
 * Not a to-do list... just ideas
 * 
 * [x] thread pool
 * [ ] turmites
 * [ ] cell age color mode
 * [ ] neighbor count color mode
 * [ ] continuous states
 * [ ] color genetics
 * [ ] report log
 * [ ] rnd to utils
 * 
 * 
 * Ok but do these
 * 
 * [x] non-shit UI
 * [x] eliminate rand() calls
 * [x] switching neighborhoods
 * [ ] remove editing useless rules
 * [ ] separate tab for mouse inputs
 * [ ] detachable gui
 * [ ] GUI magic values
 * [ ] custom neighborhoods
 * [ ] import/export rule files
**/



int main() {
	// sets the current working directory to where the executable is located
	setWorkingDir();

	if (0) {
		outputCellBias(Neighborhood::moore);
		outputCellBias(Neighborhood::falloff2);
		outputCellBias(Neighborhood::falloff2_less);
		outputCellBias(Neighborhood::vonNeumann);
		outputCellBias(Neighborhood::carved);

		return 0;
	}

	// might as well
	srand(time(0));
	//std::ios_base::sync_with_stdio(false);

	//std::cout << std::setprecision(1);

	Renderer renderer {SimState::screenWidth, SimState::screenHeight, "Cellular Automata Unbounded"};

	//if (SimState::detachedUI) {
	//	GUI gui{};  // destroyed before SDL_Quit() @ ~Renderer() (good!)
	//} else {
	//	GUI gui{renderer.window, renderer.renderer};
	//}
	GUI gui{renderer.window, renderer.renderer};
	
	SimState::mainWindow = renderer.window;
	SimState::guiWindow = gui.window;


	std::string 
		ansi_reset = "\033[0m", 
		ansi_red = "\033[91m", 
		ansi_blue = "\033[94m", 
		ansi_green = "\033[92m", 
		ansi_active = "\033[1;38:5:46m", 
		ansi_inactive = "\033[1m";

	// get color for parameters when outputting
	auto getPresentColor = [&](int stateIndex, int ruleIndex) {
		if (stateIndex == SimState::edit_stateIndex && ruleIndex == SimState::edit_ruleIndex) return ansi_active;
		return ansi_inactive;
	};


	// fill with random
	for (size_t x = 0; x < SimState::cellsWidth; ++x) {
		for (size_t y = 0; y < SimState::cellsHeight; ++y) {
			SimState::cellMap[y*SimState::cellsWidth + x] = Cell{getRand() % 2};
		}
	}
	

	while (SimState::running) {
		TimingType timeStart = std::chrono::steady_clock::now();

		if (SimState::presentRules && SimState::textBasedUI) {
			system("cls");

			// trust me i need it
			clamp(SimState::manualFillState, 0, static_cast<int>(SimState::rules.size())-1);

			// TODO turn many cout into adding to string, faster cout

			// output rules

			if (SimState::simMode == 0) {
				std::cout
					<< "[Arrows] to select rule, [+],[-] to change value\nKeypad [+],[-] changes by 0.1\n[Q][W][E],[A][S][D] to change color\n\n"
					<< "          SURVIVAL    REPRODUCE  BOUNDS   SURROUNDINGS  JMP" << '\n'
					<< "          min  lim    min  max                             " << '\n';

				for (size_t ri = 0; ri < SimState::rules.size(); ++ri) {
					Rules thisRule = SimState::rules[ri];
					std::cout 
						<< "State " << ri << ": "
						<< getPresentColor(ri, 0) << padString(round(thisRule.minToSurvive,       1), 4) << ansi_reset << ","
						<< getPresentColor(ri, 1) << padString(round(thisRule.minToDie,           1), 4) << ansi_reset << " ~ "
						<< getPresentColor(ri, 2) << padString(round(thisRule.minForReproduction, 1), 4) << ansi_reset << ","
						<< getPresentColor(ri, 3) << padString(round(thisRule.maxForReproduction, 1), 4) << ansi_reset << " ~ "
						<< getPresentColor(ri, 4) << padString(round(thisRule.outOfBounds,        1), 4) << ansi_reset << "  "
						<< getPresentColor(ri, 5) << padString(      thisRule.explicitJump,           4) << ansi_reset << " {";
					for (size_t si = 0; si < thisRule.surrounding.size(); ++si) {
						std::cout 
							<< getPresentColor(ri, 6 + si) 
							<< padString(round(thisRule.surrounding[si], 1), 4) 
							<< ansi_reset << (si == thisRule.surrounding.size()-1 ? "}  [": ",");
					}
					// color
					std::cout 
						<< ansi_red   << padString(SimState::stateColors[ri].r, 3) << ansi_reset << " "
						<< ansi_green << padString(SimState::stateColors[ri].g, 3) << ansi_reset << " "
						<< ansi_blue  << padString(SimState::stateColors[ri].b, 3) << ansi_reset << "]\n";
				}
			} else if (SimState::simMode == 1) {
				// find max string padding
				size_t maxPadding = 0;
				for (Rules& r : SimState::rules) {
					size_t check = r.sv_birthValues.size() + r.sv_survivalValues.size();
					if (check > maxPadding) maxPadding = check;
				}

				std::cout 
					<< "[Arrows] to select rule, [0]-[9] or [+],[-]to change value\n[Q][W][E],[A][S][D] to change color\n\n"
					<< std::string(maxPadding, ' ') << "    BOUNDS  JMP  SURROUNDING\n";

				for (size_t ri = 0; ri < SimState::rules.size(); ++ri) {
					Rules thisRule = SimState::rules[ri];

					size_t thisPadding = thisRule.sv_birthValues.size() + thisRule.sv_survivalValues.size();

					// output birth values
					std::cout << getPresentColor(ri, 0) << "B";
					for (size_t sb = 0; sb < thisRule.sv_birthValues.size(); ++sb) {
						std::cout << getPresentColor(ri, 0) << thisRule.sv_birthValues[sb] << ansi_reset;
					}

					// output survival values
					std::cout << ansi_reset << "/" << getPresentColor(ri, 1) << "S";
					for (size_t sb = 0; sb < thisRule.sv_survivalValues.size(); ++sb) {
						std::cout << getPresentColor(ri, 1) << thisRule.sv_survivalValues[sb];
					}

					// bounds
					std::cout << ansi_reset << std::string(maxPadding-thisPadding+2, ' ') << getPresentColor(ri, 2) << padString(round(thisRule.outOfBounds, 1), 2) << ansi_reset;
					
					// explicit jump
					std::cout << "    " << getPresentColor(ri, 3) << padString(thisRule.explicitJump, 2);

					// output surrounding values
					std::cout << ansi_reset << "  {";
					for (size_t si = 0; si < thisRule.sv_surrounding.size(); ++si) {
						std::cout 
							<< getPresentColor(ri, 4 + si) 
							<< padString(thisRule.sv_surrounding[si], 2) 
							<< ansi_reset << (si == thisRule.sv_surrounding.size()-1 ? "}  [": ",");
					}
					// color
					std::cout 
						<< ansi_red   << padString(SimState::stateColors[ri].r, 4) << ansi_reset << " "
						<< ansi_green << padString(SimState::stateColors[ri].g, 4) << ansi_reset << " "
						<< ansi_blue  << padString(SimState::stateColors[ri].b, 4) << ansi_reset << "]\n";
				}
			}
			std::cout
				<< "\n[O],[P] Mouse radius: " << SimState::mouseRadius << '\n'
				<<   "[U],[I] Mouse fill method: " << SimState::mouseFillMethod << '\n'
				<<   "[H],[J] Manual fill state: " << SimState::manualFillState << '\n'
				<< "\n[<],[>] Pixels per cell: " << SimState::pixelsPerCell << '\n'
				<<   "[{],[}] Frame delay: " << SimState::frameDelay << '\n';

			/* TODO look into why this crashes
			for (size_t ri = 0; ri < SimState::rules.size(); ++ri) {
				std::cout
					<< "State " << ri << ":"
					<< std::format("{:2}", SimState::rules[ri].minToSurvive) << ","
					<< std::format("{:2}", SimState::rules[ri].minToDie) << ","
					<< std::format("{:2}", SimState::rules[ri].numForReproduction) << " {";
				for (size_t si = 0; si < SimState::rules[ri].surrounding.size(); ++si) {
					std::cout << std::format("{:2}", SimState::rules[ri].surrounding[si]) << (si == SimState::rules[ri].surrounding.size()-1 ? "}\n": ",");
				}
			}*/

			SimState::presentRules = false;
		}

		// poll events
		// key buffer, not key states (sadly)
		Timings::inputEvents_start = std::chrono::steady_clock::now();
		SDL_Event event;
		Inputs::handleInputEvents(event);
		Timings::inputEvents_end = std::chrono::steady_clock::now();


		// TODO optimize checks

		Timings::generationCalc_start = std::chrono::steady_clock::now();
		if (SimState::frameDelay == 0 && SimState::paused != 0) {
			// calculate next generation then render
			#ifndef USE_THREAD_POOL
				std::vector<std::thread> threads {};
			#endif

			// chunks are horizontal slices
			int yChunkSize = SimState::cellsHeight / SimState::numThreads;
			int overflow = SimState::cellsHeight % SimState::numThreads;

			for (size_t t = 0; t < SimState::numThreads; ++t) {
				#ifdef USE_THREAD_POOL
					SimState::threadPool.addTask(
						t, 
						yChunkSize*t, 
						yChunkSize*(t+1) + (t == SimState::numThreads-1 ? overflow : 0), 
						0, 
						SimState::cellsWidth
					);
				#else
					threads.push_back(std::thread(doCellCalc, 
						yChunkSize*t, yChunkSize*(t+1) + (t == SimState::numThreads-1 ? overflow : 0), 
						0, SimState::cellsWidth
					));
				#endif
			}

			#ifdef USE_THREAD_POOL
				SimState::threadPool.doTasksAndWait();
			#else
				for (std::thread& t : threads) t.join();
			#endif
			SimState::cellMap.swap(SimState::newMap);

			if (SimState::paused > 0) SimState::paused--;
		} else if (SimState::paused == 0) {
			// only calculate render
			// TODO put in function, same as in doCellCalc()
			for (size_t y = 0; y < SimState::cellsHeight; ++y) {
				for (size_t x = 0; x < SimState::cellsWidth; ++x) {
					for (size_t py = 0; py < SimState::pixelsPerCell; ++py) {
						for (size_t px = 0; px < SimState::pixelsPerCell; ++px) {
							SimState::screen[(SimState::pixelsPerCell*y+py)*SimState::screenWidth + (SimState::pixelsPerCell*x+px)] = SimState::stateColors[SimState::cellMap[y*SimState::cellsWidth + x].state];
						}
					}
				}
			}
		}
		Timings::generationCalc_end = std::chrono::steady_clock::now();


		// render

		SDL_SetRenderDrawColor(renderer.renderer, 10, 10, 10, 255);
		SDL_RenderClear(renderer.renderer);

		Timings::renderPresent_start = std::chrono::steady_clock::now();
		renderer.render(SimState::screen);
		gui.render();
		gui.present();
		
		SDL_RenderPresent(renderer.renderer);
		Timings::renderPresent_end = std::chrono::steady_clock::now();


		SimState::frameDelay--;
		if (SimState::frameDelay < 0) SimState::frameDelay = SimState::maxFrameDelay;

		// calculate timings
		Timings::elapsed_inputEvents = std::chrono::duration<double>(Timings::inputEvents_end - Timings::inputEvents_start).count();
		Timings::elapsed_generationCalc = std::chrono::duration<double>(Timings::generationCalc_end - Timings::generationCalc_start).count();
		Timings::elapsed_renderPresent = std::chrono::duration<double>(Timings::renderPresent_end - Timings::renderPresent_start).count();
		Timings::elapsed_total = Timings::elapsed_inputEvents + Timings::elapsed_generationCalc + Timings::elapsed_renderPresent;

		// deltatime
		const auto frameElapsed = std::chrono::steady_clock::now() - timeStart;
		const std::chrono::duration<double> delta = frameElapsed;

		if (0 && delta.count() < 1.0/(SimState::fps)) {
			std::this_thread::sleep_for(std::chrono::duration<double>(1.0/(SimState::fps) - delta.count()));
		}
	}
	
	return 0;
}