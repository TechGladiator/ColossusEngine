add_executable(ColossusSandbox
    SandboxApp.cpp
    Scripts/SandboxScripts.cpp
)

target_include_directories(ColossusSandbox
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

target_link_libraries(ColossusSandbox
    PRIVATE
        Colossus::Engine
)

if (WIN32)
    add_custom_command(TARGET ColossusSandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ColossusSandbox>
            $<TARGET_FILE_DIR:ColossusSandbox>
        COMMAND_EXPAND_LISTS
    )
endif ()
