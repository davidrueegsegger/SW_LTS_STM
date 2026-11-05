add_library(NEOPIXEL
        neopixel.c



)

target_include_directories(NEOPIXEL
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}

)

target_link_libraries(NEOPIXEL
        PUBLIC
        stm32cubemx #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer
        DELAY

)
