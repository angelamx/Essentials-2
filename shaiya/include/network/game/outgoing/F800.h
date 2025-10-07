#pragma once
#include <shaiya/include/common.h>
#include <shaiya/include/common/Country.h>

namespace shaiya
{
    // custom
    #pragma pack(push, 1)
    struct GameAdminCmdCFactionChangeOutgoing
    {
        uint16_t opcode{ 0xF811 };
        uint32_t objectId;
        Country country;

        GameAdminCmdCFactionChangeOutgoing() = default;

        GameAdminCmdCFactionChangeOutgoing(uint32_t objectId, Country country)
            : objectId(objectId), country(country)
        {
        }
    };
    #pragma pack(pop)
}
