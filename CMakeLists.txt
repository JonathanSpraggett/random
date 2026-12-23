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
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(projects
        src/main.cpp
        

)
target_include_directories(projects PUBLIC include)
target_compile_definitions(projects PUBLIC PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}")

option(ENABLE_SANITIZERS "Enable sanitizers" ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

    # Compiler warnings
    target_compile_options(projects PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wnull-dereference
    )

    # Sanitizers
    if(ENABLE_SANITIZERS)
        target_compile_options(projects PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -fno-sanitize-recover=all
            -g
            -O0
        )

        target_link_options(projects PRIVATE
            -fsanitize=address,undefined
        )
    endif()

endif()
# target_compile_options(projects PRIVATE
#     $<$<CONFIG:Debug>:-g -O0>
# )