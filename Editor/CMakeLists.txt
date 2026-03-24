file(GLOB_RECURSE COLOSSUS_EDITOR_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h")

file(GLOB_RECURSE COLOSSUS_EDITOR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(ColossusEditor
    ${COLOSSUS_EDITOR_HEADERS}
    ${COLOSSUS_EDITOR_SOURCES})

target_include_directories(ColossusEditor PRIVATE ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/Engine)
target_link_libraries(ColossusEditor PRIVATE ColossusEngine)
colossus_apply_warnings(ColossusEditor)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES
    ${COLOSSUS_EDITOR_HEADERS}
    ${COLOSSUS_EDITOR_SOURCES})

set_target_properties(ColossusEditor PROPERTIES
    FOLDER "Applications"
    VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
