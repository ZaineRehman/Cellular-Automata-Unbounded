cmake_minimum_required(VERSION 3.20)
project(CellularAutomataUnbounded LANGUAGES CXX)

# version
set(PROJECT_VERSION "0.1.0")
set(PROJECT_VERSION_MAJOR 0)
set(PROJECT_VERSION_MINOR 1)
set(PROJECT_VERSION_PATCH 0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(DIRECTORY PROPERTY DESCRIPTION "Cellular Automata Unbounded")
set_property(DIRECTORY PROPERTY HOMEPAGE_URL "https://github.com/ZaineRehman/Cellular-Automata-Unbounded")


# set output directory for build objects
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")

# sources
add_executable(CellularAutomataUnbounded 
	${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/cell.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/sim.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/input.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/threadPool.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/file.cpp

	# external
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_draw.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_tables.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_widgets.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends/imgui_impl_sdl3.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends/imgui_impl_sdlrenderer3.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/misc/cpp/imgui_stdlib.cpp
)

# hide warning from external source files
set_source_files_properties(
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_draw.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_tables.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/imgui_widgets.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends/imgui_impl_sdl3.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends/imgui_impl_sdlrenderer3.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/misc/cpp/imgui_stdlib.cpp
	PROPERTIES COMPILE_OPTIONS "-w"
)


# SDL3 path
set(SDL3_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/SDL3)

# headers
target_include_directories(CellularAutomataUnbounded SYSTEM PRIVATE 
	${CMAKE_CURRENT_SOURCE_DIR}/include
)
# external headers
target_include_directories(CellularAutomataUnbounded SYSTEM PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
	${SDL3_DIR}/include
)

# target lib for linking
target_link_directories(CellularAutomataUnbounded PRIVATE ${SDL3_DIR}/lib)
target_link_libraries(CellularAutomataUnbounded PRIVATE SDL3)

# copy SDL3 dll to build output dir
add_custom_command(TARGET CellularAutomataUnbounded POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
	${SDL3_DIR}/bin/SDL3.dll
	$<TARGET_FILE_DIR:CellularAutomataUnbounded>
	COMMENT "Copying SDL3.dll to target output directory..."
)


# packaging

set(CPACK_PACKAGE_NAME "Cellular Automata Unbounded")
set(CPACK_PACKAGE_VENDOR "Zaine Rehman")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Cellular Automata Unbounded")

if(WIN32)
	set(CPACK_GENERATOR ZIP)
else()
	set(CPACK_GENERATOR TGZ)
endif()

include(CPack)