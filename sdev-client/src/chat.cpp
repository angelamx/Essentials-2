#include <util/util.h>
#include "include/main.h"

void hook::chat()
{
    unsigned chatBoxColor = 0xA0000000;
    util::write_memory((void*)0x47DBDE, &chatBoxColor, 4);
    util::write_memory((void*)0x47DC01, &chatBoxColor, 4);
}
