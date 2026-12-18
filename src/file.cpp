#include "file.hpp"

#include <fstream>
#include <string>
#include <filesystem>
#include <algorithm>

#ifdef _WIN32
	#include <windows.h>
#elif __linux__
	#include <unistd.h>
	#include <limits.h>
#endif

#include "settings.hpp"
#include "util.hpp"


bool readFileIntoRules(const std::string& path) {
	/*
	 * Any empty lines or lines starting with "/", ignore
	 * 
	 * First line: 
	 * 		"m,s,n"  -->  m = sim mode, s = number of states, n = neighbor preset (optional)
	 * 		n: moore, falloff2, falloff2_less, vonNeumann, carved
	 * 		n is assumed to be 0 (moore) if not present
	 * 
	 * FOR SIM MODE 1: next lines (not counting ignored lines) - s number of state descriptions SPLIT ON SPACES
	 * 
	 * 		survMin survMax   reprMin reprMax   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		survMin survMax   reprMin reprMax   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		survMin survMax   reprMin reprMax   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		...
	 * 
	 * FOR SIM MODE 2: next lines (yada yada same shit): 
	 * 
	 * 		B(birth vals) / S(surv vals)   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		B(birth vals) / S(surv vals)   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		B(birth vals) / S(surv vals)   bounds   jump   surr1 surr2 ... surrN   R G B
	 * 		...
	 * 
	 * Optional, after all: 
	 * 		"noise"  -->  signifies custom-set noise values
	 * 		triggerVal  minVal  maxVal
	 * 
	 * 
	**/
	std::ifstream file(path);

	std::vector<Rules> newRules {};
	std::vector<RGBA_t> newColors {};
	std::vector<RandomRule> newNoise {};

	int foundSimMode, foundNumStates, foundNeighboringPreset = 0;
	bool doingNoise = false;

	size_t lineNum = 0;
	for (std::string line; std::getline(file, line); ++lineNum) {
		if (lineNum == 0) {
			std::vector<std::string> split = splitString(line, ',');

			if (split.size() < 2) {
				std::cerr << "Error while importing: not enough arguments on first line in file - " << path << '\n' << "Line: " << line << std::endl;
				return false;
			}

			try {
				foundSimMode = std::stoi(split[0]);
				foundNumStates = std::stoi(split[1]);
				if (split.size() > 2) foundNeighboringPreset = std::stoi(split[2]);
			} catch (...) {
				std::cerr << "Error while importing: arguments on first line improperly formatted in file - " << path << '\n' << "Line: " << line << std::endl;
				return false;
			}

			continue;
		}

		// meaty content
		if (line.size()) {
			if (line == "noise") doingNoise = true;
			else if (line.size() > 0 && line[0] == '/') continue;  // comment line

			if (doingNoise) {
				std::cerr << "NOT YET IMPLEMENTED" << std::endl;
				return false;
			} else {
				std::vector<std::string> vals = splitString(line, ' ');
				
				if (foundSimMode == 0) {
					try {
						if (vals.size() < static_cast<size_t>(9 + foundNumStates)) {
							std::cerr << "Error while importing: improper arguments given in file - " << path << '\n' << "Line: " << line << std::endl;
							return false;
						}
						
						// survMin survMax   reprMin reprMax   bounds   jump   surr1 surr2 ... surrN   R G B

						std::vector<float> surrVals {};

						// surrounding values are from index 6 and do not include the last 3
						for (size_t i = 6; i < vals.size()-3; ++i) {
							surrVals.push_back(std::stof(vals[i]));
						}

						Rules built {
							std::stof(vals[0]), std::stof(vals[1]),  // minToSurvive, minToDie
							std::stof(vals[2]), std::stof(vals[3]),  // minForRepr., maxForRepr.
							std::stof(vals[4]),  // outOfBounds
							std::stoi(vals[5]),  // explititJump
							surrVals  // surrounding
						};

						// may as well
						translateRangeToSet(built);

						newRules.push_back(built);

						// last 3 values are RGB
						RGBA_t color {
							static_cast<uint8_t>(std::stoi(vals[vals.size()-3])),  // R
							static_cast<uint8_t>(std::stoi(vals[vals.size()-2])),  // G
							static_cast<uint8_t>(std::stoi(vals[vals.size()-1])),  // P
							255
						};
						newColors.push_back(color);
					} catch (...) {
						std::cerr << "Error while importing: improper arguments given in file - " << path << '\n' << "Line: " << line << std::endl;
						return false;
					}
				} else if (foundSimMode == 1) {
					try {
						if (vals.size() < static_cast<size_t>(6 + foundNumStates)) {
							std::cerr << "Error while importing: improper arguments given in file - " << path << '\n' << "Line: " << line << std::endl;
							return false;
						}

						// B(birth vals) / S(surv vals)   bounds   jump   surr1 surr2 ... surrN   R G B

						std::vector<std::string> bsv = splitString(vals[0], '/');
						std::string B = wipeString(bsv[0], "B"), S = wipeString(bsv[1], "S");

						std::cout << "B: " << B << std::endl;
						std::cout << "S: " << S << std::endl;

						std::vector<int> Bvec {}, Svec {};

						for (size_t i = 0; i < B.size(); ++i) { Bvec.push_back(static_cast<int>(B[i] - '0')); }
						for (size_t i = 0; i < S.size(); ++i) { Svec.push_back(static_cast<int>(S[i] - '0')); }

						// make sure
						std::sort(Bvec.begin(), Bvec.end());
						std::sort(Svec.begin(), Svec.end());

						std::vector<int> surrounding {};
						for (size_t i = 3; i < vals.size()-3; ++i) {
							surrounding.push_back(std::stoi(vals[i]));
						}

						// fake values, as the Rules constructor needs range-based values
						float fakeMinS = Svec.size() ? static_cast<float>(Svec[0]) : -1.0f;
						float fakeMinD = Svec.size() ? static_cast<float>(Svec[Svec.size()-1] - 1) : -1.0f;
						float fakeMinForRepr = Bvec.size() ? static_cast<float>(Bvec[0]) : -1.0f;
						float fakeMaxForRepr = Bvec.size() ? static_cast<float>(Bvec[Bvec.size()-1] - 1) : -1.0f;

						std::vector<float> fakeSurr {};
						for (int i : surrounding) fakeSurr.push_back(static_cast<float>(i));

						Rules built {
							fakeMinS, fakeMinD, 
							fakeMinForRepr, fakeMaxForRepr, 
							std::stof(vals[1]), 
							std::stoi(vals[2]), 
							fakeSurr
						};

						built.sv_birthValues = Bvec;
						built.sv_survivalValues = Svec;
						built.sv_surrounding = surrounding;

						newRules.push_back(built);

						RGBA_t color {
							static_cast<uint8_t>(std::stoi(vals[vals.size()-3])),  // R
							static_cast<uint8_t>(std::stoi(vals[vals.size()-2])),  // G
							static_cast<uint8_t>(std::stoi(vals[vals.size()-1])),  // B
							255
						};
						newColors.push_back(color);
					} catch (...) {
						std::cerr << "Error while importing: improper arguments given in file - " << path << '\n' << "Line: " << line << std::endl;
						return false;
					}
				}
			}
		}
	}

	SimState::rules = newRules;
	SimState::stateColors = newColors;

	// reset cell map
	for (size_t i = 0; i < SimState::cellMap.size(); ++i) {
		if (SimState::cellMap[i].state > static_cast<int>(SimState::rules.size())-1) {
			SimState::cellMap[i].state = static_cast<int>(SimState::rules.size())-1;
		}
	}
	// just in case idk
	for (size_t i = 0; i < SimState::newMap.size(); ++i) {
		if (SimState::newMap[i].state > SimState::rules.size()-1) {
			SimState::newMap[i].state = SimState::rules.size()-1;
		}
	}

	switch (foundNeighboringPreset) {
		case 0: SimState::neighborhoodType = Neighborhood::moore; break;
		case 1: SimState::neighborhoodType = Neighborhood::falloff2; break;
		case 2: SimState::neighborhoodType = Neighborhood::falloff2_less; break;
		case 3: SimState::neighborhoodType = Neighborhood::vonNeumann; break;
		case 4: SimState::neighborhoodType = Neighborhood::carved; break;
	}

	// assure the random thing is the right size
	while (SimState::randomRules.size() < SimState::rules.size()) {
		SimState::randomRules.push_back(RandomRule{0,-1.0f,1.0f});
	}

	SimState::simMode = foundSimMode;

	// make sure cursor doesnt immediately fuck everything up
	SimState::manualFillState = SimState::rules.size() - 1;

	return true;
}


void setWorkingDir() {
	std::filesystem::path exePath;

	#ifdef _WIN32
		wchar_t buffer[MAX_PATH];
		GetModuleFileNameW(nullptr, buffer, MAX_PATH);
		exePath = buffer;

	#elif __linux__
		char buffer[PATH_MAX];
		ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);

		if (len == -1) { throw std::runtime_error("Failed to get executable path"); }

		buffer[len] = '\0';
		exePath = buffer;
	#endif

	std::filesystem::current_path(exePath.parent_path());
}