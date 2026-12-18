#pragma once

#include <vector>

#include "sim.hpp"


// reads a properly formatted text file into a rules state
// returns false if the rules could not be properly built from the file
bool readFileIntoRules(const std::string& path);


// sets the working directory to where the executable is
void setWorkingDir();