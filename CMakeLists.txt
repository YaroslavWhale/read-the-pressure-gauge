cmake_minimum_required(VERSION 3.16)
project(gauge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Тип сборки" FORCE)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

add_executable(gauge
  main.cpp
  src/geometry.cpp
  src/passport.cpp
  src/dial.cpp
  src/needle.cpp
  src/overlay.cpp
)
target_include_directories(gauge PRIVATE include)
target_link_libraries(gauge PRIVATE ${OpenCV_LIBS})