cmake_minimum_required(VERSION 3.20)
project(zugzwang LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(NATIVE "Fuer diese CPU optimieren" ON)
option(SANITIZE "ASan und UBSan aktivieren" OFF)

include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_ok)
if(ipo_ok AND NOT SANITIZE)
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
endif()

# Alles ausser main.cpp, damit die Tests denselben Code nutzen
add_library(engine STATIC 
  src/Board-Representation/board.cpp
)
target_include_directories(engine PUBLIC src)
target_compile_options(engine PUBLIC -Wall -Wextra -Wpedantic)
if(NATIVE)
  target_compile_options(engine PUBLIC -march=native)
endif()
if(SANITIZE)
  target_compile_options(engine PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(engine PUBLIC -fsanitize=address,undefined)
endif()

add_executable(zugzwang src/main.cpp)
target_link_libraries(zugzwang PRIVATE engine)

#enable_testing()
#add_executable(perft tests/perft.cpp)
#target_link_libraries(perft PRIVATE engine)
#add_test(NAME perft COMMAND perft)
