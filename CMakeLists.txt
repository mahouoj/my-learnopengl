cmake_minimum_required(VERSION 3.20)

project(learnopengl LANGUAGES CXX)

# ---- Include guards ----
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
  message(
    FATAL_ERROR
      "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there."
  )
endif()

# variable for the libs to add to the linkers
if (WIN32)
	set(EXTERNAL_LIBS opengl32 glfw glad assimp)
elseif (UNIX)
	set(EXTERNAL_LIBS GL glfw glad assimp)
endif ()


# ---- external library----
# find OpenGL
find_package(OpenGL REQUIRED)

# external libraries
set(external_folder "extern")

# glfw
option(GLFW_BUILD_EXAMPLES "" OFF)
option(GLFW_BUILD_TESTS "" OFF)
option(GLFW_BUILD_DOCS "" OFF)
option(GLFW_INSTALL "" OFF)
add_subdirectory(extern/glfw EXCLUDE_FROM_ALL)
set_target_properties(glfw PROPERTIES FOLDER ${external_folder}/glfw)

# glad
add_subdirectory(extern/glad EXCLUDE_FROM_ALL)
set_target_properties(glad PROPERTIES FOLDER ${external_folder}/glad)

# assimp
option(ASSIMP_BUILD_TESTS "" OFF)
option(ASSIMP_INSTALL "" OFF)
option(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT  "" OFF)
add_subdirectory(extern/assimp EXCLUDE_FROM_ALL)
set_target_properties(assimp PROPERTIES FOLDER ${external_folder}/assimp)
set_target_properties(zlibstatic PROPERTIES FOLDER ${external_folder}/assimp)

# ---- util library----
add_library(learnopengl
  src/learnopengl/application.cpp
  src/learnopengl/texture.cpp
  include/learnopengl/application.h
  include/learnopengl/camera.h
  include/learnopengl/transform.h
)
set(UTIL_LIB learnopengl)

# configuratoin for filesystem
configure_file(configuration/root_directory.h.in configuration/root_directory.h)
target_include_directories(${UTIL_LIB} INTERFACE ${CMAKE_BINARY_DIR}/configuration)

target_include_directories(${UTIL_LIB}
	# PUBLIC ${GLFW_ROOT_DIR}/include
	# PUBLIC ${GLAD_ROOT_DIR}/include
  # PUBLIC ${ASSIMP_ROOT_DIR}/include
  # INTERFACE ${CMAKE_BINARY_DIR}/extern/assimp/include # assimp/config.h
	PUBLIC
    extern/glm
    extern/stb/include
    include
)

target_link_libraries(${UTIL_LIB} PRIVATE ${EXTERNAL_LIBS})

# ---- applications ----
add_subdirectory(src)