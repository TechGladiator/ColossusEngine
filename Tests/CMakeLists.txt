set(COLOSSUS_TEST_SOURCES
    UUIDTests.cpp
)

add_executable(ColossusEngineTests ${COLOSSUS_TEST_SOURCES})

target_sources(ColossusEngineTests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/Engine/Utilities/UUID.cpp
)

target_include_directories(ColossusEngineTests
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

add_test(
    NAME ColossusEngineTests
    COMMAND ColossusEngineTests
)
