 add_library(ESP32
         esp32.cpp


 )

 target_include_directories(ESP32
         PUBLIC
         ${CMAKE_CURRENT_SOURCE_DIR}

 )

 target_link_libraries(ESP32
         PUBLIC
         stm32cubemx #Wird benötigt für SPI und GPIO mit dem Hardware-Abstraction-Layer

 )
