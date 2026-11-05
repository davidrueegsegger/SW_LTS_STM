add_library(SSD1306
        ssd1306.c
        fonts.c


)

target_include_directories(SSD1306
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(SSD1306
        PUBLIC
        stm32cubemx       #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer
)