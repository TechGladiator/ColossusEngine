#include "Engine/Scripting/ScriptingSystem.h"
#include "Sandbox/Scripts/SandboxScripts.h"
#include "Tests/TestUtils.h"

void RunSandboxScriptsTests()
{
    using namespace Colossus;

    ScriptingSystem scripting;
    Require(!scripting.HasScript("SoulsPlayerController"), "Souls player controller should be absent before sandbox registration");
    Require(!scripting.HasScript("SoulsEnemyKnight"), "Souls enemy knight should be absent before sandbox registration");

    RegisterSandboxScripts(scripting);

    Require(scripting.HasScript("SoulsPlayerController"), "Sandbox registration should add the Souls player controller");
    Require(scripting.HasScript("SoulsEnemyKnight"), "Sandbox registration should add the Souls enemy knight");
}
