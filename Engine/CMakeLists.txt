file(GLOB_RECURSE COLOSSUS_ENGINE_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h")

file(GLOB_RECURSE COLOSSUS_ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(ColossusEngine STATIC
    ${COLOSSUS_ENGINE_HEADERS}
    ${COLOSSUS_ENGINE_SOURCES})

target_include_directories(ColossusEngine
    PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/Engine)

target_link_libraries(ColossusEngine PUBLIC colossus_dependencies)
target_compile_definitions(ColossusEngine PUBLIC GLM_ENABLE_EXPERIMENTAL)
colossus_apply_warnings(ColossusEngine)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES
    ${COLOSSUS_ENGINE_HEADERS}
    ${COLOSSUS_ENGINE_SOURCES})

set_target_properties(ColossusEngine PROPERTIES FOLDER "Engine")
