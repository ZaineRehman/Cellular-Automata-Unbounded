#pragma once

#include <SDL3/SDL.h>

#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"
#include "misc/cpp/imgui_stdlib.h"

#include "file.hpp"


class GUI {
public: 
	SDL_Window* window;
	SDL_Renderer* renderer;

	bool compactStates = false;
	bool tenthInc = false;
	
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
		//setStyle();

		ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
		ImGui_ImplSDLRenderer3_Init(renderer);
	}

	// use same screen
	GUI(SDL_Window* _window, SDL_Renderer* _renderer) : window(_window), renderer(_renderer) {
		IMGUI_CHECKVERSION();

		ImGui::CreateContext();
		ImGui::StyleColorsDark();
		//setStyle();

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
			ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings
		);

		if (ImGui::BeginTabBar("Tabs")) {
			if (ImGui::BeginTabItem("States")) {
				// show state options
				if (SimState::simMode == 0) {
					if (ImGui::BeginTable(
						"Parameters", 
						8, 
						ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg
					)) {
						// headers
						#define elmWidth1 108.0f
						#define elmWidth2 55.0f

						ImGui::TableSetupColumn("Surv. min", ImGuiTableColumnFlags_WidthFixed, elmWidth1);
						ImGui::TableSetupColumn("Death min", ImGuiTableColumnFlags_WidthFixed, elmWidth1);
						ImGui::TableSetupColumn("Repr. min", ImGuiTableColumnFlags_WidthFixed, elmWidth1);
						ImGui::TableSetupColumn("Repr. max", ImGuiTableColumnFlags_WidthFixed, elmWidth1);
						ImGui::TableSetupColumn("Bounds", ImGuiTableColumnFlags_WidthFixed, elmWidth1);
						ImGui::TableSetupColumn("Jump", ImGuiTableColumnFlags_WidthFixed, 35.0f);
						ImGui::TableSetupColumn("Surround", ImGuiTableColumnFlags_WidthFixed, 210.0f);
						ImGui::TableSetupColumn("Color", ImGuiTableColumnFlags_WidthFixed, 34.0f);

						ImGui::TableHeadersRow();

						for (size_t i = 0; i < SimState::rules.size(); ++i) {
							ImGui::PushID(static_cast<int>(i));
							ImGui::TableNextRow();

							Rules& thisRule = SimState::rules[i];

							// minToSurvive
							ImGui::TableSetColumnIndex(0);
							ImGui::SetNextItemWidth(elmWidth2);
							ImGui::DragFloat("##minToSurvive", &thisRule.minToSurvive, 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
							ImGui::SameLine();
							ImGui::PushID("##mtsdown");
							if (ImGui::Button("-")) {
								thisRule.minToSurvive -= tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minToSurvive, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();
							ImGui::SameLine();
							ImGui::PushID("##mtsup");
							if (ImGui::Button("+")) {
								thisRule.minToSurvive += tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minToSurvive, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();

							// minToDie
							ImGui::TableSetColumnIndex(1);
							ImGui::SetNextItemWidth(elmWidth2);
							ImGui::DragFloat("##minToDie", &thisRule.minToDie, 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
							ImGui::SameLine();
							ImGui::PushID("##mtddown");
							if (ImGui::Button("-")) {
								thisRule.minToDie -= tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minToDie, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();
							ImGui::SameLine();
							ImGui::PushID("##mtdup");
							if (ImGui::Button("+")) {
								thisRule.minToDie += tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minToDie, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();

							// minForReproduction
							ImGui::TableSetColumnIndex(2);
							ImGui::SetNextItemWidth(elmWidth2);
							ImGui::DragFloat("##minForReproduction", &thisRule.minForReproduction, 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
							ImGui::SameLine();
							ImGui::PushID("##mfrdown");
							if (ImGui::Button("-")) {
								thisRule.minForReproduction -= tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minForReproduction, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();
							ImGui::SameLine();
							ImGui::PushID("##mfrup");
							if (ImGui::Button("+")) {
								thisRule.minForReproduction += tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.minForReproduction, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();

							// maxForReproduction
							ImGui::TableSetColumnIndex(3);
							ImGui::SetNextItemWidth(elmWidth2);
							ImGui::DragFloat("##maxForReproduction", &thisRule.maxForReproduction, 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
							ImGui::SameLine();
							ImGui::PushID("##mxfrdown");
							if (ImGui::Button("-")) {
								thisRule.maxForReproduction -= tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.maxForReproduction, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();
							ImGui::SameLine();
							ImGui::PushID("##mxfrup");
							if (ImGui::Button("+")) {
								thisRule.maxForReproduction += tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.maxForReproduction, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();

							// outOfBounds
							ImGui::TableSetColumnIndex(4);
							ImGui::SetNextItemWidth(elmWidth2);
							ImGui::DragFloat("##outOfBounds", &thisRule.outOfBounds, 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
							ImGui::SameLine();
							ImGui::PushID("##oobdown");
							if (ImGui::Button("-")) {
								thisRule.outOfBounds -= tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.outOfBounds, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();
							ImGui::SameLine();
							ImGui::PushID("##oobup");
							if (ImGui::Button("+")) {
								thisRule.outOfBounds += tenthInc ? 0.1f : 1.0f;
								clamp(thisRule.outOfBounds, SimState::minRuleVal, SimState::maxRuleVal);
							}
							ImGui::PopID();

							// explicitJump
							ImGui::TableSetColumnIndex(5);
							ImGui::DragInt("##explicitJump", &thisRule.explicitJump, 0.1f, (int)SimState::minRuleVal, (int)SimState::maxRuleVal);

							// annoying ass
							ImGui::TableSetColumnIndex(6);
							ImGui::BeginChild(
								"Surrounding",
								ImVec2(215, 75),
								ImGuiChildFlags_Borders, 
								ImGuiWindowFlags_AlwaysVerticalScrollbar
							);
							for (size_t s = 0; s < thisRule.surrounding.size(); ++s) {
								ImGui::PushID(static_cast<int>(s));

								ImGui::Text("State %zu:", s);
								ImGui::SameLine();
								ImGui::SetNextItemWidth(75.0f);
								ImGui::DragFloat("##surrounding", &thisRule.surrounding[s], 0.1f, SimState::minRuleVal, SimState::maxRuleVal);
								
								ImGui::SameLine();
								ImGui::PushID("##surrdown");
								if (ImGui::Button("-")) {
									thisRule.surrounding[s] -= tenthInc ? 0.1f : 1.0f;
									clamp(thisRule.surrounding[s], SimState::minRuleVal, SimState::maxRuleVal);
								}
								ImGui::PopID();
								ImGui::SameLine();
								ImGui::PushID("##surrup");
								if (ImGui::Button("+")) {
									thisRule.surrounding[s] += tenthInc ? 0.1f : 1.0f;
									clamp(thisRule.surrounding[s], SimState::minRuleVal, SimState::maxRuleVal);
								}
								ImGui::PopID();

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
				} else if (SimState::simMode == 1) {
					if (ImGui::Button("Translate from range-based")) {
						for (Rules& r : SimState::rules) {
							translateRangeToSet(r);
						}
					}
					if (ImGui::BeginTable(
						"Parameters", 
						6, 
						ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg
					)) {
						// headers
						ImGui::TableSetupColumn("Survive", ImGuiTableColumnFlags_WidthFixed, 85.0f);
						ImGui::TableSetupColumn("Reproduce", ImGuiTableColumnFlags_WidthFixed, 85.0f);
						ImGui::TableSetupColumn("Bounds", ImGuiTableColumnFlags_WidthFixed, 60.0f);
						ImGui::TableSetupColumn("Jump", ImGuiTableColumnFlags_WidthFixed, 35.0f);
						ImGui::TableSetupColumn("Surround", ImGuiTableColumnFlags_WidthFixed, 184.0f);
						ImGui::TableSetupColumn("Color", ImGuiTableColumnFlags_WidthFixed, 34.0f);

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
							ImGui::SetNextItemWidth(75.0f);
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
							ImGui::SetNextItemWidth(75.0f);
							if (ImGui::InputText("##reprVal", &textRepr)) {
								thisRule.sv_birthValues.clear();
								for (char c : textRepr) {
									if (std::isdigit(static_cast<unsigned char>(c))) {
										thisRule.sv_birthValues.push_back(c - '0');
									}
								}
							}

							ImGui::TableSetColumnIndex(2);
							if (ImGui::DragFloat("##outOfBounds", &thisRule.outOfBounds, 0.1f, SimState::minRuleVal, SimState::maxRuleVal)) {
								clamp(thisRule.outOfBounds, SimState::minRuleVal, SimState::maxRuleVal);
							}

							ImGui::TableSetColumnIndex(3);
							if (ImGui::DragInt("##explicitJump", &thisRule.explicitJump, 0.1f, 0, SimState::rules.size()-1)) {
								clamp(thisRule.explicitJump, 0, static_cast<int>(SimState::rules.size()-1));
							}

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
								ImGui::SetNextItemWidth(45.0f);
								ImGui::DragInt("##surrounding", &thisRule.sv_surrounding[s], 0.1f, (int)SimState::minRuleVal, (int)SimState::maxRuleVal);
								
								ImGui::SameLine();
								ImGui::PushID("##surrdown");
								if (ImGui::Button("-")) {
									thisRule.sv_surrounding[s] -= tenthInc ? 0.1f : 1.0f;
									clamp(thisRule.sv_surrounding[s], (int)SimState::minRuleVal, (int)SimState::maxRuleVal);
								}
								ImGui::PopID();
								ImGui::SameLine();
								ImGui::PushID("##surrup");
								if (ImGui::Button("+")) {
									thisRule.sv_surrounding[s] += tenthInc ? 0.1f : 1.0f;
									clamp(thisRule.sv_surrounding[s], (int)SimState::minRuleVal, (int)SimState::maxRuleVal);
								}
								ImGui::PopID();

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
				}

				static const char* modes[] = {"Range-Based", "Set-Value"};
				ImGui::Combo("Simulation Mode", &SimState::simMode, modes, IM_ARRAYSIZE(modes));
				ImGui::SameLine(0.0f, 80.0f);
				if (SimState::simMode == 0) ImGui::Checkbox("Increment by 0.1", &tenthInc);
				
				static const char* hoods[] = {"Moore", "Decayed", "Decayed (less)", "Von Neumann", "Carved"};
				static int chosenSimMode = 0;
				if (ImGui::Combo("Neighborhood", &chosenSimMode, hoods, IM_ARRAYSIZE(hoods))) {
					switch (chosenSimMode) {
						case 0: SimState::neighborhoodType = Neighborhood::moore;         break;
						case 1: SimState::neighborhoodType = Neighborhood::falloff2;      break;
						case 2: SimState::neighborhoodType = Neighborhood::falloff2_less; break;
						case 3: SimState::neighborhoodType = Neighborhood::vonNeumann;    break;
						case 4: SimState::neighborhoodType = Neighborhood::carved;        break;
					}
				}
				ImGui::SameLine(0.0f, 80.0f);
				if (0) ImGui::Checkbox("Compact Mode", &compactStates);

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
					SimState::randomRules.push_back(RandomRule{0,-1.0f,1.0f});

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
						// TODO make this a function goddamn
						SimState::rules.pop_back();
						SimState::stateColors.pop_back();
						SimState::randomRules.pop_back();

						// remove reference from surrounding
						for (Rules& rule : SimState::rules) {
							rule.surrounding.pop_back();
							rule.sv_surrounding.pop_back();
						}
						// nobody else will ever read this comment

						// destroy all of those cells
						for (Cell& cell : SimState::cellMap) {
							if (cell.state == static_cast<int>(SimState::rules.size())) cell.state = 0;
						}
					}

					clamp(SimState::manualFillState, 0, (int)SimState::rules.size()-1);
				}

				if (ImGui::Button("Randomize")) {
					for (size_t x = 0; x < SimState::cellsWidth; ++x) {
						for (size_t y = 0; y < SimState::cellsHeight; ++y) {
							SimState::cellMap[y*SimState::cellsWidth + x] = Cell{getRand() % SimState::rules.size()};
						}
					}
				}
				ImGui::SameLine();
				if (ImGui::Button("Clear")) { for (size_t i = 0; i < SimState::cellMap.size(); ++i) {SimState::cellMap[i].state = 0;} }
				ImGui::SameLine();
				if (ImGui::Button(SimState::paused == 0 ? "Unpause (space)" : "Pause (space)")) { SimState::paused = SimState::paused == -1 ? 0 : -1; }
				ImGui::SameLine();
				if (ImGui::ArrowButton("Advance one", ImGuiDir_Right)) { if (SimState::paused == 0) SimState::paused = 1; }

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Input")) {
				if (SimState::mouseFillMethod == 0) ImGui::Text("Manual state fill");
				else if (SimState::mouseFillMethod == 1) ImGui::Text("Random state fill (no 0-state)");
				else if (SimState::mouseFillMethod == 2) ImGui::Text("Random state fill");

				ImGui::SliderInt("Mouse Fill Method", &SimState::mouseFillMethod, 0, 2);
				if (SimState::mouseFillMethod == 0) {
					ImGui::SliderInt("Manual Fill State", &SimState::manualFillState, 0, (int)SimState::rules.size()-1);
				}
				ImGui::SliderInt("Mouse Radius (scroll)", &SimState::mouseRadius, 0, 32);

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Noise")) {
				if (ImGui::BeginTable(
					"NoiseParam", 1, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg
				)) {
					ImGui::TableSetupColumn("Noise For States", ImGuiTableColumnFlags_WidthFixed, 500.0f);

					ImGui::TableHeadersRow();

					for (size_t i = 0; i < SimState::randomRules.size(); ++i) {
						RandomRule& ts = SimState::randomRules[i];

						ImGui::PushID(static_cast<int>(i));
						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						if (ImGui::Button("Reset")) {
							ts.trigger = 0.0f;
							ts.min = -1.0f;
							ts.max = 1.0f;
						}
						ImGui::SameLine();
						ImGui::Text(("State " + std::to_string(i)).c_str());
						ImGui::SliderFloat("Chance", &ts.trigger, 0.0f, 10.0f);
						ImGui::SliderFloat("Min val", &ts.min, SimState::minRuleVal/2, SimState::maxRuleVal/2);
						ImGui::SliderFloat("Max val", &ts.max, SimState::minRuleVal/2, SimState::maxRuleVal/2);
						if (ts.min > ts.max) ts.min = ts.max;


						ImGui::PopID();
					}

					ImGui::EndTable();
				}

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Rendering")) {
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

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("File")) {
				static int chosenFolder = 0;
				static int chosenFile = 0;

				static bool refreshFiles = true;

				static const char* folders[] = {"Example", "Historical", "User"};
				if (ImGui::Combo("State Directory", &chosenFolder, folders, IM_ARRAYSIZE(folders))) {
					chosenFile = 0;
				}
				ImGui::NewLine();

				static std::vector<std::string> filesToChoose {};
				if (refreshFiles) {
					// get files to choose from
					// TODO this seems to just... happen? on its own?

					std::string pathForFiles = "states/";
					if (chosenFolder == 0) pathForFiles += "example/";
					else if (chosenFolder == 1) pathForFiles += "historical/";
					else pathForFiles += "user/";

					filesToChoose = getDirFiles(pathForFiles);
				}

				if (ImGui::BeginListBox("State File")) {
					for (size_t i = 0; i < filesToChoose.size(); ++i) {
						bool selected = chosenFile == i;

						if (ImGui::Selectable(filesToChoose[i].c_str(), selected)) {
							chosenFile = i;
						}

						if (selected) ImGui::SetItemDefaultFocus();
					}
					ImGui::EndListBox();
				}

				if (ImGui::Button("Refresh")) {
					refreshFiles = true;
				}
				ImGui::NewLine();

				// this the big one
				if (ImGui::Button("Import Chosen File")) {
					std::string filepathstart = "states/";

					if (chosenFolder == 0) filepathstart += "example/";
					else if (chosenFolder == 1) filepathstart += "historical/";
					else filepathstart += "user/";
					
					readFileIntoRules(filepathstart + filesToChoose[chosenFile]);
				}

				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Debugging")) {
				ImGui::Text("Inputs: %.2f%%", Timings::elapsed_inputEvents / Timings::elapsed_total * 100.0f);
				ImGui::ProgressBar(Timings::elapsed_inputEvents / Timings::elapsed_total, ImVec2(-10, 15));

				ImGui::Text("Generation Calc: %.2f%%", Timings::elapsed_generationCalc / Timings::elapsed_total * 100.0f);
				ImGui::ProgressBar(Timings::elapsed_generationCalc / Timings::elapsed_total, ImVec2(-10, 15));

				ImGui::Text("Render/Present: %.2f%%", Timings::elapsed_renderPresent / Timings::elapsed_total * 100.0f);
				ImGui::ProgressBar(Timings::elapsed_renderPresent / Timings::elapsed_total, ImVec2(-10, 15));

				if (ImGui::SliderScalar(
					"Threads", 
					sizeof(size_t) == sizeof(int64_t) ? ImGuiDataType_U64 : ImGuiDataType_U64, 
					&SimState::numThreads, 
					&SimState::minThreads, 
					&SimState::maxThreads
				)) {
					SimState::threadPool.updateThreadAmount(SimState::numThreads);
				}

				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
		}

		//ImGui::Separator();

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

	void setStyle() {
		// https://github.com/GraphicsProgramming/dear-imgui-styles
		// ImGuiCol_TabActive -> ImGuiCol_TabSelected

		ImGui::StyleColorsLight();
		ImGuiStyle& style = ImGui::GetStyle();
		ImVec4* colors = style.Colors;

		style.WindowRounding = 0.0f;
		style.FrameRounding = 0.0f;
		style.TabRounding = 0.0f;
		style.WindowBorderSize = 1.0f;
		style.FrameBorderSize = 1.0f;

		constexpr ImVec4 kBlack = ImVec4(0.000f, 0.000f, 0.000f, 1.000f);
		constexpr ImVec4 kTeal = ImVec4(0.000f, 0.502f, 0.502f, 1.000f);
		constexpr ImVec4 kAqua = ImVec4(0.000f, 1.000f, 1.000f, 1.000f);
		constexpr ImVec4 kSilver = ImVec4(0.753f, 0.753f, 0.753f, 1.000f);
		constexpr ImVec4 kWhite = ImVec4(1.000f, 1.000f, 1.000f, 1.000f);

		colors[ImGuiCol_Text] = kBlack;
		colors[ImGuiCol_WindowBg] = kSilver;
		colors[ImGuiCol_FrameBg] = kWhite;
		colors[ImGuiCol_TitleBg] = kTeal;
		colors[ImGuiCol_TitleBgActive] = kAqua;
		colors[ImGuiCol_Border] = kBlack;
		colors[ImGuiCol_Button] = kTeal;
		colors[ImGuiCol_ButtonHovered] = kAqua;
		colors[ImGuiCol_ButtonActive] = kBlack;
		colors[ImGuiCol_Header] = colors[ImGuiCol_Button];
		colors[ImGuiCol_HeaderHovered] = colors[ImGuiCol_ButtonHovered];
		colors[ImGuiCol_HeaderActive] = colors[ImGuiCol_ButtonActive];
		colors[ImGuiCol_SliderGrab] = kTeal;
		colors[ImGuiCol_SliderGrabActive] = kAqua;
		colors[ImGuiCol_Tab] = kSilver;
		colors[ImGuiCol_TabHovered] = kTeal;
		colors[ImGuiCol_TabSelected] = kWhite;
	}
};