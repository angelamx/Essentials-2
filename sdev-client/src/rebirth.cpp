#include <array>
#include <util/util.h>
#include "include/main.h"

void hook::rebirth()
{
    // Allow ultimate mode leader resurrect
    std::array<uint8_t, 6> a01{ 0xE9, 0x85, 0x00, 0x00, 0x00, 0x90 };
    util::write_memory((void*)0x4D5BB4, &a01, 6);
    util::write_memory((void*)0x4D5A03, 0xEB, 1);
}
