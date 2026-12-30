cmake_minimum_required(VERSION 3.20)
project(BallStudy LANGUAGES CXX)
add_library(renderer INTERFACE)
target_compile_features(renderer INTERFACE cxx_std_20)
target_include_directories(renderer INTERFACE ../engine)
add_executable(ball film/ball.cpp)
target_link_libraries(ball PRIVATE renderer)

add_executable(jet film/jet/main.cpp)
target_link_libraries(jet PRIVATE renderer gdiplus)
add_executable(hornet assets/Hornet/model.cpp)
target_link_libraries(hornet PRIVATE renderer)

add_executable(pilot assets/Hornet/pilot.cpp)
target_link_libraries(pilot PRIVATE renderer)

add_executable(cockpit assets/Hornet/cockpit.cpp)
target_link_libraries(cockpit PRIVATE renderer)

