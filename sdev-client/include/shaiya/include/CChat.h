#pragma once
#include <shaiya/include/common.h>
#include "include/shaiya/include/ChatType.h"

namespace shaiya
{
    #pragma pack(push, 1)
    struct CChat
    {
        String<260> text;  //0x00
        ChatType type;     //0x104
        uint8_t r;         //0x108
        uint8_t g;         //0x109
        uint8_t b;         //0x10A
        PAD(1);
        // 0x10C
    };
    #pragma pack(pop)

    static_assert(sizeof(CChat) == 0x10C);
}
