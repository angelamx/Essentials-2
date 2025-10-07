#pragma once
#include <shaiya/include/common.h>
#include "include/shaiya/common.h"

namespace shaiya
{
    #pragma pack(push, 1)
    // 0x429FD0
    struct CItemDetailedView
    {
        bool32_t visible;    //0x00
        uint8_t itemType;    //0x04
        uint8_t itemTypeId;  //0x05
        PAD(198);
        // 0xCC
    };
    #pragma pack(pop)

    static_assert(sizeof(CItemDetailedView) == 0xCC);
}
