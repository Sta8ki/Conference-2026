cmake_minimum_required(VERSION 3.16)
project(ConferenceSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(lib)

add_executable(conference_app src/main.cpp)
target_link_libraries(conference_app PRIVATE ConferenceLibrary)
if(MINGW)
    target_link_options(conference_app PRIVATE -static-libgcc -static-libstdc++)

    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if(EXISTS "${MINGW_BIN_DIR}/libwinpthread-1.dll")
        add_custom_command(TARGET conference_app POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MINGW_BIN_DIR}/libwinpthread-1.dll"
                "$<TARGET_FILE_DIR:conference_app>")
    endif()
endif()