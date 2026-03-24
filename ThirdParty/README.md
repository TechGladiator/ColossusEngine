# Third-Party Dependencies

Colossus Engine expects these dependencies to be available through your package manager or vendored source:

- `glad`
- `glfw3`
- `glm`
- `entt`
- `nlohmann-json`
- `imgui` with `glfw` and `opengl3` backends
- `ImGuizmo`

The default CMake setup is tuned for `vcpkg` on Windows. If `ImGuizmo` is not provided by your package manager, place it in `ThirdParty/ImGuizmo`.
