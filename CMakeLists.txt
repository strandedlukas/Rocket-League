cmake_minimum_required(VERSION 3.10)
project(RocketLeagueCheat)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    main.cpp
    memory.cpp
    game_reader.cpp
    esp_renderer.cpp
    prediction.cpp
    air_dribble.cpp
    ui_window.cpp
    pattern_scanner.cpp
)

# Header files
set(HEADERS
    memory.hpp
    game_data.hpp
    offsets.hpp
    game_reader.hpp
    esp_renderer.hpp
    prediction.hpp
    air_dribble.hpp
    ui_window.hpp
    pattern_scanner.hpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link Windows libraries
target_link_libraries(${PROJECT_NAME}
    user32
    gdi32
    kernel32
)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
