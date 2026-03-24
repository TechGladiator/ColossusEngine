add_executable(ColossusSandbox main.cpp)

target_include_directories(ColossusSandbox PRIVATE ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/Engine)
target_link_libraries(ColossusSandbox PRIVATE ColossusEngine)
colossus_apply_warnings(ColossusSandbox)

set_target_properties(ColossusSandbox PROPERTIES
    FOLDER "Applications"
    VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
