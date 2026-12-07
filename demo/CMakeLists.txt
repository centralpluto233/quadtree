include(FetchContent)
set(FETCHCONTENT_QUIET OFF)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(radar main.cpp)
target_link_libraries(radar PRIVATE quadtree raylib)

# raylib.h als system-header, zodat -Werror er niet over struikelt
target_include_directories(radar SYSTEM PRIVATE ${raylib_SOURCE_DIR}/src)

if (MSVC)
    target_compile_options(radar PRIVATE /W4 /WX)
else()
    target_compile_options(radar PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()