# Engine/CMakeLists.txt

set(ENGINE_SOURCES
    Core/Log.cpp
    Core/Window.cpp
    Core/Application.cpp
    Core/Timestep.cpp
    Graphics/Renderer.cpp
)

set(ENGINE_HEADERS
    Core/Log.h
    Core/Window.h
    Core/Application.h
    Core/Timestep.h
    Core/Base.h
    Graphics/Renderer.h
)

# GLAD pre-generated sources
set(GLAD_SOURCES
    # We'll create these later
    Vendor/glad/include/glad/glad.h
    Vendor/glad/src/glad.c
)

# Dear ImGui sources
set(IMGUI_SOURCES
    ${IMGUI_SOURCE_DIR}/imgui.cpp
    ${IMGUI_SOURCE_DIR}/imgui_demo.cpp
    ${IMGUI_SOURCE_DIR}/imgui_draw.cpp
    ${IMGUI_SOURCE_DIR}/imgui_tables.cpp
    ${IMGUI_SOURCE_DIR}/imgui_widgets.cpp
    ${IMGUI_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

set(IMGUI_HEADERS
    ${IMGUI_SOURCE_DIR}/imgui.h
    ${IMGUI_SOURCE_DIR}/imconfig.h
    ${IMGUI_SOURCE_DIR}/imgui_internal.h
    ${IMGUI_SOURCE_DIR}/imstb_rectpack.h
    ${IMGUI_SOURCE_DIR}/imstb_textedit.h
    ${IMGUI_SOURCE_DIR}/imstb_truetype.h
    ${IMGUI_SOURCE_DIR}/backends/imgui_impl_glfw.h
    ${IMGUI_SOURCE_DIR}/backends/imgui_impl_opengl3.h
)

add_library(Engine STATIC 
    ${ENGINE_SOURCES} 
    ${ENGINE_HEADERS}
    ${GLAD_SOURCES}
    ${IMGUI_SOURCES}
    ${IMGUI_HEADERS}
)

target_include_directories(Engine PUBLIC
    .
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/glad/include
    ${IMGUI_SOURCE_DIR}
    ${IMGUI_SOURCE_DIR}/backends
)

target_link_libraries(Engine PUBLIC
    glfw
    spdlog::spdlog
    glm::glm
    entt::EnTT
    ${CMAKE_DL_LIBS} # For loading OpenGL on Linux/Unix (Might not need on Win but safe)
)

if(WIN32)
    target_link_libraries(Engine PUBLIC Opengl32)
endif()
