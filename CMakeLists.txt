cmake_minimum_required(VERSION 3.10)

# set the project name
project(mocksibawel)

# set root directory of extension cmake
set(cpprestsdk_DIR /usr/lib/${CMAKE_LIBRARY_ARCHITECTURE}/cmake/)

# Typically you don't care so much for a third party library's tests to be
# run from your own project's code.
set(JSON_BuildTests OFF CACHE INTERNAL "")

# If you only include this third party in PRIVATE source files, you do not
# need to install it when your main project gets installed.
# set(JSON_Install OFF CACHE INTERNAL "")

# Don't use include(nlohmann_json/CMakeLists.txt) since that carries with it
# unintended consequences that will break the build.  It's generally
# discouraged (although not necessarily well documented as such) to use
# include(...) for pulling in other CMake projects anyways.
add_subdirectory(externals/nlohmann_json)

find_package(cpprestsdk REQUIRED)
find_package(Boost REQUIRED COMPONENTS date_time iostreams filesystem)
find_package(SQLite3 REQUIRED)
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${SQLite3_INCLUDE_DIRS})

# add the executable
add_executable(mocksibawel main.cpp 
	helpers/sqlite_helper.cpp 
	helpers/http_helper.cpp 
	helpers/opencv_helper.cpp
	helpers/xmpp_helper.cpp
	)

# c++ standard
set_target_properties(mocksibawel
    PROPERTIES CXX_STANDARD 20
)

# set the target libraries
find_library(WALETUTILSLIB waletutilslib)
find_library(STROPHELIB strophe)
target_link_libraries (mocksibawel PUBLIC ${WALETUTILSLIB} ${STROPHELIB} ${OpenCV_LIBS})
target_link_libraries(mocksibawel LINK_PUBLIC ${Boost_LIBRARIES} ${SQLite3_LIBRARIES})
target_link_libraries(mocksibawel PRIVATE cpprestsdk::cpprest)
target_link_libraries(mocksibawel PRIVATE nlohmann_json::nlohmann_json)

# set the target includes
target_include_directories(mocksibawel PUBLIC /usr/local/include externals/nlohmann_json/include/nlohmann)
