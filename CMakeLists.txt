cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME SW_LTS_STM)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C CXX ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME}
        Drivers/DELAY/delay.c
        Drivers/DELAY/delay.h
        Drivers/SSD1306/ssd1306.c
        Drivers/SSD1306/ssd1306.h
        Drivers/SSD1306/fonts.c
        Drivers/SSD1306/fonts.h
        Core/Src/app_LTS.cpp
        Core/Inc/app_LTS.h
        Drivers/ESP32/esp32.cpp
        Drivers/ESP32/esp32.h
        Drivers/KEYS/keys.cpp
        Drivers/KEYS/keys.h
        Drivers/NEOPIXEL/neopixel.c
        Drivers/NEOPIXEL/neopixel.h

)


# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)
add_subdirectory(Drivers/I2C)
add_subdirectory(Drivers/EPC901)
add_subdirectory(Drivers/DELAY)
add_subdirectory(Drivers/SSD1306)
add_subdirectory(Drivers/ESP32)
add_subdirectory(Drivers/KEYS)
add_subdirectory(Drivers/NEOPIXEL)



# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
    # Add user defined libraries
        I2C
        EPC901
        m
        DELAY
        SSD1306
        ESP32
        KEYS
        NEOPIXEL

)
target_link_options(${PROJECT_NAME} PRIVATE

        -u _printf_float
)