# Name:        CMakeLists.txt
# Description: the build of ESP Ra.De.'s port: the board's runtime (Cave68kSDK, runtime/), the translated program
#              (src/) and, with SDL2, the game in a window
# Version:     0.1.0 (draft)
# Created:     28-11-2026
#
# DoDonPachi Recomp's CMakeLists.txt (after DonPachi Recomp's, itself modelled on tmntarcade-decomp's, BSD-3-Clause,
# Sebastian Toyos).
#
#   cmake -S . -B build/msvc                          (Windows)
#   cmake --build build/msvc --config Release
#   cmake -S . -B build/linux -DCMAKE_BUILD_TYPE=Release     (Linux)
#   cmake --build build/linux -j
#
# The executable goes to build/bin (Windows) or build/bin-linux (Linux): esprade, the game in a window, with SDL2
# (on Windows its development package, SDL2-devel-2.x.x-VC.zip, unpacked in build/downloads/sdl2; on Linux the
# system's, e.g. libsdl2-dev). It reads the player's own ROM set, MAME's esprade.zip (--rom PATH, default rom: the
# folder holding it). The translated program comes first: python tools/decompile.py writes src/.
cmake_minimum_required(VERSION 3.20)
# The version: the one place it is set
project(esprade VERSION 0.3.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(WIN32)
	set(ESPRADE_BIN_DEFAULT ${CMAKE_SOURCE_DIR}/build/bin)
else()
	string(TOLOWER "${CMAKE_SYSTEM_NAME}" ESPRADE_SYSTEM)
	set(ESPRADE_BIN_DEFAULT ${CMAKE_SOURCE_DIR}/build/bin-${ESPRADE_SYSTEM})
endif()
set(ESPRADE_BIN_DIR ${ESPRADE_BIN_DEFAULT} CACHE PATH "Where the executables go")
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release)    # (a single-configuration build, as on Linux: optimised unless asked otherwise)
endif()
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${ESPRADE_BIN_DIR})
endforeach()

if(MSVC)
	# the C runtime built into the executables: a player needs no Visual C++ Redistributable installed
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# The board (Cave68kSDK): its memory map, the EEPROM, the picture, the sound, the ROM set's reader, the board
# descriptions
add_library(esprade_runtime STATIC
	runtime/src/machine.c
	runtime/src/video.c
	runtime/src/rom_set.c
	runtime/src/inflate.c
	runtime/src/cheats.c
	runtime/src/sound.c
	runtime/src/free_play.c
	runtime/src/boards/donpachi.c
	runtime/src/boards/ddonpach.c
	runtime/src/boards/esprade.c
)
target_include_directories(esprade_runtime PUBLIC runtime/include PRIVATE runtime/src)
if(NOT MSVC)
	target_link_libraries(esprade_runtime PUBLIC m)    # (sound.c: pow, floor, tanf)
endif()

# The game: the translated 68000 program (tools/decompile.py writes src/) on its runtime (game_program.c: the
# frames, the interrupts, the program's data and tables from the ROM set; tasks.c: the program's own stack), with
# the board's memories for this game (include/game_board.h)
set(ESPRADE_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB ESPRADE_DECOMPILED CONFIGURE_DEPENDS ${ESPRADE_DECOMPILED_DIR}/*.c ${ESPRADE_DECOMPILED_DIR}/*/*.c)
if(NOT ESPRADE_DECOMPILED)
	message(FATAL_ERROR "No translated program in ${ESPRADE_DECOMPILED_DIR}: run python tools/decompile.py first")
endif()
add_library(esprade_game STATIC runtime/src/game_program.c runtime/src/tasks.c ${ESPRADE_DECOMPILED})
target_include_directories(esprade_game PUBLIC include runtime/include ${ESPRADE_DECOMPILED_DIR})
target_link_libraries(esprade_game PUBLIC esprade_runtime)
if(MSVC)
	# (large source files; the translator's casts between widths)
	target_compile_options(esprade_game PRIVATE /bigobj /wd4244 /wd4146 /wd4018 /wd4554)
else()
	target_compile_options(esprade_game PRIVATE -fno-strict-aliasing)
endif()

# The Japanese program (python tools/decompile.py --set japan writes src_jpn/): in the game beside the International
# one when it is there, its names as jpn_NAME (src_jpn/jpn_names.h, included before each of its files) and its own
# headers; the runtime runs the one the ROM set loaded has (runtime/src/game_program.c, DONPACHI_JAPAN_PROGRAM: the
# SDK's name for a game's second program), as DonPachi Recomp's
set(ESPRADE_JAPAN_DIR ${CMAKE_SOURCE_DIR}/src_jpn CACHE PATH
	"The Japanese program's C (tools/decompile.py --set japan)")
