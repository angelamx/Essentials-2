#pragma once
#include <shaiya/include/common.h>
#include <shaiya/include/common/Country.h>

namespace shaiya
{
    #pragma pack(push, 1)
    struct GameAdminCmdCCharCureIncoming
    {
        uint16_t opcode{ 0xF801 };
        String<21> charName;
    };

    struct GameAdminCmdCCharKickIncoming
    {
        uint16_t opcode{ 0xF804 };
        String<21> charName;
    };
    #pragma pack(pop)

    // custom
    #pragma pack(push, 1)
    struct GameAdminCmdCFactionChangeIncoming
    {
        uint16_t opcode{ 0xF811 };
        uint32_t objectId;
        Country country;

        GameAdminCmdCFactionChangeIncoming() = default;

        GameAdminCmdCFactionChangeIncoming(uint32_t objectId, Country country)
            : objectId(objectId), country(country)
        {
        }
    };
    #pragma pack(pop)
}
