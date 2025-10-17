cmake_minimum_required(VERSION 3.10)

find_package(OpenCV REQUIRED)

add_executable(armor_detection main.cpp)

target_link_libraries(armor_detection ${OpenCV_LIBS})

set_target_properties(armor_detection PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/imgs)
file(COPY ${CMAKE_SOURCE_DIR}/imgs DESTINATION ${CMAKE_BINARY_DIR}/bin)

install(TARGETS armor_detection
    RUNTIME DESTINATION bin
)
