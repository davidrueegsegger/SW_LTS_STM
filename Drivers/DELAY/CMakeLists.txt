add_library(DELAY
        delay.c


)

target_include_directories(DELAY
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}

)

target_link_libraries(DELAY
        PUBLIC
        stm32cubemx #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer

)
