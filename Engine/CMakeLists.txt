set(COLOSSUS_ENGINE_SOURCES
    Assets/AssetManager.cpp
    Assets/MeshImporter.cpp
    Core/Application.cpp
    Core/LayerStack.cpp
    Core/Log.cpp
    Core/ModuleRegistry.cpp
    Audio/AudioSystem.cpp
    Physics/PhysicsSystem.cpp
    Platform/GlfwWindow.cpp
    Platform/Input.cpp
    Renderer/EditorCamera.cpp
    Renderer/Framebuffer.cpp
    Renderer/Material.cpp
    Renderer/Mesh.cpp
    Renderer/SceneRenderer.cpp
    Renderer/Shader.cpp
    Renderer/Texture2D.cpp
    Scene/Scene.cpp
    Scripting/ScriptingSystem.cpp
    Serialization/SceneSerializer.cpp
    Utilities/UUID.cpp
)

add_library(ColossusEngine STATIC ${COLOSSUS_ENGINE_SOURCES})
add_library(Colossus::Engine ALIAS ColossusEngine)

target_include_directories(ColossusEngine
    PUBLIC
        ${PROJECT_SOURCE_DIR}
)

if (COLOSSUS_KHR_INCLUDE_DIR)
    target_include_directories(ColossusEngine PUBLIC ${COLOSSUS_KHR_INCLUDE_DIR})
endif ()

target_compile_definitions(ColossusEngine
    PUBLIC
        GLFW_INCLUDE_NONE
        COLOSSUS_PROJECT_ROOT="${PROJECT_SOURCE_DIR}"
)

target_link_libraries(ColossusEngine
    PUBLIC
        OpenGL::GL
        ${COLOSSUS_GLFW_TARGET}
        ${COLOSSUS_GLAD_TARGET}
        ${COLOSSUS_GLM_TARGET}
        ${COLOSSUS_YAML_TARGET}
)

if (WIN32)
    target_link_libraries(ColossusEngine
        PRIVATE
            windowscodecs
            ole32
    )
endif ()

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${COLOSSUS_ENGINE_SOURCES})
