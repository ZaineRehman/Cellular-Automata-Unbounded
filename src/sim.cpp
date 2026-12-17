#include "sim.hpp"

#include <string>
#include <vector>
#include <fstream>

#include "settings.hpp"
#include "util.hpp"
#include "cell.hpp"
#include "render.hpp"


// cell calculation
void doCellCalc(
	size_t yStart, size_t yEnd, 
	size_t xStart, size_t xEnd
) {
	for (size_t y = yStart; y < yEnd; ++y) {
		for (size_t x = xStart; x < xEnd; ++x) {
			int thisIndex = y*SimState::cellsWidth + x;

			Cell c = SimState::cellMap[thisIndex];
			SimState::newMap[thisIndex] = c;
			const Point point {x, y};

			// check if cell
			if (c.state > 0) {
				const Rules& local = SimState::rules[c.state];
				const RandomRule& rndlocal = SimState::randomRules[c.state];
				// get surrounding cell outcome
				float outcome = getNeighboringValues(point, local);

				// calculate noise
				float noise = static_cast<float>(getRand())/static_cast<float>(INT32_MAX);
				if (noise * 100.0f < rndlocal.trigger) {
					// passed trigger
					outcome += noise * (rndlocal.max - rndlocal.min) + rndlocal.min;
				}

				// set-value mode highest value
				int localSvHigh = 0;
				if (SimState::simMode == 1 && local.sv_survivalValues.size() > 0) {
					localSvHigh = local.sv_survivalValues[local.sv_survivalValues.size()-1];
				}

				if (
					local.explicitJump != -1 && local.explicitJump < static_cast<int>(SimState::rules.size()) && 
					(
						(SimState::simMode == 0 && (outcome < local.minToSurvive || outcome >= local.minToDie)) ||
						(SimState::simMode == 1 && (!isIn(local.sv_survivalValues, static_cast<int>(outcome))))
					)
				) {
					// explicit jump activated
					SimState::newMap[thisIndex].state = local.explicitJump;
				} else if (
					(SimState::simMode == 0 && (outcome < local.minToSurvive)) ||
					(
						SimState::simMode == 1 && (
							!isIn(local.sv_survivalValues, static_cast<int>(outcome)) && 
							// make sure it is LESS than the highest value
							static_cast<int>(outcome) < localSvHigh
						)
					)
				) {
					// not in survival range; lower state
					SimState::newMap[thisIndex].state--;
				} else if (SimState::simMode == 0 && outcome >= local.minToDie) {
					// raise state
					SimState::newMap[thisIndex].state++;
					// state too big? kill it
					if (SimState::newMap[thisIndex].state >= static_cast<int>(SimState::rules.size())) {
						SimState::newMap[thisIndex].state = 0;
					}
				} else if (SimState::simMode == 1 && static_cast<int>(outcome) > localSvHigh) {
					// higher than max value; increment state
					SimState::newMap[thisIndex].state++;
					// state too big? kill it
					if (SimState::newMap[thisIndex].state >= static_cast<int>(SimState::rules.size())) {
						SimState::newMap[thisIndex].state = 0;
					}
				}
			} else {
				// no cell, check if life
				float outcome = getNeighboringValues(point, SimState::rules[0]);
				
				const RandomRule& rndlocal = SimState::randomRules[0];
				// calculate noise
				if ((static_cast<float>(getRand())/static_cast<float>(INT32_MAX)) * 100.0f < rndlocal.trigger) {
					outcome += (static_cast<float>(getRand())/static_cast<float>(INT32_MAX)) * (rndlocal.max - rndlocal.min) + rndlocal.min;
				}
				
				// cells regenerate preferring higher states
				for (size_t r = 1; r < SimState::rules.size(); ++r) {
					if (SimState::simMode == 0) {
						if (SimState::rules[r].minForReproduction <= outcome && outcome <= SimState::rules[r].maxForReproduction) {
							// alive!
							SimState::newMap[thisIndex] = Cell{r};
						}
					} else if (SimState::simMode == 1) {
						if (isIn(SimState::rules[r].sv_birthValues, static_cast<int>(outcome))) {
							// alive!
							SimState::newMap[thisIndex] = Cell{r};
						}
					}
				}
			}

			// calculate render
			for (size_t py = 0; py < SimState::pixelsPerCell; ++py) {
				for (size_t px = 0; px < SimState::pixelsPerCell; ++px) {
					SimState::screen[
						(SimState::pixelsPerCell*y+py)*SimState::screenWidth + (SimState::pixelsPerCell*x+px)
					] = SimState::stateColors[SimState::newMap[thisIndex].state];
				}
			}
		}
	}
}

// returns the number of surrounding cells
// TODO - DEPRICATED
int getSurrounding(const Point& point, const std::vector<Cell>& cells, const Rules& rules, size_t screenWidth, size_t screenHeight) {
	int total = 0;

	static const Point toCheck[] = {
		{-1, -1}, {-1, 0}, {-1, 1},  // left row
		{0, -1}, {0, 1},             // middle row
		{1, -1}, {1, 0}, {1, 1}      // right row
	};

	for (size_t i = 0; i < 8; ++i) {
		// if cell exists
		int newY = point.y + toCheck[i].y, newX = point.x + toCheck[i].x;

		if (newX >= 0 && newX < static_cast<int>(screenWidth) && newY >= 0 && newY < static_cast<int>(screenHeight)) {
			int cstate = cells[newY*static_cast<int>(screenWidth) + newX].state;
			total += rules.surrounding[cstate];
		} else {
			// out of bounds
			total += rules.outOfBounds;
		}
	}

	return total;
}


void translateRangeToSet(Rules& rule) {
	std::vector<int> b {};
	for (int i = static_cast<int>(rule.minForReproduction); i <= static_cast<int>(rule.maxForReproduction); ++i) {
		b.push_back(i);
	}

	std::vector<int> s {};
	for (int i = static_cast<int>(rule.minToSurvive); i < static_cast<int>(rule.minToDie); ++i) {
		s.push_back(i);
	}

	std::vector<int> surr {};
	for (float v : rule.surrounding) {
		surr.push_back(static_cast<int>(v));
	}

	rule.sv_birthValues = b;
	rule.sv_survivalValues = s;
	rule.sv_surrounding = surr;
}


void readFileIntoRules(std::vector<Rules>& rules, const std::string& path) {
	/*
	 * Any empty lines or lines starting with "/", ignore
	 * 
	 * First line: 
	 * 		"m,s"  -->  m = sim mode, s = number of states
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

	int foundSimMode, foundNumStates;

	for (std::string line; std::getline(file, line);) {
		
	}
}