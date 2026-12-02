cmake_minimum_required(VERSION 3.28)

project(btdd LANGUAGES C CXX)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_USE_SYSTEM_DEPS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_Declare(SFML
    URL https://codeload.github.com/SFML/SFML/tar.gz/refs/tags/3.1.0
    URL_HASH SHA256=91209a112c2bd0bc6f4ce0d5f3e413cfb48b57c0de59f5507dc81f71b1ad7a5c
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(SFML)

add_executable(btdd
    main.cpp
    Game.cpp
    Map1.cpp
    Player.cpp
    World.cpp
    ForDeveloper.cpp
)
target_compile_features(btdd PRIVATE cxx_std_20)
target_link_libraries(btdd PRIVATE SFML::Graphics)

if(MSVC)
    target_compile_options(btdd PRIVATE /W3)
else()
    target_compile_options(btdd PRIVATE -Wall)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(btdd PRIVATE -static-libgcc -static-libstdc++)
endif()

if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Resources")
    add_custom_target(btdd_resources
        COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
            "$<TARGET_FILE_DIR:btdd>/Resources"
        VERBATIM
    )
    add_dependencies(btdd btdd_resources)
endif()

set_property(TARGET btdd PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:btdd>")
