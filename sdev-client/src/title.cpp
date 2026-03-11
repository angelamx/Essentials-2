#include <map>
#include <string>
#include <tuple>
#include <util/util.h>
#include "include/main.h"
#include "include/static.h"
#include "include/shaiya/include/CCharacter.h"
#include "include/shaiya/include/CDataFile.h"
#include "include/shaiya/include/CMonster.h"
#include "include/shaiya/include/CStaticText.h"
#include "include/shaiya/include/ItemInfo.h"
#include "include/shaiya/include/HexColor.h"
using namespace shaiya;

namespace title
{
    using ItemId = uint32_t;

    std::map<ItemId, std::tuple<std::string, HexColor>> items
    {
        { 24028, { "San Valentin", HexColor::Rose } },
        { 24029, { "Gladiator", HexColor::Orange } },
        { 24030, { "Bleeder", HexColor::Red } },
        { 24031, { "Magician", HexColor::Blue } },
        { 24032, { "Assasin", HexColor::DarkRed } },
        { 24033, { "King of Arena", HexColor::Purple } },
        { 24034, { "Queen of Arena", HexColor::Rose } },
        { 24035, { "Luxury", HexColor::Gold } },
        { 24036, { "NossMaster", HexColor::DarkMagenta } },
        { 24037, { "MX", HexColor::Green } },
        { 24038, { "BR", HexColor::GreenYellow } },
        { 24039, { "PH", HexColor::Blue } },
        { 24040, { "US", HexColor::RosyBrown } },
        { 24041, { "AR", HexColor::SkyBlue } },
        { 24042, { "CL", HexColor::Tomato } },
        { 24043, { "CO", HexColor::Yellow } },
        { 24044, { "VE", HexColor::GoldenRod } },
        { 24045, { "Vicius", HexColor::DarkViolet } },
        { 24046, { "Womanizer", HexColor::DarkRed } },
        { 24047, { "LGBTQ+", HexColor::HotPink } },
        { 24048, { "GodFather", HexColor::Silver } },
        { 24049, { "VIP", HexColor::Navy } },
        { 24050, { "CheeseEater", HexColor::Yellow } },
        { 24051, { "Farmer", HexColor::LimeGreen } },
        { 24052, { "Killer", HexColor::Red } },
        { 24053, { "Cowboy", HexColor::Brown } },
        { 24054, { "F1", HexColor::Purple } },
        { 24055, { "CatLover", HexColor::Sienna } },
        { 24056, { "DogLover", HexColor::DarkOrange } },
        { 24057, { "Brujo", HexColor::BlueViolet } },
        { 24058, { "Montero", HexColor::DodgerBlue } },
        { 24059, { "Fresa", HexColor::DeepPink } },
        { 24060, { "OldSchool", HexColor::CadetBlue } },
        { 24061, { "Maestro", HexColor::Gray } },
        { 24062, { "Titan", HexColor::Crimson } },
        { 24063, { "Comandante", HexColor::DarkBlueGray } },
        { 24064, { "Manco", HexColor::MediumSpringGreen } },
        { 24065, { "Bot", HexColor::FireBrick } },
        { 24066, { "Prodigio", HexColor::NavyBlue } },
        { 24067, { "Centinela", HexColor::Crimson } },
        { 24068, { "Justiciero", HexColor::Aqua } },
        { 24069, { "Duque", HexColor::Black } },
        { 24104, { "Apocalipsis", HexColor::NavyBlue } },
        { 24105, { "Eclipse", HexColor::NavyBlue } },
        { 24106, { "Staff", HexColor::Turquoise } },
        { 24107, { "BetaTester", HexColor::DodgerBlue } },
        { 24108, { "ADV", HexColor::MediumSlateBlue } },
        { 24109, { "Content Creator", HexColor::DarkGoldenRod } },
        { 24110, { "Pending", HexColor::DarkBlueGray } },
        { 24114, { "Pending", HexColor::Black } }
    };

    constexpr float chat_y_add = 1.75F;

    void hook(CCharacter* user, float x, float y, float extrusion)
    {
        auto cloakType = user->equipment.type[EquipmentSlot::Cloak];
        auto cloakTypeId = user->equipment.typeId[EquipmentSlot::Cloak];

        if (!cloakType)
            return;

        auto itemInfo = CDataFile::GetItemInfo(cloakType, cloakTypeId);
        if (!itemInfo)
            return;

        auto itemId = (itemInfo->type * 1000) + itemInfo->typeId;

        auto it = items.find(itemId);
        if (it == items.end())
            return;

        auto& text = std::get<0>(it->second);
        auto color = std::to_underlying(std::get<1>(it->second));

        if (!user->title.text)
        {
            user->title.text = CStaticText::Create(text.c_str());
            auto w = CStaticText::GetTextWidth(text.c_str());
            user->title.pointX = static_cast<int>(w * 0.5);
        }

        if (!user->title.text)
            return;

        auto posY = static_cast<int>(y - 30.0);
        auto posX = static_cast<int>(x - user->title.pointX);

        CStaticText::Draw(user->title.text, posX, posY, extrusion, color);
    }

    void reset(CCharacter* user)
    {
        if (user->title.text)
        {
            if (user->title.text->texture)
            {
                user->title.text->texture->Release();
                user->title.text->texture = nullptr;
            }

            Static::operator_delete(user->title.text);
            user->title.text = nullptr;
        }
    }
}

unsigned u0x453E81 = 0x453E81;
void __declspec(naked) naked_0x453E7C()
{
    __asm
    {
        pushad
        pushfd

        sub esp,0xC
        fld dword ptr[esp+0x4C]
        fstp dword ptr[esp+0x8]

        fld dword ptr[esp+0x48]
        fstp dword ptr[esp+0x4]

        fld dword ptr[esp+0x44]
        fstp dword ptr[esp]

        push esi // user
        call title::hook
        add esp,0x10

        popfd
        popad

        // original
        mov eax,dword ptr ds:[0x22B69A8]
        jmp u0x453E81
    }
}

unsigned n0x4184CF = 0x4184CF;
unsigned u0x418312 = 0x418312;
void __declspec(naked) naked_0x41830D()
{
    __asm 
    {
        // monster->model
        cmp dword ptr[eax+0x74],0x0
        je _0x4184CF
        
        // original
        cmp dword ptr[esp+0x38],0x0
        jmp u0x418312

        _0x4184CF:
        jmp n0x4184CF
    }
}

unsigned u0x412765 = 0x412765;
void __declspec(naked) naked_0x41275F()
{
    __asm
    {
        fld dword ptr[title::chat_y_add]
        jmp u0x412765
    }
}

unsigned u0x59F0C8 = 0x59F0C8;
void __declspec(naked) naked_0x59F0C3()
{
    __asm
    {
        pushad

        push esi // user
        call title::reset
        add esp,0x4

        popad

        // original 
        cmp byte ptr[esp+0x14],0x0
        jmp u0x59F0C8
    }
}

void hook::title()
{
    util::detour((void*)0x453E7C, naked_0x453E7C, 5);
    // hide pets without a model
    util::detour((void*)0x41830D, naked_0x41830D, 5);
    // increase chat balloon height (1.5 to 1.75)
    util::detour((void*)0x41275F, naked_0x41275F, 6);
    // 0x507 packet method
    util::detour((void*)0x59F0C3, naked_0x59F0C3, 5);
}
