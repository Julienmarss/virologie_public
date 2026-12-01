cmake_minimum_required(VERSION 3.10)
project(virologie VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_executable(virologie ${SOURCES})

target_include_directories(virologie PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/includes"
)

if(MSVC)
    target_compile_options(virologie PRIVATE /W4)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(virologie PRIVATE -Wall -Wextra)
endif()

if(WIN32)
    target_link_libraries(virologie PRIVATE ws2_32)
else()
    target_link_libraries(virologie PRIVATE pthread)
endif()

set_target_properties(virologie PROPERTIES
    OUTPUT_NAME "virologie"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)