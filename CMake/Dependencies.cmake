include_guard(GLOBAL)

function(colossus_pick_target out_var)
    foreach(candidate IN ITEMS ${ARGN})
        if (TARGET ${candidate})
            set(${out_var} ${candidate} PARENT_SCOPE)
            return()
        endif ()
    endforeach ()

    message(FATAL_ERROR "Unable to resolve imported target for ${out_var}. Checked: ${ARGN}")
endfunction()

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(imguizmo CONFIG QUIET)

if (DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
    find_path(
        COLOSSUS_KHR_INCLUDE_DIR
        NAMES KHR/khrplatform.h
        PATHS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include"
        NO_DEFAULT_PATH
    )
endif ()

if (NOT COLOSSUS_KHR_INCLUDE_DIR AND CMAKE_PREFIX_PATH)
    foreach(prefix IN LISTS CMAKE_PREFIX_PATH)
        get_filename_component(_prefix_parent "${prefix}" DIRECTORY)
        if (EXISTS "${_prefix_parent}/installed/x64-windows/include/KHR/khrplatform.h")
            set(COLOSSUS_KHR_INCLUDE_DIR "${_prefix_parent}/installed/x64-windows/include")
            break()
        endif ()
    endforeach ()
endif ()

if (NOT COLOSSUS_KHR_INCLUDE_DIR)
    find_path(COLOSSUS_KHR_INCLUDE_DIR NAMES KHR/khrplatform.h)
endif ()

colossus_pick_target(COLOSSUS_GLFW_TARGET glfw glfw3::glfw)
colossus_pick_target(COLOSSUS_GLAD_TARGET glad glad::glad)
colossus_pick_target(COLOSSUS_GLM_TARGET glm glm::glm)
colossus_pick_target(COLOSSUS_YAML_TARGET yaml-cpp::yaml-cpp yaml-cpp)
colossus_pick_target(COLOSSUS_IMGUI_TARGET imgui::imgui imgui)

set(COLOSSUS_HAS_IMGUIZMO OFF)
foreach(candidate IN ITEMS imguizmo imguizmo::imguizmo ImGuizmo)
    if (TARGET ${candidate})
        set(COLOSSUS_IMGUIZMO_TARGET ${candidate})
        set(COLOSSUS_HAS_IMGUIZMO ON)
        break()
    endif ()
endforeach()
