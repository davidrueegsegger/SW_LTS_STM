add_library(EPC901
        epc901.cpp


)

target_include_directories(EPC901
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}

)

target_link_libraries(EPC901
        PUBLIC
        stm32cubemx #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer
        I2C
        DELAY
        SSD1306
)
