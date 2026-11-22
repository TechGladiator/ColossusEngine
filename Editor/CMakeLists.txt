set(COLOSSUS_EDITOR_SOURCES
    EditorApp.cpp
    EditorLayer.cpp
    Panels/InspectorPanel.cpp
    Panels/SceneHierarchyPanel.cpp
    Panels/ContentBrowserPanel.cpp
    Panels/ViewportPanel.cpp
)

add_executable(ColossusEditor ${COLOSSUS_EDITOR_SOURCES})
target_sources(ColossusEditor PRIVATE ${PROJECT_SOURCE_DIR}/Sandbox/Scripts/SandboxScripts.cpp)

target_include_directories(ColossusEditor
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

target_link_libraries(ColossusEditor
    PRIVATE
        Colossus::Engine
        ${COLOSSUS_IMGUI_TARGET}
)

if (COLOSSUS_HAS_IMGUIZMO)
    target_link_libraries(ColossusEditor PRIVATE ${COLOSSUS_IMGUIZMO_TARGET})
    target_compile_definitions(ColossusEditor PRIVATE COLOSSUS_HAS_IMGUIZMO=1)
endif ()

if (WIN32)
    add_custom_command(TARGET ColossusEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ColossusEditor>
            $<TARGET_FILE_DIR:ColossusEditor>
        COMMAND_EXPAND_LISTS
    )
endif ()

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${COLOSSUS_EDITOR_SOURCES})
