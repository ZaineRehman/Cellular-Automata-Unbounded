#pragma once

#include <SDL3/SDL.h>

#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"
#include "misc/cpp/imgui_stdlib.h"


class GUI {
public: 
	SDL_Window* window;
	SDL_Renderer* renderer;
	
	int currX = 0, currY = 0;

	GUI() {
		window = SDL_CreateWindow(
			"Parameters",
			500,
			500,
			SDL_WINDOW_RESIZABLE
		);

		renderer = SDL_CreateRenderer(
			window,
			nullptr
		);


		IMGUI_CHECKVERSION();

		ImGui::CreateContext();
		ImGui::StyleColorsDark();

		ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
		ImGui_ImplSDLRenderer3_Init(renderer);
	}

	// use same screen
	GUI(SDL_Window* _window, SDL_Renderer* _renderer) : window(_window), renderer(_renderer) {
		IMGUI_CHECKVERSION();

		ImGui::CreateContext();
		ImGui::StyleColorsDark();

		ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
		ImGui_ImplSDLRenderer3_Init(renderer);
	}

	~GUI() {
		ImGui_ImplSDLRenderer3_Shutdown();
		ImGui_ImplSDL3_Shutdown();
		ImGui::DestroyContext();

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
	}

	void render() {
		ImGui_ImplSDLRenderer3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

		// assure proper window size
		//ImGui::SetNextWindowPos(ImVec2(0, 0));
		//ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

		ImGui::Begin(
			"Parameters", 
			nullptr, 
			ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize
		);

		if (ImGui::BeginTabBar("Tabs")) {
			if (ImGui::BeginTabItem("Range-Based")) {
				SimState::simMode = 0;

				if (ImGui::BeginTable(
					"Parameters", 
					8, 
					ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable
				)) {
					// headers
					ImGui::TableSetupColumn("Surv. min");
					ImGui::TableSetupColumn("Surv. max");
					ImGui::TableSetupColumn("Repr. min");
					ImGui::TableSetupColumn("Repr. max");
					ImGui::TableSetupColumn("Bounds");
					ImGui::TableSetupColumn("Jump");
					ImGui::TableSetupColumn("Surround");
					ImGui::TableSetupColumn("Color");

					ImGui::TableHeadersRow();

					for (size_t i = 0; i < SimState::rules.size(); ++i) {
						ImGui::PushID(static_cast<int>(i));
						ImGui::TableNextRow();

						Rules& thisRule = SimState::rules[i];

						ImGui::TableSetColumnIndex(0);
						ImGui::SetNextItemWidth(50.0f);
						ImGui::DragFloat("##minToSurvive", &thisRule.minToSurvive, 0.1f);

						ImGui::TableSetColumnIndex(1);
						ImGui::SetNextItemWidth(50.0f);
						ImGui::DragFloat("##minToDie", &thisRule.minToDie, 0.1f);

						ImGui::TableSetColumnIndex(2);
						ImGui::SetNextItemWidth(50.0f);
						ImGui::DragFloat("##minForReproduction", &thisRule.minForReproduction, 0.1f);

						ImGui::TableSetColumnIndex(3);
						ImGui::SetNextItemWidth(50.0f);
						ImGui::DragFloat("##maxForReproduction", &thisRule.maxForReproduction, 0.1f);

						ImGui::TableSetColumnIndex(4);
						ImGui::SetNextItemWidth(50.0f);
						ImGui::DragFloat("##outOfBounds", &thisRule.outOfBounds, 0.1f);

						ImGui::TableSetColumnIndex(5);
						ImGui::DragInt("##explicitJump", &thisRule.explicitJump, 0.1f);

						// annoying ass
						ImGui::TableSetColumnIndex(6);
						ImGui::BeginChild(
							"Surrounding",
							ImVec2(0, 85),
							ImGuiChildFlags_Borders,
							ImGuiWindowFlags_AlwaysVerticalScrollbar
						);
						for (size_t s = 0; s < thisRule.surrounding.size(); ++s) {
							ImGui::PushID(static_cast<int>(s));

							ImGui::Text("State %zu:", s);
							ImGui::SameLine();
							ImGui::SetNextItemWidth(60.0f);
							ImGui::DragFloat("##surrounding", &thisRule.surrounding[s], 0.1f);

							ImGui::PopID();
						}
						ImGui::EndChild();

						// convert RGBA_t into array
						float color[3] {
							static_cast<float>(SimState::stateColors[i].r) / 255.0f, 
							static_cast<float>(SimState::stateColors[i].g) / 255.0f, 
							static_cast<float>(SimState::stateColors[i].b) / 255.0f
						};
						ImGui::TableSetColumnIndex(7);
						if (ImGui::ColorEdit3("##color", color)) {
							SimState::stateColors[i].r = static_cast<uint8_t>(color[0] * 255);
							SimState::stateColors[i].g = static_cast<uint8_t>(color[1] * 255);
							SimState::stateColors[i].b = static_cast<uint8_t>(color[2] * 255);
						}

						ImGui::PopID();
					}

					ImGui::EndTable();
				}

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Set-Value")) {
				SimState::simMode = 1;

				if (ImGui::BeginTable(
					"Parameters", 
					8, 
					ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable
				)) {
					// headers
					ImGui::TableSetupColumn("Survive");
					ImGui::TableSetupColumn("Reproduce");
					ImGui::TableSetupColumn("Bounds");
					ImGui::TableSetupColumn("Jump");
					ImGui::TableSetupColumn("Surround");
					ImGui::TableSetupColumn("Color");

					ImGui::TableHeadersRow();

					for (size_t i = 0; i < SimState::rules.size(); ++i) {
						ImGui::PushID(static_cast<int>(i));
						ImGui::TableNextRow();

						Rules& thisRule = SimState::rules[i];

						ImGui::TableSetColumnIndex(0);
						std::string textSurv = "";;
						for (int i = 0; i < 10; ++i) {
							if (isIn(thisRule.sv_survivalValues, i)) textSurv += '0' + i;
						}
						if (ImGui::InputText("##survVal", &textSurv)) {
							thisRule.sv_survivalValues.clear();
							for (char c : textSurv) {
								if (std::isdigit(static_cast<unsigned char>(c))) {
									thisRule.sv_survivalValues.push_back(c - '0');
								}
							}
						}

						ImGui::TableSetColumnIndex(1);
						std::string textRepr = "";;
						for (int i = 0; i < 10; ++i) {
							if (isIn(thisRule.sv_birthValues, i)) textRepr += '0' + i;
						}
						if (ImGui::InputText("##reprVal", &textRepr)) {
							thisRule.sv_birthValues.clear();
							for (char c : textRepr) {
								if (std::isdigit(static_cast<unsigned char>(c))) {
									thisRule.sv_birthValues.push_back(c - '0');
								}
							}
						}

						ImGui::TableSetColumnIndex(2);
						ImGui::DragFloat("##outOfBounds", &thisRule.outOfBounds, 0.1f);

						ImGui::TableSetColumnIndex(3);
						ImGui::DragInt("##explicitJump", &thisRule.explicitJump, 0.1f);

						// annoying ass
						ImGui::TableSetColumnIndex(4);
						ImGui::BeginChild(
							"Surrounding",
							ImVec2(0, 85),
							ImGuiChildFlags_Borders,
							ImGuiWindowFlags_AlwaysVerticalScrollbar
						);
						for (size_t s = 0; s < thisRule.sv_surrounding.size(); ++s) {
							ImGui::PushID(static_cast<int>(s));

							ImGui::Text("State %zu:", s);
							ImGui::SameLine();
							ImGui::SetNextItemWidth(60.0f);
							ImGui::DragInt("##surrounding", &thisRule.sv_surrounding[s], 0.1f);

							ImGui::PopID();
						}
						ImGui::EndChild();

						// convert RGBA_t into array
						float color[3] {
							static_cast<float>(SimState::stateColors[i].r) / 255.0f, 
							static_cast<float>(SimState::stateColors[i].g) / 255.0f, 
							static_cast<float>(SimState::stateColors[i].b) / 255.0f
						};
						ImGui::TableSetColumnIndex(5);
						if (ImGui::ColorEdit3("##color", color)) {
							SimState::stateColors[i].r = static_cast<uint8_t>(color[0] * 255);
							SimState::stateColors[i].g = static_cast<uint8_t>(color[1] * 255);
							SimState::stateColors[i].b = static_cast<uint8_t>(color[2] * 255);
						}

						ImGui::PopID();
					}

					ImGui::EndTable();
				}

				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
		}

		ImGui::Separator();

		if (ImGui::Button("New State")) {
			Rules defaultRuleset {2.0f, 4.0f, 3.0f, 3.0f, 0.0f, -1, {0.0f}};
			LOOP(SimState::rules.size()-1) {
				defaultRuleset.surrounding.push_back(1.0f);
				defaultRuleset.sv_surrounding.push_back(1);
			}

			// default values for set-value mode
			defaultRuleset.sv_birthValues = {3};
			defaultRuleset.sv_survivalValues = {2,3};

			SimState::rules.push_back(defaultRuleset);
			SimState::stateColors.push_back(RGBA_t{255,255,255,255});

			// add surrounding SimState::rules to each state
			for (Rules& rule : SimState::rules) {
				rule.surrounding.push_back(1.0f);
				rule.sv_surrounding.push_back(1);
			}

			clamp(SimState::manualFillState, 0, (int)SimState::rules.size()-1);
		}
		ImGui::SameLine();
		if (ImGui::Button("Remove State")) {
			if (SimState::rules.size() != 1) {
				SimState::rules.pop_back();
				SimState::stateColors.pop_back();

				// remove reference from surrounding
				for (Rules& rule : SimState::rules) {
					rule.surrounding.pop_back();
					rule.sv_surrounding.pop_back();
				}

				// destroy all of those cells
				for (Cell& cell : SimState::cellMap) {
					if (cell.state == static_cast<int>(SimState::rules.size())) cell.state = 0;
				}
			}

			clamp(SimState::manualFillState, 0, (int)SimState::rules.size()-1);
		}

		if (SimState::mouseFillMethod == 0) ImGui::Text("Manual state fill");
		else if (SimState::mouseFillMethod == 1) ImGui::Text("Random state fill (no 0-state)");
		else if (SimState::mouseFillMethod == 2) ImGui::Text("Random state fill");

		ImGui::SliderInt("Mouse Fill Method", &SimState::mouseFillMethod, 0, 2);
		if (SimState::mouseFillMethod == 0) {
			ImGui::SliderInt("Manual Fill State", &SimState::manualFillState, 0, (int)SimState::rules.size()-1);
		}
		ImGui::SliderInt("Mouse Radius", &SimState::mouseRadius, 0, 32);
		
		if (ImGui::Button("Randomize")) {
			for (size_t x = 0; x < SimState::cellsWidth; ++x) {
				for (size_t y = 0; y < SimState::cellsHeight; ++y) {
					SimState::cellMap[y*SimState::cellsWidth + x] = Cell{rand() % SimState::rules.size()};
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Button("Clear")) { for (size_t i = 0; i < SimState::cellMap.size(); ++i) {SimState::cellMap[i].state = 0;} }
		ImGui::SameLine();
		if (ImGui::Button(SimState::paused == 0 ? "Unpause (space)" : "Pause (space)")) { SimState::paused = SimState::paused == -1 ? 0 : -1; }
		ImGui::SameLine();
		if (ImGui::ArrowButton("Advance one", ImGuiDir_Right)) { if (SimState::paused == 0) SimState::paused = 1; }

		ImGui::Separator();

		ImGui::SliderInt("Frame Delay", &SimState::maxFrameDelay, 0, 250);

		int tempPPC = (int)SimState::pixelsPerCell;
		if(ImGui::SliderInt("Pixels Per Cell", &tempPPC, 1, 16)) {
			SimState::pixelsPerCell = tempPPC;

			SimState::cellsWidth = SimState::screenWidth/SimState::pixelsPerCell;
			SimState::cellsHeight = SimState::screenHeight/SimState::pixelsPerCell;

			SimState::cellMap.clear();
			SimState::cellMap.resize(SimState::cellsWidth*SimState::cellsHeight);
			SimState::cellMap.assign(SimState::cellsWidth*SimState::cellsHeight, Cell{0});

			SimState::newMap.clear();
			SimState::newMap.resize(SimState::cellsWidth*SimState::cellsHeight);
			SimState::newMap.assign(SimState::cellsWidth*SimState::cellsHeight, Cell{0});

			// black screen
			for (size_t s = 0; s < SimState::screen.size(); ++s) SimState::screen[s] = RGBA_t{0,0,0,255};
		}

		ImGui::End();
		ImGui::Render();
	}

	void present() {
		// SDL3 portion of the rendering
		//SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
		//SDL_RenderClear(renderer);
		ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
		//SDL_RenderPresent(renderer);
	}
};