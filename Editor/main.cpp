#include "Core/Application.h"
#include "Editor/EditorLayer.h"

using namespace Colossus;

int main()
{
    ApplicationSpecification specification;
    specification.Name = "Colossus Engine Editor";
    specification.WorkingDirectory = std::filesystem::current_path();
    specification.Width = 1600;
    specification.Height = 900;
    specification.EnableImGui = true;

    Application application(specification);
    application.PushLayer(new EditorLayer());
    application.Run();
    return 0;
}
