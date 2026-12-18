CONFIG_FLAGS := 
BUILD_NAME := 
BUILD_DIR := 
GCC_FLAGS := -std=c++20
BUILD_FLAGS := --parallel 4


# force GCC on windows
ifeq ($(OS), Windows_NT)
	CONFIG_FLAGS += -G "MinGW Makefiles"
endif


all: debug_hard

run: run_d

run_d: 
#ifeq ($(OS), Windows_NT)
	./bin/Debug/CellularAutomataUnbounded
#else
#	sudo ./bin/Debug/CellularAutomataUnbounded
#endif

run_r: 
#ifeq ($(OS), Windows_NT)
	./bin/Release/CellularAutomataUnbounded
#else
#	sudo ./bin/Release/CellularAutomataUnbounded
#endif


debug: BUILD_NAME = Debug
debug: BUILD_DIR = bin/Debug
debug: CONFIG_FLAGS += -DCMAKE_BUILD_TYPE=Debug
debug: GCC_FLAGS += -g -Wall -Wextra -Wpedantic -march=native
debug: build

# extra warnings and checks
debug_hard: BUILD_NAME = DebugHard
debug_hard: BUILD_DIR = bin/Debug
debug_hard: CONFIG_FLAGS += -DCMAKE_BUILD_TYPE=Debug
debug_hard: GCC_FLAGS += -g -Wall -Wextra -Wpedantic -march=native  \
	-Wshadow -Wnon-virtual-dtor -Wold-style-cast \
	-Wcast-align -Woverloaded-virtual \
	-Wnull-dereference -Wdouble-promotion -Wformat=2 \
	-Wimplicit-fallthrough -Wmisleading-indentation \
	-D_GLIBCXX_ASSERTIONS
# -fsanitize=address,undefined -fno-omit-frame-pointer
# -Wsign-conversion -Wconversion
debug_hard: build


# generates PGO profiling
release_generate: BUILD_NAME = ReleaseGenerate
release_generate: BUILD_DIR = bin/Release
release_generate: CONFIG_FLAGS += -DCMAKE_BUILD_TYPE=Release
release_generate: BUILD_FLAGS += --config Release
release_generate: GCC_FLAGS += -O3 -march=x86-64-v3 -DNDEBUG -s -flto=auto -static-libgcc -static-libstdc++ \
							   -fprofile-generate=\"$(CURDIR)/build/pgo\"
release_generate: build package

# uses the PGO profiling
release_build: BUILD_NAME = Release
release_build: BUILD_DIR = bin/Release
release_build: CONFIG_FLAGS += -DCMAKE_BUILD_TYPE=Release
release_build: BUILD_FLAGS += --config Release
release_build: GCC_FLAGS += -O3 -march=x86-64-v3 -DNDEBUG -s -flto=auto -static-libgcc -static-libstdc++ -mwindows \
							-fprofile-use=\"$(CURDIR)/build/pgo\" -fprofile-correction
release_build: build package

# ShowWindow( GetConsoleWindow(), SW_HIDE );


build: setup_dir
	cmake -E make_directory "$(BUILD_DIR)"
	cmake -E make_directory "build/$(BUILD_NAME)"
	cmake -S . -B "build/$(BUILD_NAME)" $(CONFIG_FLAGS) -DCMAKE_CXX_FLAGS="$(GCC_FLAGS)"
	cmake --build "build/$(BUILD_NAME)" $(BUILD_FLAGS)

package: build
ifeq ($(OS), Windows_NT)
	cd build/$(BUILD_NAME)  &&  cpack -G ZIP
else 
	cd build/$(BUILD_NAME)  &&  cpack -G TGZ
endif

setup_dir: 
	cmake -E make_directory "$(BUILD_DIR)/states/user"
	cmake -E copy_directory "states/historical" $(BUILD_DIR)/states/historical"
	cmake -E copy_directory "states/example" $(BUILD_DIR)/states/example"


clean: 
	cmake -E rm -rf build bin

get_lines: 
ifeq ($(OS), Windows_NT)
	powershell -NoProfile -Command "git ls-files | ForEach-Object { Get-Content $$_ } | Measure-Object -Line"
else
	git ls-files -z | xargs -0 wc -l
endif

	
.PHONY: all debug debug_hard release_generate release_build build package setup_dir clean run_d run_r run get_lines