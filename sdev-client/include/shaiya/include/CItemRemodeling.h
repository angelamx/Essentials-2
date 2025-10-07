#pragma once
#include <shaiya/include/common.h>
#include "include/shaiya/common.h"
#include "include/shaiya/include/CButton.h"
#include "include/shaiya/include/CItemDetailedView.h"
#include "include/shaiya/include/CTexture.h"
#include "include/shaiya/include/CWindow.h"

namespace shaiya
{
    #pragma pack(push, 1)
    // 0x4C5420
    struct CItemRemodeling
    {
        CWindow window;
        PAD(44);
        CButton cancelButton;  //0x50
        CButton remakeButton;  //0x628
        // 0xC00
        PAD(6336);
        uint8_t itemBag;       //0x24C0
        uint8_t itemSlot;      //0x24C1
        PAD(2);
        bool32_t itemAdded;    //0x24C4
        uint32_t itemPosX;     //0x24C8
        uint32_t itemPosY;     //0x24CC
        PAD(4);
        uint8_t runeBag;       //0x24D4
        uint8_t runeSlot;      //0x24D5
        PAD(2);
        bool32_t runeAdded;    //0x24D8
        uint32_t runePosX;     //0x24DC
        uint32_t runePosY;     //0x24E0
        PAD(288);
        // 0x2604
        CItemDetailedView detailedView;
        // 0x26D0
        PAD(68);
        // 0x2714
    };
    #pragma pack(pop)

    static_assert(sizeof(CItemRemodeling) == 0x2714);
}
