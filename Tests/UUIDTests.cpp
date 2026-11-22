#include "Engine/Utilities/UUID.h"
#include "Tests/TestUtils.h"

#include <cstdint>
#include <unordered_set>

void RunSceneSerializerTests();
void RunPhysicsSystemTests();
void RunRuntimeDiagnosticsTests();
void RunSandboxScriptsTests();

int main()
{
    using Colossus::UUID;

    constexpr uint64_t expectedValue = 1337;
    const UUID explicitUuid(expectedValue);
    Require(explicitUuid.Value() == expectedValue, "Explicit UUID should preserve its raw value");
    Require(static_cast<uint64_t>(explicitUuid) == expectedValue, "UUID conversion operator should preserve its raw value");

    const UUID anotherExplicitUuid(expectedValue + 1);
    Require(explicitUuid != anotherExplicitUuid, "Distinct UUID values should compare as different");
    Require(explicitUuid < anotherExplicitUuid, "UUID ordering should follow the wrapped integer");

    std::unordered_set<UUID> uuidSet;
    uuidSet.emplace(explicitUuid);
    uuidSet.emplace(anotherExplicitUuid);
    Require(uuidSet.contains(explicitUuid), "UUID hash support should find the first inserted value");
    Require(uuidSet.contains(anotherExplicitUuid), "UUID hash support should find the second inserted value");

    const UUID generatedUuid;
    Require(generatedUuid.Value() <= UINT64_MAX, "Generated UUID should fit in uint64_t");

    RunSceneSerializerTests();
    RunPhysicsSystemTests();
    RunRuntimeDiagnosticsTests();
    RunSandboxScriptsTests();

    return 0;
}
