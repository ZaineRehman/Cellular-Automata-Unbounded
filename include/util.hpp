#pragma once

#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <filesystem>


#define __LOOP_CONCAT_INTERNAL(a, b) a ## b
#define __LOOP_CONCAT(a, b) __LOOP_CONCAT_INTERNAL(a, b)
#define LOOP(n) for (size_t __LOOP_CONCAT(_loop_nvar_43bor, __LINE__) = 0; __LOOP_CONCAT(_loop_nvar_43bor, __LINE__) < n; ++__LOOP_CONCAT(_loop_nvar_43bor, __LINE__))


// pads a string with spaces at the front
template <typename T>
std::string padString(T val, size_t size) {
	std::string raw = std::to_string(val);

	while (raw.size() < size) {
		raw.insert(0, " ");
	}

	return raw;
}

template<>
inline std::string padString(std::string val, size_t size) {
	while (val.size() < size) {
		val.insert(0, " ");
	}

	return val;
}

inline std::string round(float val, int place) {
	std::stringstream st;
	st << std::fixed << std::setprecision(place) << val;
	return st.str();
}

template<typename T, typename U>
bool isIn(const T& list, const U& item) {
	for (const auto& i : list) if (i == item) return true;
	return false;
}


// inclusive
template <typename T>
constexpr void clamp(T& num, const T& lower, const T& upper) {
		 if (num < lower) num = lower;
	else if (num > upper) num = upper;
}

// inclusive
// rolls values over (min -> max, vice versa)
template <typename T>
constexpr void clamp_rollover(T& num, const T& lower, const T& upper) {
		 if (num < lower) num = upper;
	else if (num > upper) num = lower;
}


template <typename T>
constexpr T max(const T& num1, const T& num2) {
	return num1 > num2 ? num1 : num2;
}
template <typename T>
constexpr T min(const T& num1, const T& num2) {
	return num1 < num2 ? num1 : num2;
}


template <typename T>
T max(const std::vector<T>& vec) {
	if (vec.empty()) __asm__("nop");  // TODO fuck off

	T highest = vec[0];
	for (size_t i = 1; i < vec.size(); ++i) {
		if (vec[i] > highest) highest = vec[i];
	}

	return highest;
}
template <typename T>
T min(const std::vector<T>& vec) {
	if (vec.empty()) __asm__("nop");  // TODO fuck off

	T lowest = vec[0];
	for (size_t i = 1; i < vec.size(); ++i) {
		if (vec[i] < lowest) lowest = vec[i];
	}

	return lowest;
}


inline std::vector<std::string> splitString(const std::string& str, char delim) {
	std::vector<std::string> split {};
	size_t lastDelim = 0;

	size_t i;
	for (i = 0; i < str.size(); ++i) {
		if (str[i] == delim) {
			// add substring into split
			// although not if empty
			if (i != lastDelim) {
				split.push_back(str.substr(lastDelim, i-lastDelim));
			}
			
			lastDelim = i+1;
		}
	}

	// add in final
	if (i != lastDelim) {
		split.push_back(str.substr(lastDelim, i-lastDelim));
	}
	
	return split;
}
inline std::vector<std::string> splitString(const std::string& str, const std::string& delims) {
	std::vector<std::string> split {};
	size_t lastDelim = 0;

	size_t i;
	for (i = 0; i < str.size(); ++i) {
		if (isIn(delims, str[i])) {
			// add substring into split
			// although not if empty
			if (i != lastDelim) {
				split.push_back(str.substr(lastDelim, i-lastDelim));
			}
			
			lastDelim = i+1;
		}
	}

	// add in final
	if (i != lastDelim) {
		split.push_back(str.substr(lastDelim, i-lastDelim));
	}
	
	return split;
}

inline std::string wipeString(const std::string& str, const std::string& removeThese) {
	std::string built = "";
	
	for (size_t i = 0; i < str.size(); ++i) {
		if (!isIn(removeThese, str[i])) {
			built += str[i];
		}
	}
	
	return built;
}

inline std::vector<std::string> getDirFiles(const std::string& path) {
	if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) {
		std::cerr << "Error on getDirFiles(): path is not valid - " << path << std::endl;

		std::cerr << "exists: " << std::filesystem::exists(path) << std::endl;
		std::cerr << "is_directory: " << std::filesystem::is_directory(path) << std::endl;
		std::cerr << "absolute: " << std::filesystem::absolute(path) << std::endl;
		return {};
	}

	std::vector<std::string> built {};
	for (const auto & file : std::filesystem::directory_iterator(path)) {
		// make sure its an actual file
		if (file.is_regular_file()) {
			built.push_back(file.path().filename().string());
		}
	}

	return built;
}