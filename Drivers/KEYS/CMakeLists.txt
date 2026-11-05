add_library(KEYS
        keys.cpp


)

target_include_directories(KEYS
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}

)

target_link_libraries(KEYS
        PUBLIC
        stm32cubemx #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer

)
