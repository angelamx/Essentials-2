#include <util/util.h>
#include "include/main.h"

void hook::font()
{
    // height
    util::write_memory((void*)0x576D4E, 15, 1);
}
