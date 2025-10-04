cmake_minimum_required(VERSION 3.16)
project(endless-runner VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

file(GLOB SRC "src/*.cpp")
add_executable(endless-runner WIN32 ${SRC})
target_include_directories(endless-runner PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_definitions(endless-runner PRIVATE APP_VERSION="${PROJECT_VERSION}")

target_link_libraries(endless-runner PRIVATE raylib)

add_custom_command(TARGET endless-runner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:endless-runner>/assets"
)
