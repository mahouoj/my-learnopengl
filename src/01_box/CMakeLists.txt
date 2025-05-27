add_executable(01_box main.cpp)

target_link_libraries(01_box PRIVATE ${UTIL_LIB} ${EXTERNAL_LIBS})

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/shaders
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})