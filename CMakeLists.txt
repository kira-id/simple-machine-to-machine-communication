#-------------------------------------------------------------------------------
# (file description)
# 
# Copyright 2021 Samuel Matthew Koesnadi
# 
# File path: CMakeLists.txt
# Project name: walet-mocksibawel
# 
# This code is intended for commercial use. All rights reserved to the owner listed here. 
# Redistribution and modification from third party are prohibited.
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.20)


# set the project name
project(mocksibawel LANGUAGES CXX)


# EDITABLE COMPILATION CONFIGURATION
set(BUILD_STATIC_ANALYZER ON)  # static analyzer and linting
set(CMAKE_CXX_STANDARD 20)  # C++ version


# GLOBAL CONFIGURATION

add_compile_options(-Wall -Wextra -pedantic)  # turn on all warning

include(CTest)
enable_testing()

include_directories(
	src
	/usr/local/include 
	externals/nlohmann_json/include
)



# HANDLE EXTERNAL LIBRARIES

# set root directory of extension cmake
set(cpprestsdk_DIR /usr/lib/${CMAKE_LIBRARY_ARCHITECTURE}/cmake/)

# Typically you don't care so much for a third party library's tests to be
# run from your own project's code.
set(JSON_BuildTests OFF CACHE INTERNAL "")

# Add local project module path so CMake includes custom CMake modules.
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/externals/Catch2/extras")

# Don't use include(nlohmann_json/CMakeLists.txt) since that carries with it
# unintended consequences that will break the build.  It's generally
# discouraged (although not necessarily well documented as such) to use
# include(...) for pulling in other CMake projects anyways.
add_subdirectory(externals/nlohmann_json)

# add websocketpp for connection to sipintar
add_subdirectory(externals/websocketpp)

# add Catch2 for testing
add_subdirectory(externals/Catch2)

find_package(cpprestsdk REQUIRED)
find_package(Boost REQUIRED COMPONENTS date_time iostreams filesystem)
find_package(SQLite3 REQUIRED)
find_package(OpenCV REQUIRED)
find_library(STROPHELIB strophe)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${SQLite3_INCLUDE_DIRS})

find_library(WALETUTILSLIB waletutilslib)



# LINTER AND STATIC ANALYZER
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # for linting purporse
if (BUILD_STATIC_ANALYZER)
	set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()



# HELPER LIBRARY
add_library(helper
	src/helpers/http_helper.cpp
	src/helpers/opencv_helper.cpp
	src/helpers/sqlite_helper.cpp
	src/helpers/websocket_helper.cpp
	src/helpers/xmpp_helper.cpp
)
target_link_libraries(helper PRIVATE 
  ${Boost_LIBRARIES} 
  ${SQLite3_LIBRARIES} 
  ${STROPHELIB}
)
target_include_directories(helper
	PUBLIC
		src
)
target_compile_options(helper
	PRIVATE
		$<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
			-Werror -Wall -Wextra>
		$<$<CXX_COMPILER_ID:MSVC>:
			/W4>
)



# MAIN PROGRAM
add_executable(${CMAKE_PROJECT_NAME} 
	# SOURCE FILES
	src/main.cpp 
)

# set the target libraries
target_link_libraries (${CMAKE_PROJECT_NAME} PUBLIC 
	${WALETUTILSLIB} 
	${OpenCV_LIBS}
	${Boost_LIBRARIES}
)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE 
	cpprestsdk::cpprest
	nlohmann_json::nlohmann_json
	Catch2::Catch2
	
	# local libraries
	helper
)



# SETUP CATCH2 TESTS
add_executable(unit_tests
	tests/test_main.cpp
	tests/test_websocket.cpp
)
target_link_libraries(unit_tests PRIVATE Catch2::Catch2)
target_include_directories(unit_tests PUBLIC
	tests/
	externals/Catch2/single_include
)
#target_link_libraries(unit_tests PUBLIC
#	hello
#)
target_compile_options(unit_tests
	PRIVATE
		$<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
			-Werror -Wall -Wextra>
		$<$<CXX_COMPILER_ID:MSVC>:
			/W4>
)

# Load and use the .cmake file provided by Catch so all the test cases
# are made available to CTest.
include(ParseAndAddCatchTests)
ParseAndAddCatchTests(unit_tests)



# CPACK CONFIGURATIONS

set(CPACK_PACKAGE_NAME "SiBawel Code")
set(CPACK_PACKAGE_VENDOR "SMK Walet")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "SiBawel is a middle-man for communication purpose")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "- undefined at the moment -")

# This must always be last!
include(CPack)
	