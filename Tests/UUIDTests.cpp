#include "Engine/Utilities/UUID.h"

#include <cassert>
#include <cstdint>
#include <unordered_set>

void RunSceneSerializerTests();

int main()
{
    using Colossus::UUID;

    constexpr uint64_t expectedValue = 1337;
    const UUID explicitUuid(expectedValue);
    assert(explicitUuid.Value() == expectedValue);
    assert(static_cast<uint64_t>(explicitUuid) == expectedValue);

    const UUID anotherExplicitUuid(expectedValue + 1);
    assert(explicitUuid != anotherExplicitUuid);
    assert(explicitUuid < anotherExplicitUuid);

    std::unordered_set<UUID> uuidSet;
    uuidSet.emplace(explicitUuid);
    uuidSet.emplace(anotherExplicitUuid);
    assert(uuidSet.contains(explicitUuid));
    assert(uuidSet.contains(anotherExplicitUuid));

    const UUID generatedUuid;
    assert(generatedUuid.Value() <= UINT64_MAX);

    RunSceneSerializerTests();

    return 0;
}
