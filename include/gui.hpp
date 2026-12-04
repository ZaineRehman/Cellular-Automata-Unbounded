#pragma once

#include <SDL3/SDL.h>

#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"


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
						ImGui::DragFloat("##minToSurvive", &thisRule.minToSurvive, 0.01f);

						ImGui::TableSetColumnIndex(1);
						ImGui::DragFloat("##minToDie", &thisRule.minToDie, 0.01f);

						ImGui::TableSetColumnIndex(2);
						ImGui::DragFloat("##minForReproduction", &thisRule.minForReproduction, 0.01f);

						ImGui::TableSetColumnIndex(3);
						ImGui::DragFloat("##maxForReproduction", &thisRule.maxForReproduction, 0.01f);

						ImGui::TableSetColumnIndex(4);
						ImGui::DragFloat("##outOfBounds", &thisRule.outOfBounds, 0.01f);

						ImGui::TableSetColumnIndex(5);
						ImGui::DragInt("##explicitJump", &thisRule.explicitJump, 0.01f);

						ImGui::TableSetColumnIndex(6);
						for (size_t s = 0; s < thisRule.surrounding.size(); ++s) {
							ImGui::PushID(static_cast<int>(s));
							ImGui::DragFloat("##surrounding", &thisRule.surrounding[s], 0.01f);
							ImGui::PopID();
						}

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

				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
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