# Editor/CMakeLists.txt

set(EDITOR_SOURCES
    EditorApp.cpp
)

set(EDITOR_HEADERS
)

add_executable(Editor 
    ${EDITOR_SOURCES}
    ${EDITOR_HEADERS}
)

target_link_libraries(Editor PRIVATE
    Engine
)
