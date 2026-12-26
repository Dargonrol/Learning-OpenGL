# external packages via vcpkg
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

find_package(assimp CONFIG QUIET)
if(NOT TARGET assimp::assimp)
    find_package(PkgConfig QUIET)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(ASSIMP QUIET assimp)
    endif()
    if(ASSIMP_FOUND)
        add_library(assimp::assimp INTERFACE IMPORTED)
        target_include_directories(assimp::assimp INTERFACE ${ASSIMP_INCLUDE_DIRS})
        target_link_libraries(assimp::assimp INTERFACE ${ASSIMP_LINK_LIBRARIES})
    else()
        message(FATAL_ERROR "assimp not found via CMake CONFIG or pkg-config")
    endif()
endif()

# glad
add_library(glad STATIC EXCLUDE_FROM_ALL
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/src/glad.c"
)

target_include_directories(glad PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include
)

#imgui
add_library(imgui STATIC EXCLUDE_FROM_ALL
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/imgui.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/imgui_draw.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/imgui_tables.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/imgui_widgets.cpp"
)
target_include_directories(imgui PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui"
)

# ImGui Backends
add_library(imgui_backends STATIC EXCLUDE_FROM_ALL
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/backends/imgui_impl_glfw.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(imgui_backends PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui"
        "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/backends"
)
target_link_libraries(imgui_backends PUBLIC
        imgui
        glfw
)
