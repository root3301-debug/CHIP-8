cmake_minimum_required(VERSION 3.24)
project(CHIP-8
	LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME} 
	main.cpp
	inc/chip8.hpp
	inc/memory.hpp
	inc/cpu.hpp
	inc/errors.hpp
	inc/display.hpp
	inc/instruction.hpp
	inc/keyboard.hpp

	gui/window.hpp
	core/memory.cpp
	core/cpu.cpp
	core/chip8.cpp
	core/display.cpp
	core/errors.cpp
	core/keyboard.cpp
)
target_include_directories(${PROJECT_NAME} PRIVATE
	${CMAKE_SOURCE_DIR}/inc
)
if(WIN32 AND MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
