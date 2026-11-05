add_library(I2C
        i2c.c


)

target_include_directories(I2C
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(I2C
        PUBLIC
        stm32cubemx       #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer
)