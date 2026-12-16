cmake_minimum_required(VERSION 3.24)
project(CHIP-8
	LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(${PROJECT_NAME} 
	main.cpp

	inc/chip8.hpp
	inc/memory.hpp
	inc/cpu.hpp
	inc/errors.hpp
	inc/display.hpp
	inc/instruction.hpp
	inc/keyboard.hpp

	gui/screen.hpp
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
	${CMAKE_SOURCE_DIR}/gui
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)
if(WIN32 AND MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()
