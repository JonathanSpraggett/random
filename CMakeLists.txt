cmake_minimum_required(VERSION 3.10.0)
project(projects VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_BUILD_TYPE Debug)
# add_compile_options(
#         -Wall
#         -Weffc++
#         -Wextra
#         -Wconversion
#         -Wsign-conversion
#         -Werror
#     )
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(projects
        src/main.cpp
        

)
target_include_directories(projects PUBLIC include)
target_compile_definitions(projects PUBLIC PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}")

# target_compile_options(projects PRIVATE
#     $<$<CONFIG:Debug>:-g -O0>
# )