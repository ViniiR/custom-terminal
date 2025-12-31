cmake_minimum_required(VERSION 3.31)
project(aweterm LANGUAGES C) # ${PROJECT_NAME}

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")

# file(GLOB_RECURSE SOURCES
file(GLOB SOURCES
    "${CMAKE_SOURCE_DIR}/awe.c"
    "${CMAKE_SOURCE_DIR}/src/*.c"
)

find_package(PkgConfig REQUIRED)
if(NOT PkgConfig_FOUND)
    message(FATAL_ERROR "PkgConfig NOT FOUND")
endif()

find_package(X11 REQUIRED)
if(NOT X11_FOUND)
    message(FATAL_ERROR "X11 NOT FOUND")
endif()

pkg_check_modules(XFT REQUIRED xft)
pkg_check_modules(HARFBUZZ REQUIRED harfbuzz)

# target_compile_options(${PROJECT_NAME} PRIVATE ${HARFBUZZ_CFLAGS_OTHER})

# Add precompiler definitions like that:
# add_definitions(-DSOME_DEFINITION)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(
    ${PROJECT_NAME}
    PRIVATE ${INCLUDE_DIR}
    PRIVATE ${X11_INCLUDE_DIR}
    PRIVATE ${XFT_INCLUDE_DIRS}
    PRIVATE ${HARFBUZZ_INCLUDE_DIRS}
)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE ${X11_LIBRARIES}
    PRIVATE ${XFT_LIBRARIES}
    PRIVATE ${HARFBUZZ_LIBRARIES}
)

# If you have precompiled headers you can add them like this
# target_precompiled_headers(main PRIVATE "${CMAKE_SOURCE_DIR}/src/pch.h")
