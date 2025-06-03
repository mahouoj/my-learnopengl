add_executable(02_shadow main.cpp)

target_link_libraries(02_shadow PRIVATE ${UTIL_LIB} ${EXTERNAL_LIBS})

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/shaders
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})