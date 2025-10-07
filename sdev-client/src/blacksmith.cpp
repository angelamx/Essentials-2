#include <util/util.h>
#include "include/main.h"
#include "include/static.h"
using namespace shaiya;

unsigned u0x4C42C4 = 0x4C42C4;
void __declspec(naked) naked_0x4C42BF()
{
    __asm
    {
        add eax,0x96
        cmp edx,eax
        jmp u0x4C42C4
    }
}

unsigned u0x4C42A4 = 0x4C42A4;
void __declspec(naked) naked_0x4C429F()
{
    __asm
    {
        add eax,0x3C
        cmp ecx,eax
        jmp u0x4C42A4
    }
}

unsigned u0x4C428E = 0x4C428E;
void __declspec(naked) naked_0x4C428E()
{
    __asm
    {
        mov eax,[esi+0x24C8]
        add eax,-0x10
        jmp u0x4C428E
    }
}

void hook::blacksmith()
{
    // ShowOrangeStatusRecreation.cpp
    util::detour((void*)0x4C4288, naked_0x4C428E, 6);
    util::detour((void*)0x4C429F, naked_0x4C429F, 5);
    util::detour((void*)0x4C42BF, naked_0x4C42BF, 5);

    // speed recreation
    util::write_memory((void*)0x4C4D2F, 0x02, 1);
    // speed enchant
    util::write_memory((void*)0x501600, 0x02, 1);
    util::write_memory((void*)0x501602, 0x02, 1);
    util::write_memory((void*)0x501631, 0x02, 1);
    util::write_memory((void*)0x501633, 0x02, 1);
    util::write_memory((void*)0x501644, 0x03, 1);
    util::write_memory((void*)0x50164D, 0x03, 1);
}
