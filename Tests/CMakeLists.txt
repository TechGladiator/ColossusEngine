set(COLOSSUS_TEST_SOURCES
    UUIDTests.cpp
    RuntimeDiagnosticsTests.cpp
    PhysicsSystemTests.cpp
    SceneSerializerTests.cpp
    SandboxScriptsTests.cpp
    ${PROJECT_SOURCE_DIR}/Sandbox/Scripts/SandboxScripts.cpp
)

add_executable(ColossusEngineTests ${COLOSSUS_TEST_SOURCES})

target_include_directories(ColossusEngineTests
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

target_link_libraries(ColossusEngineTests
    PRIVATE
        Colossus::Engine
)

add_test(
    NAME ColossusEngineTests
    COMMAND ColossusEngineTests
)