file(GLOB ESPRADE_JAPAN_C CONFIGURE_DEPENDS ${ESPRADE_JAPAN_DIR}/*.c ${ESPRADE_JAPAN_DIR}/*/*.c)
if(ESPRADE_JAPAN_C AND EXISTS ${ESPRADE_JAPAN_DIR}/jpn_names.h)
	add_library(esprade_game_jpn STATIC ${ESPRADE_JAPAN_C})
	target_include_directories(esprade_game_jpn PRIVATE ${ESPRADE_JAPAN_DIR} include runtime/include)
	if(MSVC)
		target_compile_options(esprade_game_jpn PRIVATE "/FI${ESPRADE_JAPAN_DIR}/jpn_names.h" /bigobj /wd4244 /wd4146
			/wd4018 /wd4554)
	else()
		target_compile_options(esprade_game_jpn PRIVATE -include ${ESPRADE_JAPAN_DIR}/jpn_names.h -fno-strict-aliasing)
	endif()
	target_compile_definitions(esprade_game PUBLIC DONPACHI_JAPAN_PROGRAM)
	# (each calls the other: the runtime starts the program, the program calls the runtime's frame and bus)
	target_link_libraries(esprade_game PUBLIC esprade_game_jpn)
	target_link_libraries(esprade_game_jpn INTERFACE esprade_game)
	message(STATUS "The Japanese program (${ESPRADE_JAPAN_DIR}) is in the game")
else()
	message(STATUS "No Japanese program in ${ESPRADE_JAPAN_DIR} (python tools/decompile.py --set japan): "
		"the International one alone")
endif()

# The game in a window (ports/sdl2): SDL2 from the system, or on Windows the development package unpacked in
# build/downloads/sdl2, its library copied beside the executable
set(ESPRADE_SDL2_UNPACKED "")
if(WIN32)
	file(GLOB ESPRADE_SDL2_UNPACKED ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/cmake)
endif()
find_package(SDL2 CONFIG QUIET HINTS ${ESPRADE_SDL2_UNPACKED})
if(SDL2_FOUND)
	set(ESPRADE_SDL2 SDL2::SDL2)
	if(TARGET SDL2::SDL2main)
		list(APPEND ESPRADE_SDL2 SDL2::SDL2main)
	endif()
elseif(NOT WIN32)
	find_package(PkgConfig QUIET)    # (a system with SDL2's pkg-config file but no CMake one)
	if(PKG_CONFIG_FOUND)
		pkg_check_modules(SDL2 QUIET IMPORTED_TARGET sdl2)
		if(SDL2_FOUND)
			set(ESPRADE_SDL2 PkgConfig::SDL2)
		endif()
	endif()
endif()
if(SDL2_FOUND)
	# (the SDK's port kit, runtime/port: what every game's port shares, as it is; its paths.c takes the game's
	# names from CAVE_PORT_FOLDER and CAVE_PORT_STEM)
	set(CAVE_PORT_KIT runtime/port/paths.c runtime/port/updater.c runtime/port/crt.c runtime/port/scaler.c
		runtime/port/layer_filter.c runtime/port/file_save.c runtime/port/gadget_canvas.c)
	# (later.c: DoDonPachi Recomp's playtest, not yet made for ESP Ra.De.: nothing for now)
	add_executable(esprade WIN32 ports/sdl2/main.c ports/sdl2/settings.c ports/sdl2/pads.c ports/sdl2/rom_drop.c
		ports/sdl2/crash_log.c ports/sdl2/menu.c ports/sdl2/hiscore.c ports/sdl2/replay.c ports/sdl2/ui_sound.c
		ports/sdl2/widgets.c ports/sdl2/gadgets.c ports/sdl2/hitbox.c ports/sdl2/own_cheats.c ports/sdl2/later.c
		ports/sdl2/game_watch.c ports/sdl2/achievements.c ports/sdl2/stats.c ports/sdl2/training.c
		${CAVE_PORT_KIT})
	target_include_directories(esprade PRIVATE runtime/port)
	target_link_libraries(esprade PRIVATE esprade_game ${ESPRADE_SDL2})
	target_compile_definitions(esprade PRIVATE ESPRADE_VERSION="${PROJECT_VERSION}" CAVE_PORT_FOLDER="ESPRaDe"
		CAVE_PORT_STEM="esprade")
	add_custom_command(TARGET esprade POST_BUILD    # (the gamepads' layouts beside the program: pads.h)
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/release/gamecontrollerdb.txt
			$<TARGET_FILE_DIR:esprade>)
	if(WIN32)
		target_sources(esprade PRIVATE ports/sdl2/icon/esprade.rc)    # (the .exe's icon)
		target_link_libraries(esprade PRIVATE winhttp)    # (updater.c: the newest release looked up and downloaded)
		add_custom_command(TARGET esprade POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:esprade>)
	elseif(UNIX AND NOT APPLE)
		set_target_properties(esprade PROPERTIES BUILD_RPATH "\$ORIGIN" INSTALL_RPATH "\$ORIGIN")
	endif()
else()
	message(STATUS "No SDL2: the window port (esprade) is not built")
endif()
