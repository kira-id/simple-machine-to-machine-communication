cmake_minimum_required(VERSION 3.10)

# set the project name
project(mocksibawel)

# set root directory of extension cmake
set(cpprestsdk_DIR /usr/lib/${CMAKE_LIBRARY_ARCHITECTURE}/cmake/)

find_package(cpprestsdk REQUIRED)
find_package(Boost REQUIRED COMPONENTS date_time iostreams)
find_package(SQLite3 REQUIRED)
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${SQLite3_INCLUDE_DIRS})

# add the executable
add_executable(mocksibawel main.cpp sqlite_helper.cpp)

# set the target libraries
find_library(WALETUTILSLIB waletutilslib)
target_link_libraries (mocksibawel PUBLIC ${WALETUTILSLIB} ${OpenCV_LIBS})
target_link_libraries(mocksibawel LINK_PUBLIC ${Boost_LIBRARIES} ${SQLite3_LIBRARIES})
target_link_libraries(mocksibawel PRIVATE cpprestsdk::cpprest)

# set the target includes
target_include_directories(mocksibawel PUBLIC /usr/local/include)
