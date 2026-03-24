function(colossus_configure_dependencies)
    find_package(OpenGL REQUIRED)
    find_package(glad CONFIG REQUIRED)
    find_package(glfw3 CONFIG REQUIRED)
    find_package(glm CONFIG REQUIRED)
    find_package(EnTT CONFIG REQUIRED)
    find_package(nlohmann_json CONFIG REQUIRED)
    find_package(imgui CONFIG REQUIRED)
    find_package(ImGuizmo CONFIG QUIET)
    if (NOT TARGET ImGuizmo::ImGuizmo)
        find_package(imguizmo CONFIG QUIET)
    endif()

    if (TARGET glad::glad)
        set(COLOSSUS_GLAD_TARGET glad::glad)
    elseif (TARGET glad)
        set(COLOSSUS_GLAD_TARGET glad)
    else()
        message(FATAL_ERROR "glad was found but no supported target was exported.")
    endif()

    if (TARGET glfw)
        set(COLOSSUS_GLFW_TARGET glfw)
    elseif (TARGET glfw3::glfw)
        set(COLOSSUS_GLFW_TARGET glfw3::glfw)
    else()
        message(FATAL_ERROR "glfw3 was found but no supported target was exported.")
    endif()

    if (TARGET ImGuizmo::ImGuizmo)
        set(COLOSSUS_IMGUIZMO_TARGET ImGuizmo::ImGuizmo)
    elseif (TARGET imguizmo::imguizmo)
        set(COLOSSUS_IMGUIZMO_TARGET imguizmo::imguizmo)
    endif()

    if (NOT DEFINED COLOSSUS_IMGUIZMO_TARGET)
        if (EXISTS "${PROJECT_SOURCE_DIR}/ThirdParty/ImGuizmo/ImGuizmo.cpp")
            add_library(colossus_imguizmo STATIC
                "${PROJECT_SOURCE_DIR}/ThirdParty/ImGuizmo/ImGuizmo.cpp")
            add_library(ImGuizmo::ImGuizmo ALIAS colossus_imguizmo)
            target_include_directories(colossus_imguizmo PUBLIC
                "${PROJECT_SOURCE_DIR}/ThirdParty/ImGuizmo")
            target_link_libraries(colossus_imguizmo PUBLIC imgui::imgui)
            set_target_properties(colossus_imguizmo PROPERTIES FOLDER "ThirdParty")
            set(COLOSSUS_IMGUIZMO_TARGET ImGuizmo::ImGuizmo)
        else()
            message(FATAL_ERROR
                "ImGuizmo was not found. Install it with your package manager or place the source under ThirdParty/ImGuizmo.")
        endif()
    endif()

    add_library(colossus_dependencies INTERFACE)
    target_compile_definitions(colossus_dependencies INTERFACE GLFW_INCLUDE_NONE NOMINMAX _CRT_SECURE_NO_WARNINGS)
    target_link_libraries(colossus_dependencies
        INTERFACE
            OpenGL::GL
            ${COLOSSUS_GLAD_TARGET}
            ${COLOSSUS_GLFW_TARGET}
            glm::glm
            EnTT::EnTT
            nlohmann_json::nlohmann_json
            imgui::imgui
            ${COLOSSUS_IMGUIZMO_TARGET})
endfunction()
